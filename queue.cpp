#include "queue.h"

void createQueue(Queue &Q) {
    Q.head = Nil;
    Q.tail = Nil;
}

bool isEmptyQueue(Queue Q) {
    return (Q.head == Nil);
}

adrQ alokasiQueue(Card x) {
    adrQ P = new ElmQueue;
    P->info = x;
    P->next = Nil;
    return P;
}

void dealokasiQueue(adrQ &P) {
    delete P;
    P = Nil;
}

void enqueue(Queue &Q, adrQ P) {
    if (P == Nil) return;
    P->next = Nil;
    if (isEmptyQueue(Q)) {
        Q.head = P;
        Q.tail = P;
    } else {
        Q.tail->next = P;
        Q.tail = P;
    }
}

void dequeue(Queue &Q, adrQ &P) {
    if (isEmptyQueue(Q)) {
        P = Nil;
    } else if (Q.head == Q.tail) {
        P = Q.head;
        Q.head = Nil;
        Q.tail = Nil;
        P->next = Nil;
    } else {
        P = Q.head;
        Q.head = P->next;
        P->next = Nil;
    }
}

int countQueue(Queue Q) {
    int jumlah = 0;
    adrQ P = Q.head;
    while (P != Nil) {
        jumlah++;
        P = P->next;
    }
    return jumlah;
}

void printQueue(Queue Q) {
    if (isEmptyQueue(Q)) {
        cout << "Draw pile kosong." << endl;
        return;
    }
    int i = 1;
    adrQ P = Q.head;
    while (P != Nil) {
        cout << i << ". " << P->info.namaCard
             << " (Cost: " << P->info.cost << " | "
             << P->info.jenisEfek << " " << P->info.nilaiEfek << ")" << endl;
        P = P->next;
        i++;
    }
}

void clearQueue(Queue &Q) {
    adrQ P;
    while (!isEmptyQueue(Q)) {
        dequeue(Q, P);
        dealokasiQueue(P);
    }
}