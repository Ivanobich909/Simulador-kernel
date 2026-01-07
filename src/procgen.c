#include <stdio.h>
#include <pthread.h>
#include <unistd.h>
#include <stdlib.h>
#include "types.h"

#include "queue.h"
#include "procgen.h" 
#define TIME_BETWEEN_PROCESSES 500000 // 500 ms
extern pthread_mutex_t procgen_mutex;
extern pthread_cond_t procgen_cond;

void *procgen_thread(void *arg) {
    
    ProcessQueue *ready_queue = (ProcessQueue *)arg;
    unsigned int pid_counter = 1;
    PCB new_pcb;
    while (1)
    {
    pthread_cond_wait(&procgen_cond, &procgen_mutex);
    new_pcb.needed_cycles = (rand() % 20) + 1; // Entre 1 y 20 ciclos
    new_pcb.pid = pid_counter;
    new_pcb.remaining_cycles = new_pcb.needed_cycles;
    new_pcb.antiguedad=0;
    assign_stats(&new_pcb);
    new_pcb.priority= new_pcb.atk/new_pcb.hp_base;
    pid_counter++;
    queue_enqueue(ready_queue, new_pcb);
    printf("Process Generator: Created process with PID %u\n", new_pcb.pid);
    usleep(TIME_BETWEEN_PROCESSES);
    }
    return NULL;
}