#ifndef TYPES_H_INCLUDED
#define TYPES_H_INCLUDED

#include <iostream>
#include <string>

#define Nil NULL

using namespace std;

struct Card {
    int idCard;
    string namaCard;
    int cost;
    string jenisEfek; // "DAMAGE", "BLOCK", "DRAW"
    int nilaiEfek;
};

struct Node {
    int idNode;
    string namaNode;
    string tipeNode; // "MONSTER", "ELITE", "REST", "SHOP", "BOSS"
    int lantai;
    bool visited;
};

struct Player {
    int hp;
    int maxHp;
    int block;
    int energy;
    int maxEnergy;
    int gold;
    int posisi; // 0 = belum masuk lantai 1, 1..10 = idNode saat ini
};

struct Musuh {
    string namaMusuh;
    int hp;
    int damage;
};

#endif // TYPES_H_INCLUDED
