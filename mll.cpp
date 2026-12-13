#include "mll.h"

void createListParent(ListParent &L) {
    L.first = nullptr;
}

adrParent alokasiParent(Tim x) {
    adrParent P = new ElmTim;
    P->info = x;
    P->next = nullptr;
    P->firstChild = nullptr;
    return P;
}

adrChild alokasiChild(Pemain x) {
    adrChild C = new ElmPemain;
    C->info = x;
    C->next = nullptr;
    return C;
}

void insertLastParent(ListParent &L, adrParent P) {
    if (L.first == nullptr) {
        L.first = P;
    } else {
        adrParent Q = L.first;
        while (Q->next != nullptr) {
            Q = Q->next;
        }
        Q->next = P;
    }
}

void insertFirstChild(adrParent P, adrChild C) {
    C->next = P->firstChild;
    P->firstChild = C;
}

adrParent findParent(ListParent L, string nama) {
    adrParent P = L.first;
    while (P != nullptr && P->info.nama != nama) {
        P = P->next;
    }
    return P;
}

adrChild findChild(adrParent P, string id) {
    adrChild C = nullptr;
    if (P != nullptr) {
        C = P->firstChild;
        while (C != nullptr && C->info.id != id) {
            C = C->next;
        }
    }
    return C;
}

adrChild findChildGlobal(ListParent L, string id, adrParent &P) {
    adrChild C = nullptr;
    P = L.first;
    while (P != nullptr && C == nullptr) {
        C = findChild(P, id);
        if (C == nullptr) {
            P = P->next;
        }
    }
    return C;
}

bool isRelated(ListParent L, string namaTim, string id) {
    return findChild(findParent(L, namaTim), id) != nullptr;
}

adrChild lepasChild(adrParent P, string id) {
    adrChild hasil = nullptr;
    adrChild prev = nullptr;
    adrChild C = P->firstChild;
    while (C != nullptr && C->info.id != id) {
        prev = C;
        C = C->next;
    }
    if (C != nullptr) {
        if (prev == nullptr) {
            P->firstChild = C->next;
        } else {
            prev->next = C->next;
        }
        C->next = nullptr;
        hasil = C;
    }
    return hasil;
}

bool hapusChild(ListParent L, string namaTim, string id) {
    bool berhasil = false;
    adrParent P = findParent(L, namaTim);
    if (P != nullptr) {
        adrChild C = lepasChild(P, id);
        if (C != nullptr) {
            delete C;
            berhasil = true;
        }
    }
    return berhasil;
}

bool hapusParent(ListParent &L, string nama) {
    adrParent prev = nullptr;
    adrParent P = L.first;
    while (P != nullptr && P->info.nama != nama) {
        prev = P;
        P = P->next;
    }
    bool berhasil = (P != nullptr);
    if (berhasil) {
        if (prev == nullptr) {
            L.first = P->next;
        } else {
            prev->next = P->next;
        }
        adrChild C = P->firstChild;
        while (C != nullptr) {
            adrChild hapus = C;
            C = C->next;
            delete hapus;
        }
        delete P;
    }
    return berhasil;
}

void tampilPemain(adrChild C) {
    cout << C->info.id << " | " << C->info.nickname << " | " << C->info.role
         << " | " << C->info.poin << " poin" << endl;
}

void tampilTim(adrParent P) {
    cout << "[" << P->info.nama << "] " << P->info.kampus << " - Pelatih: " << P->info.pelatih << endl;
    adrChild C = P->firstChild;
    if (C == nullptr) {
        cout << "    (belum ada pemain)" << endl;
    }
    while (C != nullptr) {
        cout << "    - ";
        tampilPemain(C);
        C = C->next;
    }
}

void showAllParent(ListParent L) {
    adrParent P = L.first;
    if (P == nullptr) {
        cout << "(belum ada tim)" << endl;
    }
    while (P != nullptr) {
        tampilTim(P);
        P = P->next;
    }
}

void showAllChild(ListParent L) {
    bool adaPemain = false;
    adrParent P = L.first;
    while (P != nullptr) {
        adrChild C = P->firstChild;
        while (C != nullptr) {
            tampilPemain(C);
            cout << "      -> tim " << P->info.nama << " (" << P->info.kampus << ")" << endl;
            adaPemain = true;
            C = C->next;
        }
        P = P->next;
    }
    if (!adaPemain) {
        cout << "(belum ada pemain)" << endl;
    }
}

int countParent(ListParent L) {
    int jumlah = 0;
    adrParent P = L.first;
    while (P != nullptr) {
        jumlah++;
        P = P->next;
    }
    return jumlah;
}

int countChild(adrParent P) {
    int jumlah = 0;
    if (P != nullptr) {
        adrChild C = P->firstChild;
        while (C != nullptr) {
            jumlah++;
            C = C->next;
        }
    }
    return jumlah;
}

int countParentOfChild(ListParent L, string id) {
    int jumlah = 0;
    adrParent P = L.first;
    while (P != nullptr) {
        if (findChild(P, id) != nullptr) {
            jumlah++;
        }
        P = P->next;
    }
    return jumlah;
}

int hitungTotalPoin(adrParent P) {
    int total = 0;
    if (P != nullptr) {
        adrChild C = P->firstChild;
        while (C != nullptr) {
            total += C->info.poin;
            C = C->next;
        }
    }
    return total;
}

adrParent timPoinTertinggi(ListParent L) {
    adrParent hasil = L.first;
    adrParent P = L.first;
    while (P != nullptr) {
        if (hitungTotalPoin(P) > hitungTotalPoin(hasil)) {
            hasil = P;
        }
        P = P->next;
    }
    return hasil;
}

void tampilKlasemen(ListParent L) {
    int n = countParent(L);
    if (n == 0) {
        cout << "(belum ada tim)" << endl;
    } else {
        adrParent *urut = new adrParent[n];
        adrParent P = L.first;
        for (int i = 0; i < n; i++) {
            urut[i] = P;
            P = P->next;
        }
        for (int i = 0; i < n - 1; i++) {
            for (int j = 0; j < n - 1 - i; j++) {
                if (hitungTotalPoin(urut[j]) < hitungTotalPoin(urut[j + 1])) {
                    adrParent tukar = urut[j];
                    urut[j] = urut[j + 1];
                    urut[j + 1] = tukar;
                }
            }
        }
        for (int i = 0; i < n; i++) {
            cout << (i + 1) << ". " << urut[i]->info.nama << " (" << urut[i]->info.kampus << ") | "
                 << countChild(urut[i]) << " pemain | total " << hitungTotalPoin(urut[i]) << " poin" << endl;
        }
        delete[] urut;
    }
}

adrChild pemainMVP(adrParent P) {
    adrChild mvp = nullptr;
    if (P != nullptr) {
        mvp = P->firstChild;
        adrChild C = P->firstChild;
        while (C != nullptr) {
            if (C->info.poin > mvp->info.poin) {
                mvp = C;
            }
            C = C->next;
        }
    }
    return mvp;
}

StatusTransfer pindahPemain(ListParent L, string id, string namaTujuan) {
    StatusTransfer status;
    adrParent asal;
    adrChild C = findChildGlobal(L, id, asal);
    adrParent tujuan = findParent(L, namaTujuan);
    if (C == nullptr) {
        status = TRANSFER_PEMAIN_TIDAK_ADA;
    } else if (tujuan == nullptr) {
        status = TRANSFER_TIM_TIDAK_ADA;
    } else if (asal == tujuan) {
        status = TRANSFER_TIM_SAMA;
    } else {
        insertFirstChild(tujuan, lepasChild(asal, id));
        status = TRANSFER_BERHASIL;
    }
    return status;
}

int acak(int &state, int batas) {
    state = (int)(((long long)state * 1103515245LL + 12345LL) % 2147483648LL);
    return (state / 65536) % batas;
}

void jadwalAcak(ListParent L, int seed) {
    int n = countParent(L);
    if (n < 2) {
        cout << "Minimal 2 tim untuk membuat jadwal." << endl;
    } else {
        int state = seed;
        adrParent *urut = new adrParent[n];
        adrParent P = L.first;
        for (int i = 0; i < n; i++) {
            urut[i] = P;
            P = P->next;
        }
        for (int i = n - 1; i > 0; i--) {
            int j = acak(state, i + 1);
            adrParent tukar = urut[i];
            urut[i] = urut[j];
            urut[j] = tukar;
        }
        for (int i = 0; i + 1 < n; i += 2) {
            cout << "Match " << (i / 2 + 1) << ": " << urut[i]->info.nama << " vs " << urut[i + 1]->info.nama << endl;
        }
        if (n % 2 == 1) {
            cout << urut[n - 1]->info.nama << " mendapat BYE." << endl;
        }
        delete[] urut;
    }
}
