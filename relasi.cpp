#include "relasi.h"

void createListRelasi(ListRelasi &LR) {
    LR.first = nullptr;
}

ElmRelasi *alokasiRelasi(ElmParent *p, ElmChild *c, const string &tanggal) {
    return new ElmRelasi{p, c, tanggal, nullptr};
}

ElmRelasi *findRelasi(const ListRelasi &LR, ElmParent *p, ElmChild *c) {
    ElmRelasi *r = LR.first;
    while (r != nullptr && !(r->parent == p && r->child == c)) r = r->next;
    return r;
}

bool insertRelasi(ListRelasi &LR, ElmParent *p, ElmChild *c, const string &tanggal) {
    if (p == nullptr || c == nullptr || findRelasi(LR, p, c) != nullptr) return false;
    ElmRelasi *baru = alokasiRelasi(p, c, tanggal);
    if (LR.first == nullptr) {
        LR.first = baru;
    } else {
        ElmRelasi *q = LR.first;
        while (q->next != nullptr) q = q->next;
        q->next = baru;
    }
    return true;
}

bool deleteRelasi(ListRelasi &LR, ElmParent *p, ElmChild *c) {
    ElmRelasi *prev = nullptr, *r = LR.first;
    while (r != nullptr && !(r->parent == p && r->child == c)) {
        prev = r;
        r = r->next;
    }
    if (r == nullptr) return false;

    if (prev == nullptr) LR.first = r->next;
    else prev->next = r->next;
    delete r;
    return true;
}

bool deleteParent(ListParent &LP, ListRelasi &LR, const string &idP) {
    ElmParent *p = findParent(LP, idP);
    if (p == nullptr) return false;

    ElmRelasi *r = LR.first;
    while (r != nullptr) {
        ElmRelasi *lanjut = r->next;
        if (r->parent == p) deleteRelasi(LR, r->parent, r->child);
        r = lanjut;
    }
    return removeParentNode(LP, idP);
}

bool deleteChild(ListChild &LC, ListRelasi &LR, const string &idC) {
    ElmChild *c = findChild(LC, idC);
    if (c == nullptr) return false;

    ElmRelasi *r = LR.first;
    while (r != nullptr) {
        ElmRelasi *lanjut = r->next;
        if (r->child == c) deleteRelasi(LR, r->parent, r->child);
        r = lanjut;
    }
    return removeChildNode(LC, idC);
}

void showChildDariParent(const ListRelasi &LR, ElmParent *p) {
    bool ada = false;
    for (ElmRelasi *r = LR.first; r != nullptr; r = r->next) {
        if (r->parent == p) {
            cout << "  -> (" << r->tanggal << ") ";
            printKomentar(r->child);
            ada = true;
        }
    }
    if (!ada) cout << "  -> (tidak ada komentar)\n";
}

void showParentDariChild(const ListRelasi &LR, ElmChild *c) {
    bool ada = false;
    for (ElmRelasi *r = LR.first; r != nullptr; r = r->next) {
        if (r->child == c) {
            cout << "  -> (" << r->tanggal << ") ";
            printPostingan(r->parent);
            ada = true;
        }
    }
    if (!ada) cout << "  -> (tidak ada postingan)\n";
}

void showParentBesertaChild(const ListParent &LP, const ListRelasi &LR) {
    if (LP.first == nullptr) cout << "Belum ada postingan.\n";
    for (ElmParent *p = LP.first; p != nullptr; p = p->next) {
        printPostingan(p);
        showChildDariParent(LR, p);
    }
}

void showChildBesertaParent(const ListChild &LC, const ListRelasi &LR) {
    if (LC.first == nullptr) cout << "Belum ada komentar.\n";
    for (ElmChild *c = LC.first; c != nullptr; c = c->next) {
        printKomentar(c);
        showParentDariChild(LR, c);
    }
}

int countChildDariParent(const ListRelasi &LR, ElmParent *p) {
    int n = 0;
    for (ElmRelasi *r = LR.first; r != nullptr; r = r->next)
        if (r->parent == p) n++;
    return n;
}

int countParentDariChild(const ListRelasi &LR, ElmChild *c) {
    int n = 0;
    for (ElmRelasi *r = LR.first; r != nullptr; r = r->next)
        if (r->child == c) n++;
    return n;
}

int countChildTanpaParent(const ListChild &LC, const ListRelasi &LR) {
    int n = 0;
    for (ElmChild *c = LC.first; c != nullptr; c = c->next)
        if (countParentDariChild(LR, c) == 0) n++;
    return n;
}

int countParentTanpaChild(const ListParent &LP, const ListRelasi &LR) {
    int n = 0;
    for (ElmParent *p = LP.first; p != nullptr; p = p->next)
        if (countChildDariParent(LR, p) == 0) n++;
    return n;
}

bool gantiChild(ListRelasi &LR, ElmParent *p, ElmChild *lama, ElmChild *baru) {
    ElmRelasi *r = findRelasi(LR, p, lama);
    if (r == nullptr || baru == nullptr || findRelasi(LR, p, baru) != nullptr) return false;
    r->child = baru;
    return true;
}

bool gantiParent(ListRelasi &LR, ElmChild *c, ElmParent *lama, ElmParent *baru) {
    ElmRelasi *r = findRelasi(LR, lama, c);
    if (r == nullptr || baru == nullptr || findRelasi(LR, baru, c) != nullptr) return false;
    r->parent = baru;
    return true;
}

void hapusSemua(ListParent &LP, ListChild &LC, ListRelasi &LR) {
    while (LP.first != nullptr) deleteParent(LP, LR, LP.first->info.id);
    while (LC.first != nullptr) deleteChild(LC, LR, LC.first->info.id);
}