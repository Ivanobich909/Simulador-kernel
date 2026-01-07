#ifndef SCHEDULER_H
#define SCHEDULER_H

#include <pthread.h>

extern pthread_mutex_t sched_mutex;
extern pthread_cond_t sched_cond;

void *scheduler_thread(void *arg);

#endif // SCHEDULER_H
