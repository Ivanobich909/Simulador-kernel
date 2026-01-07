#include <pthread.h>
#include <unistd.h>
#include <stdint.h>
#include <stdio.h>
#include "clock.h"

/* Shared clock primitives (defined in another source file) */
extern pthread_mutex_t clock_mutex;
extern pthread_cond_t clock_cond;
extern unsigned long global_cycle;

void *clock_thread(void *arg) {
    while (1) {
        
        usleep(100000); //espera de 100ms
        pthread_mutex_lock(&clock_mutex);
        //printf("Clock: Cycle %lu\n", global_cycle);
        global_cycle++;
        /*pthread_cond_broadcast(&clock_cond);*/ 
        pthread_mutex_unlock(&clock_mutex);
        
    }
    return NULL;
}