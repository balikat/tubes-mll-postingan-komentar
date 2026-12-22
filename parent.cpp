#include "parent.h"

void createListParent(ListParent &LP) {
    LP.first = nullptr;
}

ElmParent *alokasiParent(const Postingan &x) {
    return new ElmParent{x, nullptr};
}

void printPostingan(const ElmParent *p) {
    cout << "[" << p->info.id << "] " << p->info.caption
         << " (likes: " << p->info.likes << ")\n";
}

ElmParent *findParent(const ListParent &LP, const string &idP) {
    ElmParent *p = LP.first;
    while (p != nullptr && p->info.id != idP) p = p->next;
    return p;
}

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

bool removeParentNode(ListParent &LP, const string &idP) {
    ElmParent *prev = nullptr, *p = LP.first;
    while (p != nullptr && p->info.id != idP) {
        prev = p;
        p = p->next;
    }
    if (p == nullptr) return false;

    if (prev == nullptr) LP.first = p->next;
    else prev->next = p->next;
    delete p;
    return true;
}

void showAllParent(const ListParent &LP) {
    if (LP.first == nullptr) cout << "Belum ada postingan.\n";
    for (ElmParent *p = LP.first; p != nullptr; p = p->next) {
        printPostingan(p);
    }
}