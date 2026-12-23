# Slay the Spire — Deck Cycling & Map Navigation (Console C++)

Tugas Besar Mata Kuliah Struktur Data — Semester Ganjil 2026/2027  
Program Studi S1 Informatika PJJ, Telkom University

## Anggota Kelompok
1. **Muhammad Fathan Yusrizal (1304221036)** — ADT Queue, Stack, Doubly Linked List, & Mekanik Deck Cycling (Combat)
2. **Hermawan (1304221093)** — ADT Singly Linked List, Directed Graph, & Mekanik Map Navigation (Rest, Shop, DFS)

## Deskripsi Proyek
Program ini merupakan simulasi berbasis console dalam bahasa C++ yang mereplikasi dua mekanik utama dari game *Slay the Spire*:
1. **Deck Cycling**: Perpindahan kartu secara dinamis antara *Draw Pile*, *Hand*, dan *Discard Pile* lengkap dengan manajemen *energy*, *block*, *damage*, serta *reshuffle* otomatis saat *draw pile* habis.
2. **Map Navigation**: Penjelajahan peta menara bercabang 5 lantai (10 node, 13 edge) dari lantai dasar menuju *Boss*, mencakup node *Monster*, *Elite*, *Rest Site*, *Shop*, serta pengecekan ketersediaan jalur menuju *Boss* menggunakan algoritma *Depth-First Search* (DFS).

Seluruh struktur data diimplementasikan secara mandiri menggunakan *pointer* tanpa library container STL (`std::vector`, `std::stack`, `std::queue`, `std::list`, dan sejenisnya).

## Struktur Data yang Digunakan
- **Singly Linked List (`deck.h`, `deck.cpp`)**: Menyimpan koleksi kartu permanen pemain (*Deck*) selama satu *run*.
- **Queue (`queue.h`, `queue.cpp`)**: Memodelkan *Draw Pile* dengan prinsip FIFO untuk menjaga urutan kartu hasil pengocokan (*shuffle*).
- **Doubly Linked List (`hand.h`, `hand.cpp`)**: Memodelkan *Hand* pemain agar kartu di posisi mana pun dapat dipilih dan dihapus langsung menggunakan pointer `prev` dan `next`.
- **Stack (`stack.h`, `stack.cpp`)**: Memodelkan *Discard Pile* dengan prinsip LIFO sehingga kartu yang terakhir dibuang berada di puncak (`peek`).
- **Directed Graph - Adjacency List (`graph.h`, `graph.cpp`)**: Memodelkan peta bercabang antar lantai di mana satu node tujuan dapat dicapai dari beberapa jalur berbeda.

## Fitur Utama
- Memulai *run* baru dengan 10 kartu awal (5 Strike, 4 Defend, 1 Bash) dan 50 Gold.
- Pertarungan (*Combat*) berbasis giliran: menarik 5 kartu per giliran, memainkan kartu sesuai *energy*, melihat isi *draw pile* dan *discard pile*, mengakhiri giliran (*end turn*), serta *reshuffle* otomatis.
- Navigasi peta bercabang antar lantai beserta visualisasi status kunjungan (`VISITED`) dan posisi pemain saat ini.
- Pengecekan ketersediaan jalur menuju *Boss* menggunakan algoritma *Depth-First Search* (DFS).
- Interaksi *Rest Site* (pemulihan HP) dan *Merchant Shop* (membeli kartu baru atau menghapus kartu dari deck menggunakan Gold).

## Struktur File Proyek
```text
StrukDat-Kelompok1-SlayTheSpire/
├── main.cpp                 # Entry point & menu utama program
├── types.h                  # Definisi struct data (Card, Node, Edge, Player, dll.)
├── deck.h / deck.cpp        # ADT Singly Linked List (Deck permanen)
├── queue.h / queue.cpp      # ADT Queue (Draw Pile)
├── hand.h / hand.cpp        # ADT Doubly Linked List (Hand)
├── stack.h / stack.cpp      # ADT Stack (Discard Pile)
├── graph.h / graph.cpp      # ADT Directed Graph & DFS (Peta Menara)
├── combat.h / combat.cpp    # Logika pertarungan & Deck Cycling
└── map_nav.h / map_nav.cpp  # Logika navigasi peta, Rest Site, & Shop
```

## Cara Menjalankan Program

### Prasyarat
- Compiler C++ (**GCC / MinGW-w64**) yang sudah terpasang dan terdaftar di environment variable `PATH`.
- **Visual Studio Code** dengan ekstensi **C/C++** dari Microsoft (jika menjalankan lewat VS Code).

### Opsi 1: Menggunakan Terminal / Command Prompt (`g++`)
1. Clone repository ini ke komputer lokal dan masuk ke direktorinya:
   ```bash
   git clone https://github.com/Killerbawang/StrukDat-Kelompok1-SlayTheSpire
   cd StrukDat-Kelompok1-SlayTheSpire
   ```
2. Kompilasi seluruh file `.cpp` menjadi satu file executable:
   ```bash
   g++ main.cpp deck.cpp queue.cpp stack.cpp hand.cpp combat.cpp graph.cpp map_nav.cpp -o slay_the_spire
   ```
3. Jalankan aplikasi sesuai sistem operasi yang digunakan:
   - **Windows (PowerShell):**
     ```powershell
     .\slay_the_spire.exe
     ```
   - **Windows (CMD):**
     ```cmd
     slay_the_spire.exe
     ```
   - **Linux / macOS:**
     ```bash
     ./slay_the_spire
     ```

### Opsi 2: Menggunakan Visual Studio Code (VS Code)
1. Clone repository ini, lalu buka folder proyek di VS Code melalui menu **File > Open Folder...**.
2. Buka **Integrated Terminal** di dalam VS Code dengan menekan shortcut `` Ctrl + ` `` (atau klik menu **Terminal > New Terminal**).
3. Jalankan perintah build berikut di terminal VS Code untuk mengompilasi seluruh file sumber:
   ```bash
   g++ main.cpp deck.cpp queue.cpp stack.cpp hand.cpp combat.cpp graph.cpp map_nav.cpp -o slay_the_spire
   ```
4. Setelah file executable terbentuk tanpa error, jalankan program langsung di terminal VS Code:
   - **Windows:** `.\slay_the_spire.exe`
   - **Linux / macOS:** `./slay_the_spire`

> **Catatan:** Jangan menggunakan tombol *Run Code* tunggal pada file `main.cpp` saja karena proyek ini terdiri dari beberapa file `.cpp` yang harus dikompilasi secara bersamaan.

## Cara Penggunaan Aplikasi
1. **Menu Utama:** Pilih opsi mulai *run* baru untuk menginisialisasi deck awal (10 kartu), status pemain (HP & Energy), serta peta menara 5 lantai.
2. **Navigasi Peta (Map Navigation):**
   - Lihat daftar node lantai berikutnya yang terhubung dengan posisi pemain saat ini.
   - Gunakan fitur **Cek Jalur ke Boss (DFS)** untuk memastikan rute menuju node puncak masih tersedia.
   - Pilih ID node tujuan untuk berpindah lantai dan memicu event sesuai tipe node (*Monster/Elite*, *Rest Site*, atau *Shop*).
3. **Pertarungan (Combat):**
   - Setiap giliran dimulai dengan menarik 5 kartu dari *Draw Pile* (Queue) ke *Hand* (Doubly Linked List).
   - Masukkan nomor kartu pada *Hand* untuk memainkannya selama *Energy* mencukupi; kartu yang selesai dipakai otomatis masuk ke *Discard Pile* (Stack).
   - Pilih opsi **End Turn** untuk membuang sisa kartu di tangan dan menerima serangan musuh, atau cek isi tumpukan kartu lewat menu inspeksi.
4. **Kondisi Selesai:** Simulasi berakhir ketika pemain berhasil mengalahkan **Boss** di lantai puncak atau saat HP pemain mencapai `0`.