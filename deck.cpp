#include "deck.h"

void createDeck(Deck &D) {
    D.first = Nil;
}

bool isEmptyDeck(Deck D) {
    return (D.first == Nil);
}

adrD alokasiDeck(Card x) {
    adrD P = new ElmDeck;
    P->info = x;
    P->next = Nil;
    return P;
}

void dealokasiDeck(adrD &P) {
    delete P;
    P = Nil;
}

void insertLastDeck(Deck &D, adrD P) {
    if (P == Nil) return;
    P->next = Nil;
    if (isEmptyDeck(D)) {
        D.first = P;
    } else {
        adrD Q = D.first;
        while (Q->next != Nil) {
            Q = Q->next;
        }
        Q->next = P;
    }
}

void deleteFirstDeck(Deck &D, adrD &P) {
    if (isEmptyDeck(D)) {
        P = Nil;
    } else {
        P = D.first;
        D.first = D.first->next;
        P->next = Nil;
    }
}

void deleteAfterDeck(Deck &D, adrD Prec, adrD &P) {
    if (!isEmptyDeck(D) && Prec != Nil && Prec->next != Nil) {
        P = Prec->next;
        Prec->next = P->next;
        P->next = Nil;
    } else {
        P = Nil;
    }
}

adrD findDeck(Deck D, string namaCard) {
    adrD P = D.first;
    while (P != Nil) {
        if (P->info.namaCard == namaCard) {
            return P;
        }
        P = P->next;
    }
    return Nil;
}

adrD findKeDeck(Deck D, int nomor) {
    if (nomor < 1) return Nil;
    int i = 1;
    adrD P = D.first;
    while (P != Nil && i < nomor) {
        P = P->next;
        i++;
    }
    return P;
}

int countDeck(Deck D) {
    int jumlah = 0;
    adrD P = D.first;
    while (P != Nil) {
        jumlah++;
        P = P->next;
    }
    return jumlah;
}

void printDeck(Deck D) {
    if (isEmptyDeck(D)) {
        cout << "Deck kosong." << endl;
        return;
    }
    int i = 1;
    adrD P = D.first;
    while (P != Nil) {
        cout << i << ". " << P->info.namaCard
             << " (Cost: " << P->info.cost << " | "
             << P->info.jenisEfek << " " << P->info.nilaiEfek
             << ") [ID:" << P->info.idCard << "]" << endl;
        P = P->next;
        i++;
    }
}

void clearDeck(Deck &D) {
    adrD P;
    while (!isEmptyDeck(D)) {
        deleteFirstDeck(D, P);
        dealokasiDeck(P);
    }
}

void initDeckAwal(Deck &D, int &nextCardId) {
    clearDeck(D);
    nextCardId = 1;

    // 5 Strike
    for (int i = 0; i < 5; i++) {
        Card c = {nextCardId++, "Strike", 1, "DAMAGE", 6};
        insertLastDeck(D, alokasiDeck(c));
    }
    // 4 Defend
    for (int i = 0; i < 4; i++) {
        Card c = {nextCardId++, "Defend", 1, "BLOCK", 5};
        insertLastDeck(D, alokasiDeck(c));
    }
    // 1 Bash
    Card bash = {nextCardId++, "Bash", 2, "DAMAGE", 8};
    insertLastDeck(D, alokasiDeck(bash));
}
