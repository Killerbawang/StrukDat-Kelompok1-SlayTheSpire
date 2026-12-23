#include "combat.h"

void shuffleKeQueue(Deck &tempList, Queue &drawPile) {
    int n = countDeck(tempList);
    while (n > 0) {
        int idx = rand() % n; // posisi acak 0 .. n-1
        adrD target = Nil;

        if (idx == 0) {
            deleteFirstDeck(tempList, target);
        } else {
            adrD prec = findKeDeck(tempList, idx); // node ke-idx (1-based) adalah sebelum idx (0-based)
            deleteAfterDeck(tempList, prec, target);
        }

        if (target != Nil) {
            Card c = target->info;
            dealokasiDeck(target);
            enqueue(drawPile, alokasiQueue(c));
        }
        n--;
    }
}

void reshuffleDiscard(Stack &discardPile, Queue &drawPile) {
    cout << "[Reshuffle] Draw pile habis! Mengocok ulang discard pile ke draw pile..." << endl;
    Deck tempList;
    createDeck(tempList);

    adrS sNode;
    while (!isEmptyStack(discardPile)) {
        pop(discardPile, sNode);
        Card c = sNode->info;
        dealokasiStack(sNode);
        insertLastDeck(tempList, alokasiDeck(c));
    }

    shuffleKeQueue(tempList, drawPile);
}

void drawCards(int n, Queue &drawPile, Hand &hand, Stack &discardPile) {
    for (int i = 0; i < n; i++) {
        if (isEmptyQueue(drawPile)) {
            if (isEmptyStack(discardPile)) {
                break; // Draw pile dan discard pile sama-sama kosong
            }
            reshuffleDiscard(discardPile, drawPile);
        }

        if (!isEmptyQueue(drawPile)) {
            adrQ qNode;
            dequeue(drawPile, qNode);
            Card c = qNode->info;
            dealokasiQueue(qNode);
            insertLastHand(hand, alokasiHand(c));
        }
    }
}

void playCard(int nomorKartu, Player &P, Musuh &M, Queue &drawPile, Hand &hand, Stack &discardPile) {
    adrH target = findKeHand(hand, nomorKartu);
    if (target == Nil) {
        cout << "Nomor kartu tidak valid!" << endl;
        return;
    }

    if (P.energy < target->info.cost) {
        cout << "Energy tidak cukup untuk memainkan " << target->info.namaCard
             << " (Butuh: " << target->info.cost << ", Tersisa: " << P.energy << ")." << endl;
        return;
    }

    Card c = target->info;
    P.energy -= c.cost;

    // Hapus dari hand (DLL) dan pindahkan ke discard pile (Stack)
    deleteNodeHand(hand, target);
    dealokasiHand(target);
    push(discardPile, alokasiStack(c));

    // Jalankan efek kartu
    if (c.jenisEfek == "DAMAGE") {
        M.hp -= c.nilaiEfek;
        if (M.hp < 0) M.hp = 0;
        cout << c.namaCard << " dimainkan. Musuh menerima " << c.nilaiEfek
             << " damage (HP musuh: " << M.hp << "). Energy tersisa: " << P.energy << "." << endl;
    } else if (c.jenisEfek == "BLOCK") {
        P.block += c.nilaiEfek;
        cout << c.namaCard << " dimainkan. Block bertambah " << c.nilaiEfek
             << " (Block saat ini: " << P.block << "). Energy tersisa: " << P.energy << "." << endl;
    } else if (c.jenisEfek == "DRAW") {
        cout << c.namaCard << " dimainkan. Menarik " << c.nilaiEfek
             << " kartu... Energy tersisa: " << P.energy << "." << endl;
        drawCards(c.nilaiEfek, drawPile, hand, discardPile);
    }
}

void endTurn(Player &P, Musuh &M, Queue &drawPile, Hand &hand, Stack &discardPile) {
    // Buang seluruh sisa kartu di hand ke discard pile
    adrH hNode;
    while (!isEmptyHand(hand)) {
        deleteFirstHand(hand, hNode);
        Card c = hNode->info;
        dealokasiHand(hNode);
        push(discardPile, alokasiStack(c));
    }
    cout << "\n[End Turn] Sisa kartu di hand dibuang ke discard pile." << endl;

    // Giliran musuh menyerang
    if (M.hp > 0) {
        int damageMasuk = 0;
        if (P.block >= M.damage) {
            P.block -= M.damage;
            damageMasuk = 0;
        } else {
            damageMasuk = M.damage - P.block;
            P.block = 0;
            P.hp -= damageMasuk;
            if (P.hp < 0) P.hp = 0;
        }
        cout << M.namaMusuh << " menyerang sebesar " << M.damage
             << " damage! Damage masuk ke HP: " << damageMasuk
             << " (HP kamu: " << P.hp << "/" << P.maxHp << ")." << endl;
    }

    // Jika keduanya masih hidup, mulai giliran baru pemain
    if (P.hp > 0 && M.hp > 0) {
        P.block = 0;
        P.energy = P.maxEnergy;
        drawCards(5, drawPile, hand, discardPile);
    }
}

bool startCombat(Player &P, Deck playerDeck, Musuh M) {
    Deck tempList;
    Queue drawPile;
    Hand hand;
    Stack discardPile;

    createDeck(tempList);
    createQueue(drawPile);
    createHand(hand);
    createStack(discardPile);

    // Salin seluruh deck pemain ke list sementara agar deck asli tetap utuh
    adrD dCurr = playerDeck.first;
    while (dCurr != Nil) {
        insertLastDeck(tempList, alokasiDeck(dCurr->info));
        dCurr = dCurr->next;
    }

    // Kocok ke draw pile dan tarik 5 kartu awal
    shuffleKeQueue(tempList, drawPile);
    P.block = 0;
    P.energy = P.maxEnergy;
    drawCards(5, drawPile, hand, discardPile);

    int pilihan;
    while (P.hp > 0 && M.hp > 0) {
        cout << "\n=== COMBAT: " << M.namaMusuh
             << " (HP " << M.hp << " | Serang " << M.damage << ") ===" << endl;
        cout << "HP: " << P.hp << "/" << P.maxHp
             << " | Block: " << P.block
             << " | Energy: " << P.energy << "/" << P.maxEnergy << endl;
        cout << "Draw pile: " << countQueue(drawPile) << " kartu"
             << " | Discard pile: " << countStack(discardPile) << " kartu" << endl;
        cout << "Hand:" << endl;
        printHand(hand);

        cout << "\n1. Mainkan kartu" << endl;
        cout << "2. Lihat draw pile" << endl;
        cout << "3. Lihat discard pile" << endl;
        cout << "4. End turn" << endl;
        cout << "Pilihan: ";
        cin >> pilihan;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Input harus berupa angka!" << endl;
            continue;
        }

        if (pilihan == 1) {
            if (isEmptyHand(hand)) {
                cout << "Hand kosong, tidak ada kartu yang bisa dimainkan." << endl;
            } else {
                int nomorKartu;
                cout << "Nomor kartu: ";
                cin >> nomorKartu;
                if (cin.fail()) {
                    cin.clear();
                    cin.ignore(1000, '\n');
                    cout << "Nomor kartu harus berupa angka!" << endl;
                } else {
                    playCard(nomorKartu, P, M, drawPile, hand, discardPile);
                }
            }
        } else if (pilihan == 2) {
            cout << "\n--- Isi Draw Pile (Depan ke Belakang) ---" << endl;
            printQueue(drawPile);
        } else if (pilihan == 3) {
            cout << "\n--- Isi Discard Pile (Puncak ke Bawah) ---" << endl;
            printStack(discardPile);
        } else if (pilihan == 4) {
            endTurn(P, M, drawPile, hand, discardPile);
        } else {
            cout << "Pilihan tidak valid." << endl;
        }
    }

    // Bersihkan seluruh pile setelah combat selesai
    clearQueue(drawPile);
    clearHand(hand);
    clearStack(discardPile);

    if (P.hp > 0) {
        cout << "\n>>> MENANG! " << M.namaMusuh << " berhasil dikalahkan! <<<" << endl;
        return true;
    } else {
        cout << "\n>>> KALAH! HP kamu habis di hadapan " << M.namaMusuh << "... <<<" << endl;
        return false;
    }
}