#ifndef QUEUE_H
#define QUEUE_H

#include <pthread.h>
#include "types.h"   // para usar PCB

// Nodo individual (elemento de la cola)
typedef struct ProcessNode {
    PCB pcb;                     // el proceso que guardamos
    struct ProcessNode *next;    // puntero al siguiente
} ProcessNode;

// Cola completa
typedef struct {
    ProcessNode *head;           // primer elemento (siguiente a sacar)
    ProcessNode *tail;           // último elemento (donde insertamos)
    int size;                    // cuántos elementos hay
    int shutdown;                // flag para cerrar la cola

    pthread_mutex_t mtx;         // protege toda la estructura
    pthread_cond_t  not_empty;   // para despertar a quien espera al vaciarse
} ProcessQueue;

// === Funciones públicas ===

// Inicializa una cola vacía
void queue_init(ProcessQueue *q);

// Encola un proceso (inserta al final)
void queue_enqueue(ProcessQueue *q, PCB item);

// Desencola bloqueando (espera si está vacía)
int  queue_dequeue_blocking(ProcessQueue *q, PCB *out);

// Elimina un nodo específico de la cola
int queue_remove_node(ProcessQueue *q, ProcessNode *target, PCB *out);

// Marca la cola como cerrada (despierta a hilos bloqueados)
void queue_shutdown(ProcessQueue *q);

// Libera memoria y destruye mutex/cond
void queue_destroy(ProcessQueue *q);

// Incrementa la antigüedad y decrementa hp_actual de todos los procesos en la cola
void incrementar_antiguedad(ProcessQueue *q);

#endif
