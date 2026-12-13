#ifndef MLL_H_INCLUDED
#define MLL_H_INCLUDED

#include <iostream>
#include <string>
using namespace std;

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

void createListParent(ListParent &L);
adrParent alokasiParent(Tim x);
adrChild alokasiChild(Pemain x);

void insertLastParent(ListParent &L, adrParent P);
void insertFirstChild(adrParent P, adrChild C);

adrParent findParent(ListParent L, string nama);
adrChild findChild(adrParent P, string id);
adrChild findChildGlobal(ListParent L, string id, adrParent &P);
bool isRelated(ListParent L, string namaTim, string id);

adrChild lepasChild(adrParent P, string id);
bool hapusChild(ListParent L, string namaTim, string id);
bool hapusParent(ListParent &L, string nama);

void tampilPemain(adrChild C);
void tampilTim(adrParent P);
void showAllParent(ListParent L);
void showAllChild(ListParent L);

int countParent(ListParent L);
int countChild(adrParent P);
int countParentOfChild(ListParent L, string id);
int hitungTotalPoin(adrParent P);

adrParent timPoinTertinggi(ListParent L);
void tampilKlasemen(ListParent L);
adrChild pemainMVP(adrParent P);
StatusTransfer pindahPemain(ListParent L, string id, string namaTujuan);
int acak(int &state, int batas);
void jadwalAcak(ListParent L, int seed);

#endif
