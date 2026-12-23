#ifndef HAND_H_INCLUDED
#define HAND_H_INCLUDED

#include "types.h"

typedef struct ElmHand *adrH;

struct ElmHand {
    Card info;
    adrH next;
    adrH prev;
};

struct Hand {
    adrH first;
    adrH last;
};

void createHand(Hand &H);
bool isEmptyHand(Hand H);
adrH alokasiHand(Card x);
void dealokasiHand(adrH &P);
void insertLastHand(Hand &H, adrH P);
void deleteFirstHand(Hand &H, adrH &P);
void deleteLastHand(Hand &H, adrH &P);
void deleteNodeHand(Hand &H, adrH P);
adrH findKeHand(Hand H, int nomor);
int countHand(Hand H);
void printHand(Hand H);
void clearHand(Hand &H);

#endif // HAND_H_INCLUDED