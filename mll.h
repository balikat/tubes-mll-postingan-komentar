#ifndef MLL_H
#define MLL_H

#include <iostream>
#include <string>

using namespace std;

// ===== Struktur Data =====
struct Postingan {
    string id;
    string caption;
    int likes;
};

struct Komentar {
    string id;
    string username;
    string isi;
    int likes;
};

struct ElmParent {
    Postingan info;
    ElmParent *next;
};

struct ElmChild {
    Komentar info;
    ElmChild *next;
};

struct ElmRelasi {
    ElmParent *parent;
    ElmChild *child;
    string tanggal;
    ElmRelasi *next;
};

struct ListParent { ElmParent *first; };
struct ListChild  { ElmChild *first; };
struct ListRelasi { ElmRelasi *first; };

// ===== Fungsi Dasar =====
void createList(ListParent &LP, ListChild &LC, ListRelasi &LR);
ElmParent *alokasiParent(const Postingan &x);
ElmChild *alokasiChild(const Komentar &x);
ElmRelasi *alokasiRelasi(ElmParent *p, ElmChild *c, const string &tanggal);
void hapusSemua(ListParent &LP, ListChild &LC, ListRelasi &LR);

// ===== Helper Print =====
void printPostingan(const ElmParent *p);
void printKomentar(const ElmChild *c);

// ===== a, b, c. Insert =====
bool insertParent(ListParent &LP, const Postingan &x);
bool insertChild(ListChild &LC, const Komentar &x);
bool insertRelasi(ListRelasi &LR, ElmParent *p, ElmChild *c, const string &tanggal);

// ===== d, e, f. Delete =====
bool deleteParent(ListParent &LP, ListRelasi &LR, const string &idP);
bool deleteChild(ListChild &LC, ListRelasi &LR, const string &idC);
bool deleteRelasi(ListRelasi &LR, ElmParent *p, ElmChild *c);

// ===== g, h, i. Find =====
ElmParent *findParent(const ListParent &LP, const string &idP);
ElmChild *findChild(const ListChild &LC, const string &idC);
ElmRelasi *findRelasi(const ListRelasi &LR, ElmParent *p, ElmChild *c);

// ===== j, k, l, m, n, o. Show =====
void showAllParent(const ListParent &LP);
void showAllChild(const ListChild &LC);
void showChildDariParent(const ListRelasi &LR, ElmParent *p);
void showParentDariChild(const ListRelasi &LR, ElmChild *c);
void showParentBesertaChild(const ListParent &LP, const ListRelasi &LR);
void showChildBesertaParent(const ListChild &LC, const ListRelasi &LR);

// ===== p, q, r, s. Count =====
int countChildDariParent(const ListRelasi &LR, ElmParent *p);
int countParentDariChild(const ListRelasi &LR, ElmChild *c);
int countChildTanpaParent(const ListChild &LC, const ListRelasi &LR);
int countParentTanpaChild(const ListParent &LP, const ListRelasi &LR);

// ===== t. Edit Relasi =====
bool gantiChild(ListRelasi &LR, ElmParent *p, ElmChild *lama, ElmChild *baru);
bool gantiParent(ListRelasi &LR, ElmChild *c, ElmParent *lama, ElmParent *baru);

#endif