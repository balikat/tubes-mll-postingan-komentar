#include "child.h"

void createListChild(ListChild &LC) {
    LC.first = nullptr;
}

ElmChild *alokasiChild(const Komentar &x) {
    return new ElmChild{x, nullptr};
}

void printKomentar(const ElmChild *c) {
    cout << "[" << c->info.id << "] @" << c->info.username << ": "
         << c->info.isi << " (likes: " << c->info.likes << ")\n";
}

ElmChild *findChild(const ListChild &LC, const string &idC) {
    ElmChild *c = LC.first;
    while (c != nullptr && c->info.id != idC) c = c->next;
    return c;
}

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

bool removeChildNode(ListChild &LC, const string &idC) {
    ElmChild *prev = nullptr, *c = LC.first;
    while (c != nullptr && c->info.id != idC) {
        prev = c;
        c = c->next;
    }
    if (c == nullptr) return false;

    if (prev == nullptr) LC.first = c->next;
    else prev->next = c->next;
    delete c;
    return true;
}

void showAllChild(const ListChild &LC) {
    if (LC.first == nullptr) cout << "Belum ada komentar.\n";
    for (ElmChild *c = LC.first; c != nullptr; c = c->next) {
        printKomentar(c);
    }
}