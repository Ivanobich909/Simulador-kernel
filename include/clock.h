#ifndef CLOCK_H
#define CLOCK_H
#include <pthread.h>
#include <stdint.h>

extern unsigned long global_cycle;
extern pthread_mutex_t clock_mutex;
extern pthread_cond_t clock_cond;

void *clock_thread(void *arg);

#endif
