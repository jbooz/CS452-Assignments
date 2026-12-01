#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <pthread.h>

#include "thread.h"
#include "error.h"

struct ThreadPool {
  int n;
  pthread_t *tids;
};

/*
 * Spawns n number of threads running the thread function with arg and returns a ThreadPool handle.
 */
extern ThreadPool threads_spawn(int n, ThreadFunc fn, void *arg) {
  if (n < 0) ERROR("invalid thread count: %d", n);
  ThreadPool tp = malloc(sizeof(*tp));
  if (!tp) ERROR("malloc() failed");
  tp->n = n;
  tp->tids = n > 0 ? calloc((size_t)n, sizeof(*tp->tids)) : NULL;
  if (n > 0 && !tp->tids) ERROR("calloc() failed");

  for (int i = 0; i < n; i++) {
    int rc = pthread_create(&tp->tids[i], NULL, fn, arg);
    if (rc) ERROR("pthread_create() failed: %s", strerror(rc));
  }
  return tp;
}

/*
 * Joins all threads in the pool and frees its allocated memory.
 */
extern void threads_join(ThreadPool tp) {
  if (!tp) return;
  for (int i = 0; i < tp->n; i++) {
    int rc = pthread_join(tp->tids[i], NULL);
    if (rc) ERROR("pthread_join() failed: %s", strerror(rc));
  }
  free(tp->tids);
  free(tp);
}
