#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "clock.h"
#include "timer.h"
#include "scheduler.h"
#include "queue.h"
#include "procgen.h"

unsigned long global_cycle = 0;
pthread_mutex_t clock_mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t clock_cond = PTHREAD_COND_INITIALIZER;

pthread_mutex_t sched_mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t sched_cond = PTHREAD_COND_INITIALIZER;

pthread_mutex_t procgen_mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t procgen_cond = PTHREAD_COND_INITIALIZER;

ProcessQueue ready_queue;

int main() {
    srand(time(NULL));
    pthread_t clock_tid, timer_tid, scheduler_tid, procgen_tid;
    int ret;
    queue_init(&ready_queue);
    ret = pthread_create(&clock_tid, NULL, clock_thread, NULL);
    if (ret != 0) {
        perror("Failed to create clock thread");
        return 1;
    }

    ret = pthread_create(&timer_tid, NULL, timer_thread, NULL);
    if (ret != 0) {
        perror("Failed to create timer thread");
        return 1;
    }
    ret= pthread_create(&scheduler_tid, NULL, scheduler_thread, (void *)&ready_queue);
    if (ret != 0) {
        perror("Failed to create scheduler thread");
      return 1;
    }
    ret = pthread_create(&procgen_tid, NULL, procgen_thread, (void *)&ready_queue);

    if (ret != 0) {
        perror("Failed to create process generator thread");
        return 1;
    }

    pthread_join(clock_tid, NULL);
    pthread_join(timer_tid, NULL);
    //pthread_join(scheduler_tid, NULL);
    pthread_join(procgen_tid, NULL);
    return 0;
}