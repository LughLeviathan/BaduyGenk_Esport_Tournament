#include "mll.h"
#include "bst.h"

enum StatusTambah {
    TAMBAH_BERHASIL,
    TAMBAH_TIM_TIDAK_ADA,
    TAMBAH_ID_SUDAH_ADA
};

enum StatusPoin {
    POIN_BERHASIL,
    POIN_TIDAK_VALID,
    POIN_PEMAIN_TIDAK_ADA
};

/* ================= Input & utilitas ================= */

string bacaString(string pesan) {
    /* I.S. : sembarang
       F.S. : mengembalikan satu baris teks yang diketik pengguna */
    string masukan;
    cout << pesan;
    getline(cin, masukan);
    return masukan;
}

bool semuaAngka(string teks) {
    /* I.S. : teks terdefinisi
       F.S. : true jika teks tidak kosong, maksimal 9 karakter, dan seluruhnya digit */
    const int PANJANG_MAKSIMAL = 9;
    bool valid = !teks.empty() && (int)teks.length() <= PANJANG_MAKSIMAL;
    unsigned int i = 0;
    while (valid && i < teks.length()) {
        valid = (teks[i] >= '0' && teks[i] <= '9');
        i++;
    }
    return valid;
}

int bacaInt(string pesan) {
    /* I.S. : sembarang
       F.S. : mengembalikan bilangan bulat tak negatif; input diulang sampai valid */
    string masukan;
    bool valid = false;
    while (!valid) {
        masukan = bacaString(pesan);
        valid = semuaAngka(masukan);
        if (!valid) {
            cout << "Input harus berupa angka (maksimal 9 digit)." << endl;
        }
    }
    return stoi(masukan);
}

InfoPeringkat buatInfoPeringkat(Pemain p) {
    /* I.S. : p terdefinisi
       F.S. : mengembalikan data peringkat (poin, id, nickname) milik p */
    InfoPeringkat x;
    x.poin = p.poin;
    x.id = p.id;
    x.nickname = p.nickname;
    return x;
}

/* ================= Fungsionalitas gabungan MLL + BST ================= */

StatusTambah tambahPemain(ListParent L, adrNode &root, string namaTim, Pemain p) {
    /* I.S. : L dan root mungkin kosong
       F.S. : jika tim ada dan ID belum dipakai, pemain masuk ke MLL (insert first)
              dan ke BST sesuai poinnya; jika tidak, MLL dan BST tidak berubah */
    StatusTambah status;
    adrParent tim = findParent(L, namaTim);
    adrParent pemilikLama;
    if (tim == nullptr) {
        status = TAMBAH_TIM_TIDAK_ADA;
    } else if (findChildGlobal(L, p.id, pemilikLama) != nullptr) {
        status = TAMBAH_ID_SUDAH_ADA;
    } else {
        insertFirstChild(tim, alokasiChild(p));
        insertBST(root, buatInfoPeringkat(p));
        status = TAMBAH_BERHASIL;
    }
    return status;
}

StatusPoin tambahPoin(ListParent L, adrNode &root, string id, int tambahan) {
    /* I.S. : L dan root mungkin kosong
       F.S. : jika valid, poin pemain bertambah dan node-nya dipindah ke posisi baru di BST
              (hapus node lama, insert node baru); jika tidak, MLL dan BST tidak berubah */
    StatusPoin status;
    adrParent tim;
    adrChild pemain = findChildGlobal(L, id, tim);
    if (tambahan <= 0) {
        status = POIN_TIDAK_VALID;
    } else if (pemain == nullptr) {
        status = POIN_PEMAIN_TIDAK_ADA;
    } else {
        deleteBST(root, pemain->info.poin, pemain->info.id);
        pemain->info.poin = pemain->info.poin + tambahan;
        insertBST(root, buatInfoPeringkat(pemain->info));
        status = POIN_BERHASIL;
    }
    return status;
}

bool hapusPemain(ListParent L, adrNode &root, string namaTim, string id) {
    /* I.S. : L dan root mungkin kosong
       F.S. : jika pemain ada di tim tsb, node BST-nya dihapus lalu pemain beserta
              relasinya dihapus dari MLL (return true); jika tidak, tidak ada perubahan */
    bool berhasil = false;
    adrChild pemain = findChild(findParent(L, namaTim), id);
    if (pemain != nullptr) {
        deleteBST(root, pemain->info.poin, pemain->info.id);
        berhasil = hapusChild(L, namaTim, id);
    }
    return berhasil;
}

int diskualifikasiTim(ListParent &L, adrNode &root, string nama) {
    /* I.S. : L dan root mungkin kosong
       F.S. : jika tim ada, seluruh pemainnya dihapus dari BST lalu tim beserta pemainnya
              dihapus dari MLL; mengembalikan jumlah pemain yang ikut terhapus (-1 jika tim tidak ada) */
    int jumlah = -1;
    adrParent tim = findParent(L, nama);
    if (tim != nullptr) {
        jumlah = countChild(tim);
        adrChild C = tim->firstChild;
        while (C != nullptr) {
            deleteBST(root, C->info.poin, C->info.id);
            C = C->next;
        }
        hapusParent(L, nama);
    }
    return jumlah;
}

void tampilPapanPeringkat(ListParent L, adrNode root, int &peringkat) {
    /* I.S. : root mungkin kosong, peringkat berisi nomor peringkat berikutnya (mulai dari 1)
       F.S. : seluruh pemain tercetak dari poin tertinggi (reverse in-order) beserta timnya;
              peringkat bertambah satu untuk setiap pemain yang tercetak */
    if (root != nullptr) {
        tampilPapanPeringkat(L, root->right, peringkat);
        adrParent tim;
        findChildGlobal(L, root->info.id, tim);
        cout << peringkat << ". " << root->info.nickname << " (" << root->info.id << ") | Tim: "
             << (tim != nullptr ? tim->info.nama : "-") << " | " << root->info.poin << " poin" << endl;
        peringkat++;
        tampilPapanPeringkat(L, root->left, peringkat);
    }
}

/* ================= Data awal untuk demo ================= */

void isiTimAwal(ListParent &L, string nama, string kampus, string pelatih) {
    /* I.S. : L terdefinisi
       F.S. : tim baru masuk di akhir list L */
    Tim t;
    t.nama = nama;
    t.kampus = kampus;
    t.pelatih = pelatih;
    insertLastParent(L, alokasiParent(t));
}

void isiPemainAwal(ListParent L, adrNode &root, string namaTim, string id, string nick, string role, int poin) {
    /* I.S. : tim berkode namaTim sudah ada di L
       F.S. : pemain baru terdaftar di tim tersebut dan di BST */
    Pemain p;
    p.id = id;
    p.nickname = nick;
    p.role = role;
    p.poin = poin;
    tambahPemain(L, root, namaTim, p);
}

void isiDataAwal(ListParent &L, adrNode &root) {
    /* I.S. : L dan root kosong
       F.S. : 4 tim dan 12 pemain terisi (BST berisi 12 node) */
    isiTimAwal(L, "Phoenix", "Telkom University", "Rizky");
    isiTimAwal(L, "Falcon", "ITB", "Dimas");
    isiTimAwal(L, "Titan", "Universitas Indonesia", "Bagas");
    isiTimAwal(L, "Raptor", "UGM", "Hendra");

    isiPemainAwal(L, root, "Phoenix", "P01", "Viper", "Jungler", 120);
    isiPemainAwal(L, root, "Phoenix", "P02", "Nova", "Mid", 90);
    isiPemainAwal(L, root, "Phoenix", "P03", "Echo", "Support", 60);
    isiPemainAwal(L, root, "Falcon", "P04", "Blaze", "Carry", 140);
    isiPemainAwal(L, root, "Falcon", "P05", "Storm", "Tank", 90);
    isiPemainAwal(L, root, "Falcon", "P06", "Pixel", "Support", 70);
    isiPemainAwal(L, root, "Titan", "P07", "Ghost", "Mid", 110);
    isiPemainAwal(L, root, "Titan", "P08", "Rogue", "Jungler", 100);
    isiPemainAwal(L, root, "Titan", "P09", "Zen", "Support", 40);
    isiPemainAwal(L, root, "Raptor", "P10", "Hawk", "Carry", 95);
    isiPemainAwal(L, root, "Raptor", "P11", "Shadow", "Tank", 85);
    isiPemainAwal(L, root, "Raptor", "P12", "Lynx", "Mid", 130);
}

/* ================= Aksi menu: Tim & Pemain (MLL) ================= */

void aksiTambahTim(ListParent &L) {
    Tim t;
    t.nama = bacaString("Nama tim : ");
    if (findParent(L, t.nama) != nullptr) {
        cout << "Nama tim sudah dipakai." << endl;
    } else {
        t.kampus = bacaString("Asal kampus : ");
        t.pelatih = bacaString("Pelatih : ");
        insertLastParent(L, alokasiParent(t));
        cout << "Tim ditambahkan di urutan terakhir (insert last)." << endl;
    }
}

void aksiTambahPemain(ListParent L, adrNode &root) {
    string namaTim = bacaString("Nama tim tujuan : ");
    Pemain p;
    p.id = bacaString("ID pemain : ");
    p.nickname = bacaString("Nickname : ");
    p.role = bacaString("Role : ");
    p.poin = bacaInt("Poin awal : ");
    StatusTambah status = tambahPemain(L, root, namaTim, p);
    if (status == TAMBAH_BERHASIL) {
        cout << "Pemain ditambahkan di urutan pertama tim (insert first) dan masuk ke BST." << endl;
    } else if (status == TAMBAH_TIM_TIDAK_ADA) {
        cout << "Tim tidak ditemukan." << endl;
    } else {
        cout << "ID pemain sudah terdaftar." << endl;
    }
}

void aksiHapusTim(ListParent &L, adrNode &root) {
    int jumlah = diskualifikasiTim(L, root, bacaString("Nama tim yang dihapus : "));
    if (jumlah < 0) {
        cout << "Tim tidak ditemukan." << endl;
    } else {
        cout << "Tim dihapus beserta " << jumlah << " pemain dan node BST-nya." << endl;
    }
}

void aksiHapusPemain(ListParent L, adrNode &root) {
    string namaTim = bacaString("Nama tim : ");
    string id = bacaString("ID pemain : ");
    if (hapusPemain(L, root, namaTim, id)) {
        cout << "Pemain dihapus dari tim dan dari BST." << endl;
    } else {
        cout << "Pemain tidak ditemukan di tim tersebut." << endl;
    }
}

void aksiCariTim(ListParent L) {
    adrParent P = findParent(L, bacaString("Nama tim : "));
    if (P == nullptr) {
        cout << "Tim tidak ditemukan." << endl;
    } else {
        tampilTim(P);
    }
}

void aksiCariPemain(ListParent L) {
    adrParent tim;
    adrChild C = findChildGlobal(L, bacaString("ID pemain : "), tim);
    if (C == nullptr) {
        cout << "Pemain tidak ditemukan." << endl;
    } else {
        tampilPemain(C);
        cout << "      -> tim " << tim->info.nama << " (" << tim->info.kampus << ")" << endl;
    }
}

void aksiCekRelasi(ListParent L) {
    string namaTim = bacaString("Nama tim : ");
    string id = bacaString("ID pemain : ");
    if (isRelated(L, namaTim, id)) {
        cout << "YA, pemain " << id << " tergabung di tim " << namaTim << "." << endl;
    } else {
        cout << "TIDAK berelasi." << endl;
    }
}

void aksiJumlahPemain(ListParent L) {
    string nama = bacaString("Nama tim : ");
    adrParent P = findParent(L, nama);
    if (P == nullptr) {
        cout << "Tim tidak ditemukan." << endl;
    } else {
        cout << "Tim " << nama << " memiliki " << countChild(P) << " pemain." << endl;
    }
}

void aksiJumlahTim(ListParent L) {
    string id = bacaString("ID pemain : ");
    cout << "Pemain " << id << " tergabung di " << countParentOfChild(L, id) << " tim." << endl;
}

void menuMLL(ListParent &L, adrNode &root) {
    int pilih;
    do {
        cout << "\n--- KELOLA TIM & PEMAIN (MLL) ---" << endl;
        cout << "1. Tambah tim             7. Cek relasi tim-pemain" << endl;
        cout << "2. Tambah pemain          8. Tampil tim + pemainnya" << endl;
        cout << "3. Hapus tim              9. Tampil pemain + timnya" << endl;
        cout << "4. Hapus pemain          10. Jumlah pemain di tim" << endl;
        cout << "5. Cari tim              11. Jumlah tim dari pemain" << endl;
        cout << "6. Cari pemain            0. Kembali" << endl;
        pilih = bacaInt("Pilih : ");
        if (pilih == 1) {
            aksiTambahTim(L);
        } else if (pilih == 2) {
            aksiTambahPemain(L, root);
        } else if (pilih == 3) {
            aksiHapusTim(L, root);
        } else if (pilih == 4) {
            aksiHapusPemain(L, root);
        } else if (pilih == 5) {
            aksiCariTim(L);
        } else if (pilih == 6) {
            aksiCariPemain(L);
        } else if (pilih == 7) {
            aksiCekRelasi(L);
        } else if (pilih == 8) {
            showAllParent(L);
        } else if (pilih == 9) {
            showAllChild(L);
        } else if (pilih == 10) {
            aksiJumlahPemain(L);
        } else if (pilih == 11) {
            aksiJumlahTim(L);
        } else if (pilih != 0) {
            cout << "Pilihan tidak valid." << endl;
        }
    } while (pilih != 0);
}

/* ================= Aksi menu: Fitur turnamen ================= */

void aksiTambahPoin(ListParent L, adrNode &root) {
    string id = bacaString("ID pemain : ");
    int tambahan = bacaInt("Poin tambahan : ");
    StatusPoin status = tambahPoin(L, root, id, tambahan);
    adrParent tim;
    adrChild pemain = findChildGlobal(L, id, tim);
    if (status == POIN_BERHASIL) {
        cout << "Poin " << pemain->info.nickname << " menjadi " << pemain->info.poin
             << ". Peringkat sekarang: " << (hitungLebihBesar(root, pemain->info.poin, id) + 1) << "." << endl;
    } else if (status == POIN_TIDAK_VALID) {
        cout << "Poin tambahan harus lebih dari 0." << endl;
    } else {
        cout << "Pemain tidak ditemukan." << endl;
    }
}

void aksiPapanPeringkat(ListParent L, adrNode root) {
    int peringkat = 1;
    if (root == nullptr) {
        cout << "(belum ada pemain)" << endl;
    } else {
        tampilPapanPeringkat(L, root, peringkat);
    }
}

void aksiKlasemen(ListParent L) {
    adrParent juara = timPoinTertinggi(L);
    tampilKlasemen(L);
    if (juara != nullptr) {
        cout << "Tim dengan total poin tertinggi: " << juara->info.nama << " (" << hitungTotalPoin(juara) << " poin)" << endl;
    }
}

void aksiDiskualifikasi(ListParent &L, adrNode &root) {
    string nama = bacaString("Nama tim yang didiskualifikasi : ");
    int jumlah = diskualifikasiTim(L, root, nama);
    if (jumlah < 0) {
        cout << "Tim tidak ditemukan." << endl;
    } else {
        cout << "Tim " << nama << " didiskualifikasi. " << jumlah << " pemain dihapus dari MLL dan BST." << endl;
    }
}

void aksiJadwal(ListParent L) {
    int seed = bacaInt("Angka acak (seed) : ");
    jadwalAcak(L, seed);
}

void aksiMVP(ListParent L) {
    adrParent tim = findParent(L, bacaString("Nama tim : "));
    adrChild mvp = pemainMVP(tim);
    if (tim == nullptr) {
        cout << "Tim tidak ditemukan." << endl;
    } else if (mvp == nullptr) {
        cout << "Tim belum punya pemain." << endl;
    } else {
        cout << "MVP tim " << tim->info.nama << ": ";
        tampilPemain(mvp);
    }
}

void aksiTransfer(ListParent L) {
    string id = bacaString("ID pemain : ");
    string tujuan = bacaString("Nama tim tujuan : ");
    StatusTransfer status = pindahPemain(L, id, tujuan);
    if (status == TRANSFER_BERHASIL) {
        cout << "Pemain " << id << " berhasil ditransfer ke tim " << tujuan << "." << endl;
    } else if (status == TRANSFER_PEMAIN_TIDAK_ADA) {
        cout << "Pemain tidak ditemukan." << endl;
    } else if (status == TRANSFER_TIM_TIDAK_ADA) {
        cout << "Tim tujuan tidak ditemukan." << endl;
    } else {
        cout << "Pemain sudah berada di tim tersebut." << endl;
    }
}

void menuTurnamen(ListParent &L, adrNode &root) {
    int pilih;
    do {
        cout << "\n--- FITUR TURNAMEN ---" << endl;
        cout << "1. Tambah poin pemain (BST ikut diperbarui)" << endl;
        cout << "2. Papan peringkat pemain (reverse in-order)" << endl;
        cout << "3. Klasemen tim (total poin tertinggi)" << endl;
        cout << "4. Diskualifikasi tim beserta pemainnya" << endl;
        cout << "5. Jadwal pertandingan acak" << endl;
        cout << "6. MVP per tim" << endl;
        cout << "7. Transfer pemain ke tim lain" << endl;
        cout << "0. Kembali" << endl;
        pilih = bacaInt("Pilih : ");
        if (pilih == 1) {
            aksiTambahPoin(L, root);
        } else if (pilih == 2) {
            aksiPapanPeringkat(L, root);
        } else if (pilih == 3) {
            aksiKlasemen(L);
        } else if (pilih == 4) {
            aksiDiskualifikasi(L, root);
        } else if (pilih == 5) {
            aksiJadwal(L);
        } else if (pilih == 6) {
            aksiMVP(L);
        } else if (pilih == 7) {
            aksiTransfer(L);
        } else if (pilih != 0) {
            cout << "Pilihan tidak valid." << endl;
        }
    } while (pilih != 0);
}

/* ================= Aksi menu: Peringkat (BST) ================= */

void aksiCariPeringkat(ListParent L, adrNode root) {
    adrParent tim;
    adrChild pemain = findChildGlobal(L, bacaString("ID pemain : "), tim);
    adrNode node = nullptr;
    if (pemain != nullptr) {
        node = searchBST(root, pemain->info.poin, pemain->info.id);
    }
    if (node == nullptr) {
        cout << "Pemain tidak ditemukan di BST." << endl;
    } else {
        cout << "Ditemukan di BST: ";
        tampilNode(node->info);
        cout << "Peringkat " << (hitungLebihBesar(root, node->info.poin, node->info.id) + 1)
             << " dari " << jumlahNode(root) << " pemain." << endl;
    }
}

void aksiMinMax(adrNode root) {
    if (root == nullptr) {
        cout << "BST kosong." << endl;
    } else {
        cout << "Poin terendah : ";
        tampilNode(minNode(root)->info);
        cout << "Poin tertinggi: ";
        tampilNode(maxNode(root)->info);
    }
}

void menuBST(ListParent L, adrNode &root) {
    int pilih;
    do {
        cout << "\n--- PERINGKAT PEMAIN (BST) ---" << endl;
        cout << "1. Cari peringkat pemain   4. Traversal post-order" << endl;
        cout << "2. Traversal in-order      5. Poin terendah & tertinggi" << endl;
        cout << "3. Traversal pre-order     6. Tinggi pohon & jumlah node" << endl;
        cout << "0. Kembali" << endl;
        pilih = bacaInt("Pilih : ");
        if (pilih == 1) {
            aksiCariPeringkat(L, root);
        } else if (pilih == 2) {
            inOrder(root);
        } else if (pilih == 3) {
            preOrder(root);
        } else if (pilih == 4) {
            postOrder(root);
        } else if (pilih == 5) {
            aksiMinMax(root);
        } else if (pilih == 6) {
            cout << "Tinggi pohon: " << tinggiBST(root) << " level, jumlah node: " << jumlahNode(root) << endl;
        } else if (pilih != 0) {
            cout << "Pilihan tidak valid." << endl;
        }
    } while (pilih != 0);
}

/* ================= Program utama ================= */

int main() {
    ListParent daftarTim;
    adrNode rootPeringkat;
    int pilih;

    createListParent(daftarTim);
    createBST(rootPeringkat);
    isiDataAwal(daftarTim, rootPeringkat);

    do {
        cout << "\n===== TURNAMEN E-SPORT: TIM DAN PEMAIN =====" << endl;
        cout << "1. Kelola tim & pemain (MLL)" << endl;
        cout << "2. Fitur turnamen" << endl;
        cout << "3. Peringkat pemain (BST)" << endl;
        cout << "0. Keluar" << endl;
        pilih = bacaInt("Pilih : ");
        if (pilih == 1) {
            menuMLL(daftarTim, rootPeringkat);
        } else if (pilih == 2) {
            menuTurnamen(daftarTim, rootPeringkat);
        } else if (pilih == 3) {
            menuBST(daftarTim, rootPeringkat);
        } else if (pilih != 0) {
            cout << "Pilihan tidak valid." << endl;
        }
    } while (pilih != 0);

    cout << "Terima kasih." << endl;
    return 0;
}
