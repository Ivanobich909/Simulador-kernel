#include <pthread.h>
#include <unistd.h>
#include <stdint.h>
#include <stdio.h>
#include "timer.h"
#include "clock.h"


#define TICK_PERIOD_SCHEDULER 60000000
#define TICK_PERIOD_PROCESS 36000000

/* Shared clock primitives (defined in another source file) */
extern pthread_mutex_t clock_mutex;
extern pthread_cond_t clock_cond;

extern pthread_mutex_t sched_mutex;
extern pthread_cond_t sched_cond;

extern pthread_mutex_t procgen_mutex;
extern pthread_cond_t procgen_cond;

extern unsigned long global_cycle;

void *timer_thread(void *arg) {
    unsigned int local_cycle = 0;
    while(1){
        pthread_mutex_lock(&clock_mutex);
        //Espera a que el clock haga un ciclo
        // pthread_cond_wait(&clock_cond, &clock_mutex);
        //printf("Timer: Cycle %lu\n", local_cycle);

        local_cycle++;
        if(local_cycle%TICK_PERIOD_SCHEDULER==0){
            pthread_cond_signal(&sched_cond);
    }
        if(local_cycle%TICK_PERIOD_PROCESS==0){
            pthread_cond_signal(&procgen_cond);
        }
        pthread_mutex_unlock(&clock_mutex);
    }
    return NULL;
}