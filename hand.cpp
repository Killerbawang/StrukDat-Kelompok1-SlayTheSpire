#include "hand.h"

void createHand(Hand &H) {
    H.first = Nil;
    H.last = Nil;
}

bool isEmptyHand(Hand H) {
    return (H.first == Nil);
}

adrH alokasiHand(Card x) {
    adrH P = new ElmHand;
    P->info = x;
    P->next = Nil;
    P->prev = Nil;
    return P;
}

void dealokasiHand(adrH &P) {
    delete P;
    P = Nil;
}

void insertLastHand(Hand &H, adrH P) {
    if (P == Nil) return;
    P->next = Nil;
    P->prev = Nil;
    if (isEmptyHand(H)) {
        H.first = P;
        H.last = P;
    } else {
        P->prev = H.last;
        H.last->next = P;
        H.last = P;
    }
}

void deleteFirstHand(Hand &H, adrH &P) {
    if (isEmptyHand(H)) {
        P = Nil;
    } else if (H.first == H.last) {
        P = H.first;
        H.first = Nil;
        H.last = Nil;
        P->next = Nil;
        P->prev = Nil;
    } else {
        P = H.first;
        H.first = H.first->next;
        H.first->prev = Nil;
        P->next = Nil;
        P->prev = Nil;
    }
}

void deleteLastHand(Hand &H, adrH &P) {
    if (isEmptyHand(H)) {
        P = Nil;
    } else if (H.first == H.last) {
        P = H.last;
        H.first = Nil;
        H.last = Nil;
        P->next = Nil;
        P->prev = Nil;
    } else {
        P = H.last;
        H.last = H.last->prev;
        H.last->next = Nil;
        P->next = Nil;
        P->prev = Nil;
    }
}

void deleteNodeHand(Hand &H, adrH P) {
    if (isEmptyHand(H) || P == Nil) return;

    if (P == H.first && P == H.last) {
        H.first = Nil;
        H.last = Nil;
    } else if (P == H.first) {
        H.first = P->next;
        H.first->prev = Nil;
    } else if (P == H.last) {
        H.last = P->prev;
        H.last->next = Nil;
    } else {
        P->prev->next = P->next;
        P->next->prev = P->prev;
    }
    P->next = Nil;
    P->prev = Nil;
}

adrH findKeHand(Hand H, int nomor) {
    if (nomor < 1) return Nil;
    int i = 1;
    adrH P = H.first;
    while (P != Nil && i < nomor) {
        P = P->next;
        i++;
    }
    return P;
}

int countHand(Hand H) {
    int jumlah = 0;
    adrH P = H.first;
    while (P != Nil) {
        jumlah++;
        P = P->next;
    }
    return jumlah;
}

void printHand(Hand H) {
    if (isEmptyHand(H)) {
        cout << "  (Hand kosong)" << endl;
        return;
    }
    int i = 1;
    adrH P = H.first;
    while (P != Nil) {
        cout << "  " << i << ". " << P->info.namaCard
             << " (" << P->info.cost << ") "
             << P->info.jenisEfek << " " << P->info.nilaiEfek << endl;
        P = P->next;
        i++;
    }
}

void clearHand(Hand &H) {
    adrH P;
    while (!isEmptyHand(H)) {
        deleteFirstHand(H, P);
        dealokasiHand(P);
    }
}