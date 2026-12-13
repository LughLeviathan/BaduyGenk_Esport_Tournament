#include "bst.h"

void createBST(adrNode &root) {
    root = nullptr;
}

adrNode alokasiNode(InfoPeringkat x) {
    adrNode P = new NodeBST;
    P->info = x;
    P->left = nullptr;
    P->right = nullptr;
    return P;
}

int bandingkanKunci(int poinA, string idA, int poinB, string idB) {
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
                root = nullptr;
                delete hapus;
            } else if (root->left == nullptr) {
                root = root->right;
                delete hapus;
            } else if (root->right == nullptr) {
                root = root->left;
                delete hapus;
            } else {
                adrNode pengganti = minNode(root->right);
                root->info = pengganti->info;
                deleteBST(root->right, pengganti->info.poin, pengganti->info.id);
            }
        }
    }
    return berhasil;
}

void tampilNode(InfoPeringkat x) {
    cout << x.poin << " poin | " << x.id << " | " << x.nickname << endl;
}

void inOrder(adrNode root) {
    if (root != nullptr) {
        inOrder(root->left);
        tampilNode(root->info);
        inOrder(root->right);
    }
}

void preOrder(adrNode root) {
    if (root != nullptr) {
        tampilNode(root->info);
        preOrder(root->left);
        preOrder(root->right);
    }
}

void postOrder(adrNode root) {
    if (root != nullptr) {
        postOrder(root->left);
        postOrder(root->right);
        tampilNode(root->info);
    }
}

void reverseInOrder(adrNode root) {
    if (root != nullptr) {
        reverseInOrder(root->right);
        tampilNode(root->info);
        reverseInOrder(root->left);
    }
}

adrNode minNode(adrNode root) {
    adrNode P = root;
    if (P != nullptr) {
        while (P->left != nullptr) {
            P = P->left;
        }
    }
    return P;
}

adrNode maxNode(adrNode root) {
    adrNode P = root;
    if (P != nullptr) {
        while (P->right != nullptr) {
            P = P->right;
        }
    }
    return P;
}

int tinggiBST(adrNode root) {
    int tinggi = 0;
    if (root != nullptr) {
        int kiri = tinggiBST(root->left);
        int kanan = tinggiBST(root->right);
        tinggi = 1 + (kiri > kanan ? kiri : kanan);
    }
    return tinggi;
}

int jumlahNode(adrNode root) {
    int jumlah = 0;
    if (root != nullptr) {
        jumlah = 1 + jumlahNode(root->left) + jumlahNode(root->right);
    }
    return jumlah;
}

int hitungLebihBesar(adrNode root, int poin, string id) {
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
