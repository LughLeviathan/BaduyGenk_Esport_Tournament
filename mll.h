#ifndef MLL_H_INCLUDED
#define MLL_H_INCLUDED

#include <iostream>
#include <string>
using namespace std;

/* ===== MLL-00: Parent = Tim, Child = Pemain =====
   Setiap parent menyimpan list child miliknya sendiri (firstChild).
   Relasi "pemain tergabung di tim" = keberadaan child di list milik parent. */

struct Pemain {
    string id;
    string nickname;
    string role;
    int poin;
};

struct Tim {
    string nama;
    string kampus;
    string pelatih;
};

typedef struct ElmPemain *adrChild;
typedef struct ElmTim *adrParent;

struct ElmPemain {
    Pemain info;
    adrChild next;
};

struct ElmTim {
    Tim info;
    adrParent next;
    adrChild firstChild;
};

struct ListParent {
    adrParent first;
};

enum StatusTransfer {
    TRANSFER_BERHASIL,
    TRANSFER_PEMAIN_TIDAK_ADA,
    TRANSFER_TIM_TIDAK_ADA,
    TRANSFER_TIM_SAMA
};

/* --- Pembuatan & alokasi --- */
void createListParent(ListParent &L);
adrParent alokasiParent(Tim x);
adrChild alokasiChild(Pemain x);

/* --- Insert (cara berbeda antar-list) --- */
void insertLastParent(ListParent &L, adrParent P);   // tim: insert last
void insertFirstChild(adrParent P, adrChild C);      // pemain: insert first

/* --- Pencarian --- */
adrParent findParent(ListParent L, string nama);
adrChild findChild(adrParent P, string id);
adrChild findChildGlobal(ListParent L, string id, adrParent &P);
bool isRelated(ListParent L, string namaTim, string id);

/* --- Penghapusan --- */
adrChild lepasChild(adrParent P, string id);         // hapus RELASI (node tidak di-delete)
bool hapusChild(ListParent L, string namaTim, string id);
bool hapusParent(ListParent &L, string nama);

/* --- Tampilan --- */
void tampilPemain(adrChild C);
void tampilTim(adrParent P);
void showAllParent(ListParent L);
void showAllChild(ListParent L);

/* --- Hitung --- */
int countParent(ListParent L);
int countChild(adrParent P);
int countParentOfChild(ListParent L, string id);
int hitungTotalPoin(adrParent P);

/* --- Fungsionalitas khusus & saran --- */
adrParent timPoinTertinggi(ListParent L);
void tampilKlasemen(ListParent L);
adrChild pemainMVP(adrParent P);
StatusTransfer pindahPemain(ListParent L, string id, string namaTujuan);
int acak(int &state, int batas);
void jadwalAcak(ListParent L, int seed);

#endif // MLL_H_INCLUDED
