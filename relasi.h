#ifndef RELASI_H
#define RELASI_H

#include "parent.h"
#include "child.h"

struct ElmRelasi {
    ElmParent *parent;
    ElmChild *child;
    string tanggal;
    ElmRelasi *next;
};

struct ListRelasi {
    ElmRelasi *first;
};

void createListRelasi(ListRelasi &LR);
ElmRelasi *alokasiRelasi(ElmParent *p, ElmChild *c, const string &tanggal);

ElmRelasi *findRelasi(const ListRelasi &LR, ElmParent *p, ElmChild *c);
bool insertRelasi(ListRelasi &LR, ElmParent *p, ElmChild *c, const string &tanggal);
bool deleteRelasi(ListRelasi &LR, ElmParent *p, ElmChild *c);

// Delete parent/child beserta seluruh relasinya
bool deleteParent(ListParent &LP, ListRelasi &LR, const string &idP);
bool deleteChild(ListChild &LC, ListRelasi &LR, const string &idC);

// Show relasi
void showChildDariParent(const ListRelasi &LR, ElmParent *p);
void showParentDariChild(const ListRelasi &LR, ElmChild *c);
void showParentBesertaChild(const ListParent &LP, const ListRelasi &LR);
void showChildBesertaParent(const ListChild &LC, const ListRelasi &LR);

// Count
int countChildDariParent(const ListRelasi &LR, ElmParent *p);
int countParentDariChild(const ListRelasi &LR, ElmChild *c);
int countChildTanpaParent(const ListChild &LC, const ListRelasi &LR);
int countParentTanpaChild(const ListParent &LP, const ListRelasi &LR);

// Edit relasi
bool gantiChild(ListRelasi &LR, ElmParent *p, ElmChild *lama, ElmChild *baru);
bool gantiParent(ListRelasi &LR, ElmChild *c, ElmParent *lama, ElmParent *baru);

// Bersihkan semua memori
void hapusSemua(ListParent &LP, ListChild &LC, ListRelasi &LR);

#endif