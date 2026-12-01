#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <string.h>
#include <time.h>
#include <errno.h>

#include "lawn.h"
#include "mole.h"
#include "mtq.h"
#include "thread.h"
#include "error.h"

static const int n = 10;
static const int q_max = 4;

typedef struct {
  Mtq q;
  Lawn lawn;
} SimArgs;

/*
 * Spawns a new mole at (0, 0) and pushes it onto the tail of the queue.
 */
static void *produce(void *a) {
  SimArgs *args = a;
  mtq_tail_put(args->q, mole_new(args->lawn, 0, 0));
  return NULL;
}

/*
 * Pops a mole from the head of the queue and whacks it.
 */
static void *consume(void *a) {
  SimArgs *args = a;
  Mole m = mtq_head_get(args->q);
  mole_whack(m);
  return NULL;
}

/*
 * Spawns producer and consumer thread pools and waits for both to finish.
 */
static void *run(void *a) {
  SimArgs *args = a;
  ThreadPool producers = threads_spawn(n, produce, args);
  ThreadPool consumers = threads_spawn(n, consume, args);
  threads_join(producers);
  threads_join(consumers);
  return NULL;
}

/*
 * Initializes the arguments for the simulation, runs the lawn loop, and cleans up resources.
 */
int main() {
  srandom(time(0));
  Lawn lawn = lawn_new(0, 0);
  Mtq q = mtq_new(q_max);
  SimArgs args = { .q = q, .lawn = lawn };

  pthread_t tid;
  if (pthread_create(&tid, NULL, run, &args))
    ERROR("pthread_create() failed: %s", strerror(errno));

  lawn_run(lawn);

  if (pthread_join(tid, NULL))
    ERROR("pthread_join() failed: %s", strerror(errno));

  mtq_del(q, NULL);
  lawn_free(lawn);
  return 0;
}
