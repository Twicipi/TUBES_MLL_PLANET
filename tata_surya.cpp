#include "TATA_SURYA.h"

bool isEmptyParent(ListParent L)
{
    return L.first == Nil;
}

bool isEmptyChild(adrParent P)
{
    return P == Nil || P->firstChild == Nil;
}

void dealokasiParent(adrParent &P)
{
    delete P;
    P = Nil;
}

void dealokasiChild(adrChild &C)
{
    delete C;
    C = Nil;
}

void updateParent(ListParent &L, string namaPlanet, infotypeParent dataBaru)
{
    adrParent P = findParent(L, namaPlanet);
    if (P == Nil)
    {
        cout << "[Info] Planet \"" << namaPlanet << "\" tidak ditemukan, update dibatalkan." << endl;
        return;
    }
    P->info = dataBaru;
}

int nbListParent(ListParent L)
{
    int jumlah = 0;
    adrParent P = L.first;
    while (P != Nil)
    {
        jumlah++;
        P = P->next;
    }
    return jumlah;
}

int totalSatelit(ListParent L)
{
    int jumlah = 0;
    adrParent P = L.first;
    while (P != Nil)
    {
        jumlah += countSatelit(P);
        P = P->next;
    }
    return jumlah;
}

void delAll(ListParent &L)
{
    while (!isEmptyParent(L))
    {
        adrParent P;
        deleteParent(L, L.first->info.namaPlanet, P);
        dealokasiParent(P);
    }
}
