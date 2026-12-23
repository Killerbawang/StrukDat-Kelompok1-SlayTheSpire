#ifndef COMBAT_H_INCLUDED
#define COMBAT_H_INCLUDED

#include "types.h"
#include "deck.h"
#include "queue.h"
#include "hand.h"
#include "stack.h"
#include <cstdlib>

void shuffleKeQueue(Deck &tempList, Queue &drawPile);
void reshuffleDiscard(Stack &discardPile, Queue &drawPile);
void drawCards(int n, Queue &drawPile, Hand &hand, Stack &discardPile);
void playCard(int nomorKartu, Player &P, Musuh &M, Queue &drawPile, Hand &hand, Stack &discardPile);
void endTurn(Player &P, Musuh &M, Queue &drawPile, Hand &hand, Stack &discardPile);
bool startCombat(Player &P, Deck playerDeck, Musuh M);

#endif // COMBAT_H_INCLUDED