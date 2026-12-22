#ifndef PARENT_H
#define PARENT_H

#include <iostream>
#include <string>

using namespace std;

struct Postingan {
    string id;
    string caption;
    int likes;
};

struct ElmParent {
    Postingan info;
    ElmParent *next;
};

struct ListParent {
    ElmParent *first;
};

void createListParent(ListParent &LP);
ElmParent *alokasiParent(const Postingan &x);
void printPostingan(const ElmParent *p);

ElmParent *findParent(const ListParent &LP, const string &idP);
bool insertParent(ListParent &LP, const Postingan &x);
bool removeParentNode(ListParent &LP, const string &idP);
void showAllParent(const ListParent &LP);

#endif