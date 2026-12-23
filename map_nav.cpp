#include "map_nav.h"

void initPeta(Graph &G) {
    clearGraph(G);

    // 10 Node sesuai Bagian 8 Dokumen Pendamping
    addVertex(G, {1, "M1", "MONSTER", 1, false});
    addVertex(G, {2, "M2", "MONSTER", 1, false});
    addVertex(G, {3, "R1", "REST", 2, false});
    addVertex(G, {4, "M3", "MONSTER", 2, false});
    addVertex(G, {5, "E1", "ELITE", 2, false});
    addVertex(G, {6, "S1", "SHOP", 3, false});
    addVertex(G, {7, "M4", "MONSTER", 3, false});
    addVertex(G, {8, "R2", "REST", 4, false});
    addVertex(G, {9, "M5", "MONSTER", 4, false});
    addVertex(G, {10, "BOSS", "BOSS", 5, false});

    // 13 Edge sesuai Bagian 8 Dokumen Pendamping
    addEdge(G, 1, 3);  // M1 -> R1
    addEdge(G, 1, 4);  // M1 -> M3
    addEdge(G, 2, 4);  // M2 -> M3
    addEdge(G, 2, 5);  // M2 -> E1
    addEdge(G, 3, 6);  // R1 -> S1
    addEdge(G, 4, 6);  // M3 -> S1
    addEdge(G, 4, 7);  // M3 -> M4
    addEdge(G, 5, 7);  // E1 -> M4
    addEdge(G, 6, 8);  // S1 -> R2
    addEdge(G, 6, 9);  // S1 -> M5
    addEdge(G, 7, 9);  // M4 -> M5
    addEdge(G, 8, 10); // R2 -> BOSS
    addEdge(G, 9, 10); // M5 -> BOSS
}

void tampilkanPilihanNode(Graph G, int posisiPlayer) {
    cout << "\nPilihan node tujuan berikutnya:" << endl;
    if (posisiPlayer == 0) {
        adrV V = G.firstVertex;
        while (V != Nil) {
            if (V->info.lantai == 1) {
                cout << "  [ID " << V->info.idNode << "] " << V->info.namaNode
                     << " (" << V->info.tipeNode << " - Lantai " << V->info.lantai << ")" << endl;
            }
            V = V->next;
        }
        return;
    }

    adrV curr = findVertex(G, posisiPlayer);
    if (curr == Nil || curr->firstEdge == Nil) {
        cout << "  Tidak ada node lanjutan." << endl;
        return;
    }

    adrE E = curr->firstEdge;
    while (E != Nil) {
        cout << "  [ID " << E->tujuan->info.idNode << "] " << E->tujuan->info.namaNode
             << " (" << E->tujuan->info.tipeNode << " - Lantai " << E->tujuan->info.lantai << ")" << endl;
        E = E->next;
    }
}

bool pindahNode(Graph &G, Player &P, int idTujuan) {
    if (P.posisi == 0) {
        adrV target = findVertex(G, idTujuan);
        if (target != Nil && target->info.lantai == 1) {
            P.posisi = idTujuan;
            target->info.visited = true;
            cout << "Kamu melangkah masuk ke node " << target->info.namaNode
                 << " (" << target->info.tipeNode << ")." << endl;
            return true;
        }
        cout << "Tujuan tidak valid! Pilih node di Lantai 1 (ID 1 atau 2)." << endl;
        return false;
    }

    adrV curr = findVertex(G, P.posisi);
    if (curr == Nil) return false;

    adrE E = curr->firstEdge;
    while (E != Nil) {
        if (E->tujuan->info.idNode == idTujuan) {
            P.posisi = idTujuan;
            E->tujuan->info.visited = true;
            cout << "Berpindah ke node " << E->tujuan->info.namaNode
                 << " (" << E->tujuan->info.tipeNode << ")." << endl;
            return true;
        }
        E = E->next;
    }

    cout << "Node tujuan tidak terhubung dari posisimu saat ini!" << endl;
    return false;
}

bool dfsCari(adrV curr, int idTujuan, bool visitedDfs[]) {
    if (curr == Nil) return false;
    if (curr->info.idNode == idTujuan) return true;

    visitedDfs[curr->info.idNode] = true;
    adrE E = curr->firstEdge;
    while (E != Nil) {
        if (E->tujuan != Nil && !visitedDfs[E->tujuan->info.idNode]) {
            if (dfsCari(E->tujuan, idTujuan, visitedDfs)) {
                return true;
            }
        }
        E = E->next;
    }
    return false;
}

bool adaJalur(Graph G, int idAsal, int idTujuan) {
    bool visitedDfs[50];
    for (int i = 0; i < 50; i++) {
        visitedDfs[i] = false;
    }

    if (idAsal == 0) {
        adrV V = G.firstVertex;
        while (V != Nil) {
            if (V->info.lantai == 1) {
                for (int i = 0; i < 50; i++) visitedDfs[i] = false;
                if (dfsCari(V, idTujuan, visitedDfs)) return true;
            }
            V = V->next;
        }
        return false;
    }

    adrV start = findVertex(G, idAsal);
    return dfsCari(start, idTujuan, visitedDfs);
}

void prosesRest(Player &P) {
    cout << "\n=== REST SITE (Api Unggun) ===" << endl;
    int pulih = 24; // 30% dari maxHp 80
    int hpAwal = P.hp;
    P.hp += pulih;
    if (P.hp > P.maxHp) P.hp = P.maxHp;
    cout << "Kamu beristirahat dan memulihkan " << (P.hp - hpAwal) << " HP." << endl;
    cout << "HP saat ini: " << P.hp << "/" << P.maxHp << endl;
}

void prosesShop(Player &P, Deck &playerDeck, int &nextCardId) {
    int pilihan = -1;
    while (pilihan != 0) {
        cout << "\n=== MERCHANT SHOP (Gold kamu: " << P.gold << ") ===" << endl;
        cout << "1. Beli Kartu (Tambah ke Deck)" << endl;
        cout << "2. Buang Kartu dari Deck (Biaya: 25 Gold)" << endl;
        cout << "3. Lihat Deck Saat Ini" << endl;
        cout << "0. Selesai & Keluar Shop" << endl;
        cout << "Pilihan: ";
        cin >> pilihan;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Input harus berupa angka!" << endl;
            pilihan = -1;
            continue;
        }

        if (pilihan == 1) {
            cout << "\n--- Katalog Kartu Shop ---" << endl;
            cout << "1. Shrug Off     (Cost 1 | BLOCK 8)   - 35 Gold" << endl;
            cout << "2. Heavy Blade   (Cost 2 | DAMAGE 14) - 45 Gold" << endl;
            cout << "3. Battle Trance (Cost 0 | DRAW 3)    - 40 Gold" << endl;
            cout << "0. Batal" << endl;
            cout << "Pilih kartu: ";
            int beli;
            cin >> beli;

            if (cin.fail()) {
                cin.clear();
                cin.ignore(1000, '\n');
                cout << "Input tidak valid!" << endl;
                continue;
            }

            if (beli == 1) {
                if (P.gold >= 35) {
                    P.gold -= 35;
                    Card c = {nextCardId++, "Shrug Off", 1, "BLOCK", 8};
                    insertLastDeck(playerDeck, alokasiDeck(c));
                    cout << "Shrug Off berhasil ditambahkan ke deck! Sisa gold: " << P.gold << endl;
                } else {
                    cout << "Gold tidak cukup!" << endl;
                }
            } else if (beli == 2) {
                if (P.gold >= 45) {
                    P.gold -= 45;
                    Card c = {nextCardId++, "Heavy Blade", 2, "DAMAGE", 14};
                    insertLastDeck(playerDeck, alokasiDeck(c));
                    cout << "Heavy Blade berhasil ditambahkan ke deck! Sisa gold: " << P.gold << endl;
                } else {
                    cout << "Gold tidak cukup!" << endl;
                }
            } else if (beli == 3) {
                if (P.gold >= 40) {
                    P.gold -= 40;
                    Card c = {nextCardId++, "Battle Trance", 0, "DRAW", 3};
                    insertLastDeck(playerDeck, alokasiDeck(c));
                    cout << "Battle Trance berhasil ditambahkan ke deck! Sisa gold: " << P.gold << endl;
                } else {
                    cout << "Gold tidak cukup!" << endl;
                }
            }
        } else if (pilihan == 2) {
            if (P.gold < 25) {
                cout << "Gold tidak cukup untuk membuang kartu (butuh 25 Gold)." << endl;
            } else if (countDeck(playerDeck) <= 5) {
                cout << "Deck minimal harus berisi 5 kartu!" << endl;
            } else {
                cout << "\n--- Pilih Nomor Kartu yang Akan Dibuang ---" << endl;
                printDeck(playerDeck);
                cout << "Nomor kartu (0 untuk batal): ";
                int nomor;
                cin >> nomor;

                if (cin.fail() || nomor < 0 || nomor > countDeck(playerDeck)) {
                    cin.clear();
                    cin.ignore(1000, '\n');
                    cout << "Nomor kartu tidak valid!" << endl;
                } else if (nomor > 0) {
                    adrD dihapus = Nil;
                    if (nomor == 1) {
                        deleteFirstDeck(playerDeck, dihapus);
                    } else {
                        adrD prec = findKeDeck(playerDeck, nomor - 1);
                        deleteAfterDeck(playerDeck, prec, dihapus);
                    }
                    if (dihapus != Nil) {
                        P.gold -= 25;
                        cout << "Kartu " << dihapus->info.namaCard
                             << " berhasil dihapus dari deck! Sisa gold: " << P.gold << endl;
                        dealokasiDeck(dihapus);
                    }
                }
            }
        } else if (pilihan == 3) {
            cout << "\n--- Deck Pemain Saat Ini (" << countDeck(playerDeck) << " kartu) ---" << endl;
            printDeck(playerDeck);
        }
    }
}

bool masukNode(Graph &G, Player &P, Deck &playerDeck, int &nextCardId, bool &bossKalah) {
    adrV curr = findVertex(G, P.posisi);
    if (curr == Nil) return false;

    string tipe = curr->info.tipeNode;
    if (tipe == "MONSTER") {
        Musuh m = {"Monster (" + curr->info.namaNode + ")", 30, 6};
        bool menang = startCombat(P, playerDeck, m);
        if (menang) {
            P.gold += 20;
            cout << "Hadiah combat: +20 Gold (Total Gold: " << P.gold << ")." << endl;
        }
        return menang;
    } else if (tipe == "ELITE") {
        Musuh m = {"Elite (" + curr->info.namaNode + ")", 50, 10};
        bool menang = startCombat(P, playerDeck, m);
        if (menang) {
            P.gold += 40;
            cout << "Hadiah elite: +40 Gold (Total Gold: " << P.gold << ")." << endl;
        }
        return menang;
    } else if (tipe == "BOSS") {
        Musuh m = {"BOSS PENJAGA MENARA", 80, 14};
        bool menang = startCombat(P, playerDeck, m);
        if (menang) {
            P.gold += 100;
            bossKalah = true;
        }
        return menang;
    } else if (tipe == "REST") {
        prosesRest(P);
        return true;
    } else if (tipe == "SHOP") {
        prosesShop(P, playerDeck, nextCardId);
        return true;
    }
    return true;
}
