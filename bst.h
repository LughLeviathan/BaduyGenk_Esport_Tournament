#ifndef BST_H_INCLUDED
#define BST_H_INCLUDED

#include <iostream>
#include <string>
using namespace std;

/* ===== BST: Peringkat pemain, key = poin (seri diurutkan berdasarkan ID pemain) ===== */

struct InfoPeringkat {
    int poin;
    string id;
    string nickname;
};

typedef struct NodeBST *adrNode;

struct NodeBST {
    InfoPeringkat info;
    adrNode left;
    adrNode right;
};

void createBST(adrNode &root);
adrNode alokasiNode(InfoPeringkat x);
int bandingkanKunci(int poinA, string idA, int poinB, string idB);

bool insertBST(adrNode &root, InfoPeringkat x);
adrNode searchBST(adrNode root, int poin, string id);
bool deleteBST(adrNode &root, int poin, string id);

void tampilNode(InfoPeringkat x);
void inOrder(adrNode root);
void preOrder(adrNode root);
void postOrder(adrNode root);
void reverseInOrder(adrNode root);

adrNode minNode(adrNode root);
adrNode maxNode(adrNode root);
int tinggiBST(adrNode root);
int jumlahNode(adrNode root);
int hitungLebihBesar(adrNode root, int poin, string id);

#endif // BST_H_INCLUDED
