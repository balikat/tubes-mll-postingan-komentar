#include "mll.h"

// ===== Fungsi Dasar =====
void createList(ListParent &LP, ListChild &LC, ListRelasi &LR) {
    LP.first = nullptr;
    LC.first = nullptr;
    LR.first = nullptr;
}

ElmParent *alokasiParent(const Postingan &x) {
    return new ElmParent{x, nullptr};
}

ElmChild *alokasiChild(const Komentar &x) {
    return new ElmChild{x, nullptr};
}

ElmRelasi *alokasiRelasi(ElmParent *p, ElmChild *c, const string &tanggal) {
    return new ElmRelasi{p, c, tanggal, nullptr};
}

void hapusSemua(ListParent &LP, ListChild &LC, ListRelasi &LR) {
    while (LP.first != nullptr) deleteParent(LP, LR, LP.first->info.id);
    while (LC.first != nullptr) deleteChild(LC, LR, LC.first->info.id);
}

// ===== Helper Print =====
void printPostingan(const ElmParent *p) {
    cout << "[" << p->info.id << "] " << p->info.caption
         << " (likes: " << p->info.likes << ")\n";
}

void printKomentar(const ElmChild *c) {
    cout << "[" << c->info.id << "] @" << c->info.username << ": "
         << c->info.isi << " (likes: " << c->info.likes << ")\n";
}

// ===== g, h, i. Find =====
ElmParent *findParent(const ListParent &LP, const string &idP) {
    ElmParent *p = LP.first;
    while (p != nullptr && p->info.id != idP) p = p->next;
    return p;
}

ElmChild *findChild(const ListChild &LC, const string &idC) {
    ElmChild *c = LC.first;
    while (c != nullptr && c->info.id != idC) c = c->next;
    return c;
}

ElmRelasi *findRelasi(const ListRelasi &LR, ElmParent *p, ElmChild *c) {
    ElmRelasi *r = LR.first;
    while (r != nullptr && !(r->parent == p && r->child == c)) r = r->next;
    return r;
}

// ===== a. Insert parent (insert last, ID unik) =====
bool insertParent(ListParent &LP, const Postingan &x) {
    if (findParent(LP, x.id) != nullptr) return false;
    ElmParent *baru = alokasiParent(x);
    if (LP.first == nullptr) {
        LP.first = baru;
    } else {
        ElmParent *q = LP.first;
        while (q->next != nullptr) q = q->next;
        q->next = baru;
    }
    return true;
}

// ===== b. Insert child (insert last, ID unik) =====
bool insertChild(ListChild &LC, const Komentar &x) {
    if (findChild(LC, x.id) != nullptr) return false;
    ElmChild *baru = alokasiChild(x);
    if (LC.first == nullptr) {
        LC.first = baru;
    } else {
        ElmChild *q = LC.first;
        while (q->next != nullptr) q = q->next;
        q->next = baru;
    }
    return true;
}

// ===== c. Insert relasi (tidak boleh ganda) =====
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

// ===== f. Delete relasi =====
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

// ===== d. Delete parent beserta relasinya =====
bool deleteParent(ListParent &LP, ListRelasi &LR, const string &idP) {
    ElmParent *prev = nullptr, *p = LP.first;
    while (p != nullptr && p->info.id != idP) {
        prev = p;
        p = p->next;
    }
    if (p == nullptr) return false;

    // hapus dulu semua relasi yang menunjuk p
    ElmRelasi *r = LR.first;
    while (r != nullptr) {
        ElmRelasi *lanjut = r->next;
        if (r->parent == p) deleteRelasi(LR, r->parent, r->child);
        r = lanjut;
    }

    if (prev == nullptr) LP.first = p->next;
    else prev->next = p->next;
    delete p;
    return true;
}

// ===== e. Delete child beserta relasinya =====
bool deleteChild(ListChild &LC, ListRelasi &LR, const string &idC) {
    ElmChild *prev = nullptr, *c = LC.first;
    while (c != nullptr && c->info.id != idC) {
        prev = c;
        c = c->next;
    }
    if (c == nullptr) return false;

    // hapus dulu semua relasi yang menunjuk c
    ElmRelasi *r = LR.first;
    while (r != nullptr) {
        ElmRelasi *lanjut = r->next;
        if (r->child == c) deleteRelasi(LR, r->parent, r->child);
        r = lanjut;
    }

    if (prev == nullptr) LC.first = c->next;
    else prev->next = c->next;
    delete c;
    return true;
}

// ===== j. Show semua postingan =====
void showAllParent(const ListParent &LP) {
    if (LP.first == nullptr) cout << "Belum ada postingan.\n";
    for (ElmParent *p = LP.first; p != nullptr; p = p->next) printPostingan(p);
}

// ===== k. Show semua komentar =====
void showAllChild(const ListChild &LC) {
    if (LC.first == nullptr) cout << "Belum ada komentar.\n";
    for (ElmChild *c = LC.first; c != nullptr; c = c->next) printKomentar(c);
}

// ===== l. Show komentar dari postingan tertentu =====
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

// ===== m. Show postingan dari komentar tertentu =====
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

// ===== n. Show setiap postingan beserta komentarnya =====
void showParentBesertaChild(const ListParent &LP, const ListRelasi &LR) {
    if (LP.first == nullptr) cout << "Belum ada postingan.\n";
    for (ElmParent *p = LP.first; p != nullptr; p = p->next) {
        printPostingan(p);
        showChildDariParent(LR, p);
    }
}

// ===== o. Show setiap komentar beserta postingannya =====
void showChildBesertaParent(const ListChild &LC, const ListRelasi &LR) {
    if (LC.first == nullptr) cout << "Belum ada komentar.\n";
    for (ElmChild *c = LC.first; c != nullptr; c = c->next) {
        printKomentar(c);
        showParentDariChild(LR, c);
    }
}

// ===== p, q, r, s. Count =====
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

// ===== t. Edit relasi =====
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