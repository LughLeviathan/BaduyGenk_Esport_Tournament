# Turnamen E-Sport: Tim dan Pemain

Tugas Besar Struktur Data, Topik 4 (MLL-00 dan BST), ditulis dalam C++.

Program konsol untuk mencatat tim dan pemain sebuah turnamen e-sport. Satu tim punya banyak
pemain, dan satu pemain hanya tergabung di satu tim. Peringkat pemain disimpan di sebuah
Binary Search Tree dengan poin sebagai kunci.

## Anggota Kelompok

| No|         Nama           |      NIM     |
|---|------------------------|--------------|
| 1 | Mahesa Putra Mulyawan  | 103032500146 |
| 2 | Ida Bagus Harell       | 103032540002 |
| 3 | Muhammad Fariz Muhtadi | 103032500144 |

## Struktur Data

| Struktur | Isi |
|----------|-----|
| Parent (MLL-00) | Tim: nama tim, asal kampus, pelatih |
| Child (MLL-00) | Pemain: ID, nickname, role, poin |
| BST | Peringkat pemain dengan kunci poin |

Hal yang perlu diketahui tentang rancangannya:

- Setiap tim menyimpan daftar pemainnya sendiri (`firstChild`). Relasi tim dan pemain
  adalah keberadaan pemain di dalam daftar milik tim.
- Tim dimasukkan dengan insert last, pemain dengan insert first, jadi kedua daftar memakai
  cara insert yang berbeda.
- Poin pemain bisa sama. Agar setiap node BST tetap unik, kunci dibandingkan berdasarkan poin
  lebih dulu, lalu ID pemain bila poinnya sama.
- Poin berubah selama turnamen. Setiap kali poin bertambah, node pemain dihapus dari BST lalu
  dimasukkan lagi di posisi yang baru.
- BST hanya menyimpan poin, ID, dan nickname. Nama tim dicari lewat MLL, sehingga transfer
  pemain antar tim tidak menyentuh BST.

## Fitur

**MLL (tim dan pemain)**

- Tambah tim dan pemain, hapus tim beserta pemainnya, hapus pemain (relasinya dengan tim ikut terhapus).
- Cari tim, cari pemain, cek apakah pemain tergabung di tim tertentu.
- Tampilkan semua tim beserta pemainnya, dan semua pemain beserta timnya.
- Hitung jumlah pemain sebuah tim dan jumlah tim dari seorang pemain.

**BST (peringkat pemain)**

- Insert, cari, dan hapus node (kasus daun, satu anak, dan dua anak).
- Traversal in-order, pre-order, post-order, dan reverse in-order.
- Poin terendah dan tertinggi, tinggi pohon, jumlah node, serta peringkat seorang pemain.

**Fitur khusus**

- Tambah poin pemain setelah pertandingan dan perbarui posisinya di BST.
- Papan peringkat pemain dari poin tertinggi (reverse in-order).
- Klasemen tim dan tim dengan total poin tertinggi.
- Diskualifikasi tim beserta seluruh pemainnya (MLL dan BST sama-sama diperbarui).

**Fitur saran**

- Jadwal pertandingan acak antar tim. Generator acaknya ditulis sendiri, jadi seed yang sama
  selalu menghasilkan jadwal yang sama di komputer mana pun.
- MVP per tim, yaitu pemain dengan poin tertinggi.
- Transfer pemain dari satu tim ke tim lain.

## Struktur File

```
mll.h, mll.cpp     ADT Multi Linked List (Tim dan Pemain)
bst.h, bst.cpp     ADT Binary Search Tree (peringkat pemain)
main.cpp           menu, fitur yang menggabungkan MLL dan BST, dan data contoh
README.md
FINAL_PROJECT_PROGRESS_REPORT_Turnamen_Esport.pdf
```

## Cara Menjalankan

Butuh compiler C++ yang mendukung C++11 (misalnya g++ dari MinGW di Windows).

```
g++ -std=c++11 main.cpp mll.cpp bst.cpp -o esport
```

Jalankan di Linux atau macOS:

```
./esport
```

Jalankan di Windows (Command Prompt):

```
esport.exe
```

## Menu Program

Program memuat data contoh (4 tim dan 12 pemain) saat dijalankan, jadi semua fitur bisa
langsung dicoba.

```
===== TURNAMEN E-SPORT: TIM DAN PEMAIN =====
1. Kelola tim & pemain (MLL)
2. Fitur turnamen
3. Peringkat pemain (BST)
0. Keluar
```

| Menu | Isi |
|------|-----|
| 1. Kelola tim & pemain | Tambah, hapus, cari, tampil, cek relasi, dan hitung (11 pilihan) |
| 2. Fitur turnamen | Tambah poin, papan peringkat, klasemen, diskualifikasi, jadwal acak, MVP, transfer (7 pilihan) |
| 3. Peringkat pemain | Cari peringkat, traversal, poin terendah dan tertinggi, tinggi dan jumlah node (6 pilihan) |

Contoh papan peringkat dari data awal (menu 2, lalu pilihan 2):

```
1. Blaze (P04) | Tim: Falcon | 140 poin
2. Lynx (P12) | Tim: Raptor | 130 poin
3. Viper (P01) | Tim: Phoenix | 120 poin
4. Ghost (P07) | Tim: Titan | 110 poin
5. Rogue (P08) | Tim: Titan | 100 poin
...
```

Contoh klasemen tim dari data awal (menu 2, lalu pilihan 3):

```
1. Raptor (UGM) | 3 pemain | total 310 poin
2. Falcon (ITB) | 3 pemain | total 300 poin
3. Phoenix (Telkom University) | 3 pemain | total 270 poin
4. Titan (Universitas Indonesia) | 3 pemain | total 250 poin
Tim dengan total poin tertinggi: Raptor (310 poin)
```

## Skenario Demo

1. Menu 2, pilihan 3: lihat klasemen awal, Raptor memimpin dengan 310 poin.
2. Menu 2, pilihan 1: tambah 65 poin ke pemain `P09`. Peringkatnya naik dan Titan menjadi pemimpin klasemen.
3. Menu 3, pilihan 3: lihat bentuk pohon dengan pre-order. Posisi `P09` sudah berpindah.
4. Menu 1, pilihan 4: hapus pemain `P08` dari tim `Titan`, lalu lihat pohonnya lagi (kasus hapus node dua anak).
5. Menu 2, pilihan 7: transfer `P12` ke tim `Phoenix`, lalu lihat klasemen lagi.
6. Menu 2, pilihan 5: buat jadwal acak dengan seed `7`, ulangi dengan seed yang sama dan hasilnya sama.
7. Menu 2, pilihan 4: diskualifikasi sebuah tim, lalu lihat papan peringkat.

## Ketentuan Tugas yang Dipenuhi

- ADT dipisah menjadi file header dan file implementasi.
- Tidak ada variabel global, semua subprogram menerima data lewat parameter.
- Tidak ada `break` maupun `return` di dalam perulangan.
- Library yang dipakai hanya `iostream` dan `string`.

## Laporan

Laporan progres (WBS, Gantt Chart, skenario uji, screenshot, dan kode sumber) ada di
[FINAL_PROJECT_PROGRESS_REPORT_Turnamen_Esport.pdf](FINAL_PROJECT_PROGRESS_REPORT_Turnamen_Esport.pdf).
