#ifndef STACK_H_INCLUDED
#define STACK_H_INCLUDED

#include "types.h"

typedef struct ElmStack *adrS;

struct ElmStack {
    Card info;
    adrS next;
};

struct Stack {
    adrS top;
};

void createStack(Stack &S);
bool isEmptyStack(Stack S);
adrS alokasiStack(Card x);
void dealokasiStack(adrS &P);
void push(Stack &S, adrS P);
void pop(Stack &S, adrS &P);
adrS peek(Stack S);
int countStack(Stack S);
void printStack(Stack S);
void clearStack(Stack &S);

#endif // STACK_H_INCLUDED