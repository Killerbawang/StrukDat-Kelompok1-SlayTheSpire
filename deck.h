#ifndef DECK_H_INCLUDED
#define DECK_H_INCLUDED

#include "types.h"

typedef struct ElmDeck *adrD;

struct ElmDeck {
    Card info;
    adrD next;
};

struct Deck {
    adrD first;
};

void createDeck(Deck &D);
bool isEmptyDeck(Deck D);
adrD alokasiDeck(Card x);
void dealokasiDeck(adrD &P);
void insertLastDeck(Deck &D, adrD P);
void deleteFirstDeck(Deck &D, adrD &P);
void deleteAfterDeck(Deck &D, adrD Prec, adrD &P);
adrD findDeck(Deck D, string namaCard);
adrD findKeDeck(Deck D, int nomor);
int countDeck(Deck D);
void printDeck(Deck D);
void clearDeck(Deck &D);
void initDeckAwal(Deck &D, int &nextCardId);

#endif // DECK_H_INCLUDED
