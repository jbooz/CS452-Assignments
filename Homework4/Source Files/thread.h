#ifndef THREAD_H
#define THREAD_H

#include <pthread.h>

typedef void *(*ThreadFunc)(void *);

typedef struct ThreadPool *ThreadPool;

extern ThreadPool threads_spawn(int n, ThreadFunc fn, void *arg);
extern void threads_join(ThreadPool tp);

#endif
