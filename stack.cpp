#include "stack.h"

void createStack(Stack &S) {
    S.top = Nil;
}

bool isEmptyStack(Stack S) {
    return (S.top == Nil);
}

adrS alokasiStack(Card x) {
    adrS P = new ElmStack;
    P->info = x;
    P->next = Nil;
    return P;
}

void dealokasiStack(adrS &P) {
    delete P;
    P = Nil;
}

void push(Stack &S, adrS P) {
    if (P == Nil) return;
    P->next = S.top;
    S.top = P;
}

void pop(Stack &S, adrS &P) {
    if (isEmptyStack(S)) {
        P = Nil;
    } else {
        P = S.top;
        S.top = S.top->next;
        P->next = Nil;
    }
}

adrS peek(Stack S) {
    return S.top;
}

int countStack(Stack S) {
    int jumlah = 0;
    adrS P = S.top;
    while (P != Nil) {
        jumlah++;
        P = P->next;
    }
    return jumlah;
}

void printStack(Stack S) {
    if (isEmptyStack(S)) {
        cout << "Discard pile kosong." << endl;
        return;
    }
    adrS teratas = peek(S);
    cout << "[Puncak / Terakhir Dibuang]: " << teratas->info.namaCard
         << " (" << teratas->info.jenisEfek << " " << teratas->info.nilaiEfek << ")" << endl;

    int i = 1;
    adrS P = S.top;
    while (P != Nil) {
        cout << i << ". " << P->info.namaCard
             << " (Cost: " << P->info.cost << " | "
             << P->info.jenisEfek << " " << P->info.nilaiEfek << ")" << endl;
        P = P->next;
        i++;
    }
}

void clearStack(Stack &S) {
    adrS P;
    while (!isEmptyStack(S)) {
        pop(S, P);
        dealokasiStack(P);
    }
}