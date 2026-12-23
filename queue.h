#ifndef QUEUE_H_INCLUDED
#define QUEUE_H_INCLUDED

#include "types.h"

typedef struct ElmQueue *adrQ;

struct ElmQueue {
    Card info;
    adrQ next;
};

struct Queue {
    adrQ head;
    adrQ tail;
};

void createQueue(Queue &Q);
bool isEmptyQueue(Queue Q);
adrQ alokasiQueue(Card x);
void dealokasiQueue(adrQ &P);
void enqueue(Queue &Q, adrQ P);
void dequeue(Queue &Q, adrQ &P);
int countQueue(Queue Q);
void printQueue(Queue Q);
void clearQueue(Queue &Q);

#endif // QUEUE_H_INCLUDED