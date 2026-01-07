#include "queue.h"
#include <stdlib.h>
#include <stdio.h>
#include "types.h"

void queue_init(ProcessQueue *q) {
    q->head = NULL;
    q->tail = NULL;
    q->size = 0;
    q->shutdown = 0;
    pthread_mutex_init(&q->mtx, NULL);
    pthread_cond_init(&q->not_empty, NULL);
}

void queue_enqueue(ProcessQueue *q, PCB item) {
    ProcessNode *new_node = (ProcessNode *)malloc(sizeof(ProcessNode));
    new_node->pcb = item;
    new_node->next = NULL;

    pthread_mutex_lock(&q->mtx);
    if (q->tail) {
        q->tail->next = new_node;
    } else {
        q->head = new_node;
    }
    q->tail = new_node;
    q->size++;
    pthread_cond_signal(&q->not_empty);
    pthread_mutex_unlock(&q->mtx);
}


int queue_dequeue_blocking(ProcessQueue *q, PCB *out) { 
    pthread_mutex_lock(&q->mtx);
    while (q->size == 0 && !q->shutdown) {
        pthread_cond_wait(&q->not_empty, &q->mtx);
    }
    if (q->shutdown && q->size == 0) {
        pthread_mutex_unlock(&q->mtx);
        return -1; // Indica que la cola está cerrada
    }
    ProcessNode *node = q->head;
    *out = node->pcb;
    q->head = node->next;
    if (q->head == NULL) {
        q->tail = NULL;
    }
    q->size--;
    free(node);
    pthread_mutex_unlock(&q->mtx);
    return 0; // Éxito
}

int queue_remove_node(ProcessQueue *q, ProcessNode *target, PCB *out){
    ProcessNode *current = q->head;
    ProcessNode *previous = NULL;

    while (current != NULL) {
        if (current == target) {
            if (previous == NULL) {
                q->head = current->next;
            } else {
                previous->next = current->next;
            }
            if (current == q->tail) {
                q->tail = previous;
            }
            *out = current->pcb;
            free(current);
            q->size--;
            return 0; // Éxito
        }
        previous = current;
        current = current->next;
    }
    return -1; // Nodo no encontrado
}


void queue_shutdown(ProcessQueue *q) {
    pthread_mutex_lock(&q->mtx);
    q->shutdown = 1;
    pthread_cond_broadcast(&q->not_empty);
    pthread_mutex_unlock(&q->mtx);
}

void queue_destroy(ProcessQueue *q) {
    pthread_mutex_lock(&q->mtx);
    ProcessNode *current = q->head;
    while (current) {
        ProcessNode *next = current->next;
        free(current);
        current = next;
    }
    pthread_mutex_unlock(&q->mtx);
    pthread_mutex_destroy(&q->mtx);
    pthread_cond_destroy(&q->not_empty);
}

void incrementar_antiguedad(ProcessQueue *q) {
    ProcessNode *current = q->head;
    while (current) {
        current->pcb.antiguedad++;
        current->pcb.hp_actual--;
        current = current->next;
    }
    printf("Scheduler: Incremented antiguedad and decremented hp_actual for all processes in the queue\n");
}