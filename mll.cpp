#include "mll.h"

/* ================= Pembuatan & alokasi ================= */

void createListParent(ListParent &L) {
    /* I.S. : sembarang
       F.S. : list parent kosong (first = nullptr) */
    L.first = nullptr;
}

adrParent alokasiParent(Tim x) {
    /* I.S. : x terdefinisi
       F.S. : mengembalikan alamat elemen tim baru dengan next dan firstChild = nullptr */
    adrParent P = new ElmTim;
    P->info = x;
    P->next = nullptr;
    P->firstChild = nullptr;
    return P;
}

adrChild alokasiChild(Pemain x) {
    /* I.S. : x terdefinisi
       F.S. : mengembalikan alamat elemen pemain baru dengan next = nullptr */
    adrChild C = new ElmPemain;
    C->info = x;
    C->next = nullptr;
    return C;
}

/* ================= Insert ================= */

void insertLastParent(ListParent &L, adrParent P) {
    /* I.S. : list L mungkin kosong, P terdefinisi
       F.S. : P menjadi elemen terakhir list L */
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
    /* I.S. : P tidak nullptr, list child milik P mungkin kosong, C terdefinisi
       F.S. : C menjadi elemen pertama list child milik P (relasi P-C terbentuk) */
    C->next = P->firstChild;
    P->firstChild = C;
}

/* ================= Pencarian ================= */

adrParent findParent(ListParent L, string nama) {
    /* I.S. : list L mungkin kosong
       F.S. : mengembalikan alamat tim bernama tsb, nullptr jika tidak ada */
    adrParent P = L.first;
    while (P != nullptr && P->info.nama != nama) {
        P = P->next;
    }
    return P;
}

adrChild findChild(adrParent P, string id) {
    /* I.S. : P boleh nullptr
       F.S. : mengembalikan alamat pemain ber-ID tsb di dalam list milik P,
              nullptr jika P kosong atau ID tidak ditemukan */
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
    /* I.S. : list L mungkin kosong
       F.S. : jika ditemukan, mengembalikan alamat pemain dan P = tim pemiliknya;
              jika tidak, mengembalikan nullptr dan P = nullptr */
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
    /* I.S. : list L mungkin kosong
       F.S. : mengembalikan true jika pemain ber-ID tsb tergabung di tim bernama tsb */
    return findChild(findParent(L, namaTim), id) != nullptr;
}

/* ================= Penghapusan ================= */

adrChild lepasChild(adrParent P, string id) {
    /* I.S. : P tidak nullptr
       F.S. : pemain ber-ID tsb dilepas dari list milik P (RELASI terhapus) tanpa di-delete,
              mengembalikan alamatnya (next = nullptr); nullptr jika tidak ditemukan */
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
    /* I.S. : list L mungkin kosong
       F.S. : jika tim dan pemain ada, relasi dilepas lalu pemain di-delete (return true);
              jika tidak, list tidak berubah (return false) */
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
    /* I.S. : list L mungkin kosong
       F.S. : jika tim ditemukan, tim beserta SEMUA pemain (relasinya) di-delete
              dan list tersambung kembali (return true); jika tidak, list tidak berubah (return false) */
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

/* ================= Tampilan ================= */

void tampilPemain(adrChild C) {
    /* I.S. : C tidak nullptr
       F.S. : data satu pemain tercetak satu baris */
    cout << C->info.id << " | " << C->info.nickname << " | " << C->info.role
         << " | " << C->info.poin << " poin" << endl;
}

void tampilTim(adrParent P) {
    /* I.S. : P tidak nullptr
       F.S. : data satu tim beserta seluruh pemainnya tercetak */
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
    /* I.S. : list L mungkin kosong
       F.S. : seluruh tim beserta pemainnya tercetak */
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
    /* I.S. : list L mungkin kosong
       F.S. : seluruh pemain tercetak beserta tim tempatnya bergabung */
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

/* ================= Hitung ================= */

int countParent(ListParent L) {
    /* I.S. : list L mungkin kosong
       F.S. : mengembalikan jumlah tim */
    int jumlah = 0;
    adrParent P = L.first;
    while (P != nullptr) {
        jumlah++;
        P = P->next;
    }
    return jumlah;
}

int countChild(adrParent P) {
    /* I.S. : P boleh nullptr
       F.S. : mengembalikan jumlah pemain milik P (0 jika P nullptr) */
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
    /* I.S. : list L mungkin kosong
       F.S. : mengembalikan jumlah tim yang memiliki pemain ber-ID tsb
              (pada MLL-00 hasilnya 0 atau 1) */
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
    /* I.S. : P boleh nullptr
       F.S. : mengembalikan jumlah poin seluruh pemain milik P (0 jika P nullptr) */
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

/* ================= Fungsionalitas khusus & saran ================= */

adrParent timPoinTertinggi(ListParent L) {
    /* I.S. : list L mungkin kosong
       F.S. : mengembalikan tim dengan total poin terbesar (yang pertama bila seri),
              nullptr jika list kosong */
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
    /* I.S. : list L mungkin kosong
       F.S. : seluruh tim tercetak berurutan dari total poin tertinggi (klasemen);
              list L tidak berubah (pengurutan dilakukan pada array alamat sementara) */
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
    /* I.S. : P boleh nullptr
       F.S. : mengembalikan pemain dengan poin tertinggi di tim P (yang pertama bila seri),
              nullptr jika P kosong atau tidak punya pemain */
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
    /* I.S. : list L mungkin kosong
       F.S. : jika semua syarat terpenuhi, pemain dilepas dari tim asal lalu
              di-insert first ke tim tujuan (TRANSFER_BERHASIL);
              selain itu list tidak berubah dan status menjelaskan penyebabnya */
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
    /* I.S. : state >= 0, batas > 0
       F.S. : state diperbarui (generator kongruen linier);
              mengembalikan bilangan acak semu pada rentang 0 .. batas-1 */
    state = (int)(((long long)state * 1103515245LL + 12345LL) % 2147483648LL);
    return (state / 65536) % batas;
}

void jadwalAcak(ListParent L, int seed) {
    /* I.S. : list L mungkin kosong, seed >= 0
       F.S. : tim diacak (Fisher-Yates) lalu dipasangkan berurutan dan tercetak sebagai jadwal;
              bila jumlah tim ganjil, tim terakhir mendapat BYE; seed yang sama menghasilkan jadwal sama */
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
