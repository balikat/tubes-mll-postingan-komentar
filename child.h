#ifndef CHILD_H
#define CHILD_H

#include <iostream>
#include <string>

using namespace std;

struct Komentar {
    string id;
    string username;
    string isi;
    int likes;
};

struct ElmChild {
    Komentar info;
    ElmChild *next;
};

struct ListChild {
    ElmChild *first;
};

void createListChild(ListChild &LC);
ElmChild *alokasiChild(const Komentar &x);
void printKomentar(const ElmChild *c);

ElmChild *findChild(const ListChild &LC, const string &idC);
bool insertChild(ListChild &LC, const Komentar &x);
bool removeChildNode(ListChild &LC, const string &idC);
void showAllChild(const ListChild &LC);

#endif