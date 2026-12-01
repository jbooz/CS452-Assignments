#ifndef MTQ_H
#define MTQ_H

#include "deq.h"

typedef struct Mtq *Mtq;

extern Mtq mtq_new(int max);
extern int mtq_len(Mtq q);
extern void mtq_tail_put(Mtq q, Data d);
extern Data mtq_head_get(Mtq q);
extern void mtq_del(Mtq q, DeqMapF f);

#endif
