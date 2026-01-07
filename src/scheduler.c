#include <stdio.h>
#include <pthread.h>
#include "scheduler.h"
#include "queue.h"
#include "types.h"

extern ProcessQueue ready_queue;

void *scheduler_thread(void *arg) {
    (void)arg;
    while (1) {

        /* Espera a la señal del timer */
        pthread_cond_wait(&sched_cond, &sched_mutex);
        printf("Scheduler: received tick (woke up)\n");
        
        pthread_mutex_lock(&ready_queue.mtx);

        incrementar_antiguedad(&ready_queue);
        
        ProcessNode *curr = ready_queue.head;
        ProcessNode *next;

        while (curr != NULL) {
            next = curr->next;
            if (curr->pcb.hp_actual <= 0) {
                printf("⚠ Proceso %u ha muerto por inanición (HP=0)\n", curr->pcb.pid);
                PCB dummy;
                queue_remove_node(&ready_queue, curr, &dummy);
            }
            curr = next;
        }

        float atk=0.0;
        float hp=0.0;
        float max_priority=-1.0;
        ProcessNode *current=ready_queue.head;
        ProcessNode *chosen_node=NULL;
        while (current!=NULL)
        {
            PCB *proceso_actual=&current->pcb;
            atk=proceso_actual->atk;
            hp=proceso_actual->hp_actual;
            proceso_actual->priority=(atk/hp)*proceso_actual->antiguedad;
            if (proceso_actual->priority>max_priority){
                max_priority=proceso_actual->priority;
                chosen_node= current;
            }
            current=current->next;
        }
        current=ready_queue.head;
        if(!chosen_node){
            printf("Scheduler: No hay procesos listos para ejecutar\n");
            pthread_mutex_unlock(&ready_queue.mtx);
            continue;   
        }

        PCB ejecutando;
        queue_remove_node(&ready_queue, chosen_node, &ejecutando);

        pthread_mutex_unlock(&ready_queue.mtx);

        ejecutando.state=PROC_RUNNING;
        ejecutando.antiguedad=0;
        printf("Scheduler: Ejecutando proceso PID %u con prioridad %.2f (ATK: %.2f, HP: %.2f, Antiguedad: %.2f)\n",
            ejecutando.pid, ejecutando.priority, ejecutando.atk, ejecutando.hp_actual, ejecutando.antiguedad);
        

        if(ejecutando.remaining_cycles > ejecutando.atk){
            ejecutando.remaining_cycles -=ejecutando.atk;
        }else{
            ejecutando.remaining_cycles=0;
        }

        if(ejecutando.hp_actual <= 0){
            printf("⚠ Proceso %u ha muerto durante su ejecución (HP=0)\n", ejecutando.pid);
            
            continue;
        }
        if(ejecutando.remaining_cycles == 0){
            ejecutando.state=PROC_TERMINATED;
            printf("✅ Proceso %u ha finalizado su ejecución\n", ejecutando.pid);
            continue;
        }
        ejecutando.state=PROC_READY;
        queue_enqueue(&ready_queue, ejecutando);

        

    }

    return NULL;
}

