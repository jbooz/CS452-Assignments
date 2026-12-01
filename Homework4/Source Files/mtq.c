#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <pthread.h>

#include "mtq.h"
#include "deq.h"
#include "error.h"

struct Mtq {
  Deq q;
  int max; // 0 = unbounded
  pthread_mutex_t mtx;
  pthread_cond_t not_full;
  pthread_cond_t not_empty;
};

/*
 * Stops the program with an error message if the pthread return code is not zero.
 */
static void check_rc(int rc, const char *msg) {
  if (rc) ERROR("%s: %s", msg, strerror(rc));
}

/*
 * Creates a thread-safe queue with the option to add max capacity limit.
 */
extern Mtq mtq_new(int max) {
  if (max < 0) ERROR("invalid max capacity: %d", max);
  Mtq m = malloc(sizeof(*m));
  if (!m) ERROR("malloc() failed");
  m->q = deq_new();
  m->max = max;
  check_rc(pthread_mutex_init(&m->mtx, NULL), "pthread_mutex_init() failed");
  check_rc(pthread_cond_init(&m->not_full, NULL), "pthread_cond_init() failed");
  check_rc(pthread_cond_init(&m->not_empty, NULL), "pthread_cond_init() failed");
  return m;
}

/*
 * Returns current element count in the queue q under lock.
 */
extern int mtq_len(Mtq q) {
  if (!q) ERROR("zero pointer");
  check_rc(pthread_mutex_lock(&q->mtx), "pthread_mutex_lock() failed");
  int len = deq_len(q->q);
  check_rc(pthread_mutex_unlock(&q->mtx), "pthread_mutex_unlock() failed");
  return len;
}

/*
 * Pushes element d onto the tail of the queue, and waits if the bounded queue is full.
 */
extern void mtq_tail_put(Mtq q, Data d) {
  if (!q) ERROR("zero pointer");
  check_rc(pthread_mutex_lock(&q->mtx), "pthread_mutex_lock() failed");
  while (q->max > 0 && deq_len(q->q) >= q->max) {
    check_rc(pthread_cond_wait(&q->not_full, &q->mtx), "pthread_cond_wait() failed");
  }
  deq_tail_put(q->q, d);
  check_rc(pthread_cond_signal(&q->not_empty), "pthread_cond_signal() failed");
  check_rc(pthread_mutex_unlock(&q->mtx), "pthread_mutex_unlock() failed");
}

/*
 * Pops and returns element from the head of the queue, and waits if the queue is empty.
 */
extern Data mtq_head_get(Mtq q) {
  if (!q) ERROR("zero pointer");
  check_rc(pthread_mutex_lock(&q->mtx), "pthread_mutex_lock() failed");
  while (deq_len(q->q) == 0) {
    check_rc(pthread_cond_wait(&q->not_empty, &q->mtx), "pthread_cond_wait() failed");
  }
  Data d = deq_head_get(q->q);
  check_rc(pthread_cond_signal(&q->not_full), "pthread_cond_signal() failed");
  check_rc(pthread_mutex_unlock(&q->mtx), "pthread_mutex_unlock() failed");
  return d;
}

/*
 * Destroys the queue q, frees any remaining elements, and releases sync objects.
 */
extern void mtq_del(Mtq q, DeqMapF f) {
  if (!q) return;
  deq_del(q->q, f);
  pthread_cond_destroy(&q->not_empty);
  pthread_cond_destroy(&q->not_full);
  pthread_mutex_destroy(&q->mtx);
  free(q);
}
