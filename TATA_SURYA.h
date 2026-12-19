#ifndef TATA_SURYA_H_INCLUDED
#define TATA_SURYA_H_INCLUDED

#include <iostream>
#include <string>

using namespace std;

struct Planet {
    string namaPlanet;
    string tipePlanet;
    double jarakMatahari;
    double diameter;
};

struct Satelit {
    string namaSatelit;
    double diameter;
    int tahunDitemukan;
};

typedef Planet infotypeParent;
typedef Satelit infotypeChild;

typedef struct ElmParent *adrParent;
typedef struct ElmChild *adrChild;

struct ElmChild {
    infotypeChild info;
    adrChild next;
};

struct ElmParent {
    infotypeParent info;
    adrParent next;
    adrChild firstChild;
};

struct ListParent {
    adrParent first;
};

void createList(ListParent &L);
bool isEmptyParent(ListParent L);
bool isEmptyChild(adrParent P);

adrParent createParent(infotypeParent data);
adrChild createChild(infotypeChild data);
void dealokasiParent(adrParent &P);
void dealokasiChild(adrChild &C);

void insertParent(ListParent &L, adrParent P);
void deleteParent(ListParent &L, string namaPlanet, adrParent &P);
adrParent findParent(ListParent L, string namaPlanet);
void printParent(ListParent L);
void updateParent(ListParent &L, string namaPlanet, infotypeParent dataBaru);
int nbListParent(ListParent L);

void insertChild(adrParent P, adrChild C);
void deleteChild(adrParent P, string namaSatelit, adrChild &C);
adrChild findChild(adrParent P, string namaSatelit);
void printChild(adrParent P);
void updateChild(adrParent P, string namaSatelit, infotypeChild dataBaru);
adrChild tabrakanSatelit(adrParent P, string namaA, string namaB);
int countSatelit(adrParent P);

void printAll(ListParent L);
adrChild findLargestSatelit(ListParent L);
int totalSatelit(ListParent L);
void delAll(ListParent &L);

int ValidasiInputInt(string prompt);
double ValidasiInputDouble(string prompt);

#endif
