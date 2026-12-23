#include <iostream>
#include <cstdlib>
#include <ctime>
#include "types.h"
#include "deck.h"
#include "graph.h"
#include "combat.h"
#include "map_nav.h"

using namespace std;

void jalankanRun(Player &P, Deck &playerDeck, Graph &peta, int &nextCardId) {
    bool bossKalah = false;
    int pilihan = -1;

    while (P.hp > 0 && !bossKalah) {
        cout << "\n==========================================" << endl;
        cout << "STATUS RUN | HP: " << P.hp << "/" << P.maxHp
             << " | Gold: " << P.gold
             << " | Deck: " << countDeck(playerDeck) << " kartu" << endl;
        if (P.posisi == 0) {
            cout << "Posisi saat ini: Pintu Masuk Menara (Lantai 0)" << endl;
        } else {
            adrV curr = findVertex(peta, P.posisi);
            cout << "Posisi saat ini: " << curr->info.namaNode
                 << " (" << curr->info.tipeNode << " - Lantai " << curr->info.lantai << ")" << endl;
        }
        cout << "==========================================" << endl;
        cout << "1. Pilih & Pindah ke Node Berikutnya" << endl;
        cout << "2. Lihat Peta Menara" << endl;
        cout << "3. Lihat Deck Pemain" << endl;
        cout << "4. Cek Jalur Menuju Boss (DFS)" << endl;
        cout << "0. Menyerah & Kembali ke Menu Utama" << endl;
        cout << "Pilihan: ";
        cin >> pilihan;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Input harus berupa angka!" << endl;
            continue;
        }

        if (pilihan == 1) {
            tampilkanPilihanNode(peta, P.posisi);
            cout << "Masukkan ID node tujuan (0 untuk batal): ";
            int idTujuan;
            cin >> idTujuan;

            if (cin.fail()) {
                cin.clear();
                cin.ignore(1000, '\n');
                cout << "ID node harus berupa angka!" << endl;
            } else if (idTujuan != 0) {
                if (pindahNode(peta, P, idTujuan)) {
                    bool selamat = masukNode(peta, P, playerDeck, nextCardId, bossKalah);
                    if (!selamat) {
                        cout << "\n=== RUN BERAKHIR (GAME OVER) ===" << endl;
                        break;
                    }
                    if (bossKalah) {
                        cout << "\n==========================================" << endl;
                        cout << "SELAMAT! KAMU MENAKLUKKAN BOSS MENARA!" << endl;
                        cout << "Sisa HP: " << P.hp << "/" << P.maxHp << " | Total Gold: " << P.gold << endl;
                        cout << "==========================================" << endl;
                        break;
                    }
                }
            }
        } else if (pilihan == 2) {
            printGraph(peta, P.posisi);
        } else if (pilihan == 3) {
            cout << "\n--- Deck Pemain (" << countDeck(playerDeck) << " kartu) ---" << endl;
            printDeck(playerDeck);
        } else if (pilihan == 4) {
            if (adaJalur(peta, P.posisi, 10)) {
                cout << "[DFS] Jalur menuju BOSS (ID 10) TERSEDIA dari posisimu saat ini." << endl;
            } else {
                cout << "[DFS] Tidak ditemukan jalur menuju BOSS." << endl;
            }
        } else if (pilihan == 0) {
            cout << "Run dihentikan." << endl;
            break;
        } else {
            cout << "Pilihan tidak valid." << endl;
        }
    }
}

int main() {
    srand(time(0));

    Deck playerDeck;
    Graph peta;
    Player player;
    int nextCardId = 1;
    bool sudahMulai = false;

    createDeck(playerDeck);
    createGraph(peta);

    int menu = -1;
    while (menu != 0) {
        cout << "\n==========================================" << endl;
        cout << "  SLAY THE SPIRE - CONSOLE EDITION (C++)  " << endl;
        cout << "  Deck Cycling & Map Navigation Simulator " << endl;
        cout << "==========================================" << endl;
        cout << "1. Mulai Run Baru" << endl;
        cout << "2. Lihat Deck" << endl;
        cout << "3. Lihat Peta" << endl;
        cout << "0. Keluar" << endl;
        cout << "Pilihan: ";
        cin >> menu;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Input harus berupa angka!" << endl;
            menu = -1;
            continue;
        }

        if (menu == 1) {
            player.maxHp = 80;
            player.hp = 80;
            player.block = 0;
            player.maxEnergy = 3;
            player.energy = 3;
            player.gold = 50;
            player.posisi = 0;

            initDeckAwal(playerDeck, nextCardId);
            initPeta(peta);
            sudahMulai = true;

            cout << "\nRun baru dimulai! Deck awal (10 kartu) dan peta menara telah disiapkan." << endl;
            jalankanRun(player, playerDeck, peta, nextCardId);
        } else if (menu == 2) {
            if (!sudahMulai) {
                cout << "Belum ada run yang dimulai. Pilih '1. Mulai Run Baru' terlebih dahulu." << endl;
            } else {
                cout << "\n--- Deck Pemain (" << countDeck(playerDeck) << " kartu) ---" << endl;
                printDeck(playerDeck);
            }
        } else if (menu == 3) {
            if (!sudahMulai) {
                cout << "Belum ada run yang dimulai. Pilih '1. Mulai Run Baru' terlebih dahulu." << endl;
            } else {
                printGraph(peta, player.posisi);
            }
        } else if (menu == 0) {
            cout << "Terima kasih telah bermain!" << endl;
        } else {
            cout << "Pilihan tidak valid." << endl;
        }
    }

    clearDeck(playerDeck);
    clearGraph(peta);
    return 0;
}
