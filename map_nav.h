#ifndef MAP_NAV_H_INCLUDED
#define MAP_NAV_H_INCLUDED

#include "types.h"
#include "deck.h"
#include "graph.h"
#include "combat.h"

void initPeta(Graph &G);
void tampilkanPilihanNode(Graph G, int posisiPlayer);
bool pindahNode(Graph &G, Player &P, int idTujuan);
bool adaJalur(Graph G, int idAsal, int idTujuan);
void prosesRest(Player &P);
void prosesShop(Player &P, Deck &playerDeck, int &nextCardId);
bool masukNode(Graph &G, Player &P, Deck &playerDeck, int &nextCardId, bool &bossKalah);

#endif // MAP_NAV_H_INCLUDED
