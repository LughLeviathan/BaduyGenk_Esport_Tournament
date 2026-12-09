#include "bst.h"

void createBST(adrNode &root) {
    /* I.S. : sembarang
       F.S. : tree kosong (root = nullptr) */
    root = nullptr;
}

adrNode alokasiNode(InfoPeringkat x) {
    /* I.S. : x terdefinisi
       F.S. : mengembalikan node baru berisi x dengan left = right = nullptr */
    adrNode P = new NodeBST;
    P->info = x;
    P->left = nullptr;
    P->right = nullptr;
    return P;
}

int bandingkanKunci(int poinA, string idA, int poinB, string idB) {
    /* I.S. : kedua kunci terdefinisi
       F.S. : mengembalikan -1 jika kunci A lebih kecil dari B, 1 jika lebih besar, 0 jika sama.
              Kunci dibandingkan berdasarkan poin; bila poin sama, berdasarkan ID pemain */
    int hasil;
    if (poinA < poinB) {
        hasil = -1;
    } else if (poinA > poinB) {
        hasil = 1;
    } else if (idA < idB) {
        hasil = -1;
    } else if (idA > idB) {
        hasil = 1;
    } else {
        hasil = 0;
    }
    return hasil;
}

bool insertBST(adrNode &root, InfoPeringkat x) {
    /* I.S. : tree mungkin kosong
       F.S. : x masuk ke posisi yang sesuai urutan kunci (return true);
              jika kunci sudah ada, tree tidak berubah (return false) */
    bool berhasil;
    if (root == nullptr) {
        root = alokasiNode(x);
        berhasil = true;
    } else {
        int banding = bandingkanKunci(x.poin, x.id, root->info.poin, root->info.id);
        if (banding < 0) {
            berhasil = insertBST(root->left, x);
        } else if (banding > 0) {
            berhasil = insertBST(root->right, x);
        } else {
            berhasil = false;
        }
    }
    return berhasil;
}

adrNode searchBST(adrNode root, int poin, string id) {
    /* I.S. : tree mungkin kosong
       F.S. : mengembalikan node berkunci (poin, id) tsb, nullptr jika tidak ada */
    adrNode hasil;
    if (root == nullptr) {
        hasil = nullptr;
    } else {
        int banding = bandingkanKunci(poin, id, root->info.poin, root->info.id);
        if (banding == 0) {
            hasil = root;
        } else if (banding < 0) {
            hasil = searchBST(root->left, poin, id);
        } else {
            hasil = searchBST(root->right, poin, id);
        }
    }
    return hasil;
}

bool deleteBST(adrNode &root, int poin, string id) {
    /* I.S. : tree mungkin kosong
       F.S. : node berkunci (poin, id) dihapus (return true) dengan 3 kasus:
              daun, satu anak, atau dua anak (diganti node terkecil di subtree kanan);
              jika tidak ditemukan, tree tidak berubah (return false) */
    bool berhasil;
    if (root == nullptr) {
        berhasil = false;
    } else {
        int banding = bandingkanKunci(poin, id, root->info.poin, root->info.id);
        if (banding < 0) {
            berhasil = deleteBST(root->left, poin, id);
        } else if (banding > 0) {
            berhasil = deleteBST(root->right, poin, id);
        } else {
            berhasil = true;
            adrNode hapus = root;
            if (root->left == nullptr && root->right == nullptr) {
                root = nullptr;                           // kasus 1: daun
                delete hapus;
            } else if (root->left == nullptr) {
                root = root->right;                       // kasus 2: hanya anak kanan
                delete hapus;
            } else if (root->right == nullptr) {
                root = root->left;                        // kasus 2: hanya anak kiri
                delete hapus;
            } else {
                adrNode pengganti = minNode(root->right); // kasus 3: dua anak
                root->info = pengganti->info;
                deleteBST(root->right, pengganti->info.poin, pengganti->info.id);
            }
        }
    }
    return berhasil;
}

void tampilNode(InfoPeringkat x) {
    /* I.S. : x terdefinisi
       F.S. : data satu node tercetak satu baris */
    cout << x.poin << " poin | " << x.id << " | " << x.nickname << endl;
}

void inOrder(adrNode root) {
    /* I.S. : tree mungkin kosong
       F.S. : node tercetak urut kiri - akar - kanan (poin naik) */
    if (root != nullptr) {
        inOrder(root->left);
        tampilNode(root->info);
        inOrder(root->right);
    }
}

void preOrder(adrNode root) {
    /* I.S. : tree mungkin kosong
       F.S. : node tercetak urut akar - kiri - kanan */
    if (root != nullptr) {
        tampilNode(root->info);
        preOrder(root->left);
        preOrder(root->right);
    }
}

void postOrder(adrNode root) {
    /* I.S. : tree mungkin kosong
       F.S. : node tercetak urut kiri - kanan - akar */
    if (root != nullptr) {
        postOrder(root->left);
        postOrder(root->right);
        tampilNode(root->info);
    }
}

void reverseInOrder(adrNode root) {
    /* I.S. : tree mungkin kosong
       F.S. : node tercetak urut kanan - akar - kiri (poin turun) */
    if (root != nullptr) {
        reverseInOrder(root->right);
        tampilNode(root->info);
        reverseInOrder(root->left);
    }
}

adrNode minNode(adrNode root) {
    /* I.S. : tree mungkin kosong
       F.S. : mengembalikan node berkunci terkecil (paling kiri), nullptr jika kosong */
    adrNode P = root;
    if (P != nullptr) {
        while (P->left != nullptr) {
            P = P->left;
        }
    }
    return P;
}

adrNode maxNode(adrNode root) {
    /* I.S. : tree mungkin kosong
       F.S. : mengembalikan node berkunci terbesar (paling kanan), nullptr jika kosong */
    adrNode P = root;
    if (P != nullptr) {
        while (P->right != nullptr) {
            P = P->right;
        }
    }
    return P;
}

int tinggiBST(adrNode root) {
    /* I.S. : tree mungkin kosong
       F.S. : mengembalikan jumlah level tree (tree kosong = 0, hanya akar = 1) */
    int tinggi = 0;
    if (root != nullptr) {
        int kiri = tinggiBST(root->left);
        int kanan = tinggiBST(root->right);
        tinggi = 1 + (kiri > kanan ? kiri : kanan);
    }
    return tinggi;
}

int jumlahNode(adrNode root) {
    /* I.S. : tree mungkin kosong
       F.S. : mengembalikan banyaknya node */
    int jumlah = 0;
    if (root != nullptr) {
        jumlah = 1 + jumlahNode(root->left) + jumlahNode(root->right);
    }
    return jumlah;
}

int hitungLebihBesar(adrNode root, int poin, string id) {
    /* I.S. : tree mungkin kosong
       F.S. : mengembalikan banyaknya node yang kuncinya lebih besar dari (poin, id);
              peringkat pemain = hasil + 1 */
    int jumlah = 0;
    if (root != nullptr) {
        if (bandingkanKunci(root->info.poin, root->info.id, poin, id) > 0) {
            jumlah = 1 + jumlahNode(root->right) + hitungLebihBesar(root->left, poin, id);
        } else {
            jumlah = hitungLebihBesar(root->right, poin, id);
        }
    }
    return jumlah;
}
