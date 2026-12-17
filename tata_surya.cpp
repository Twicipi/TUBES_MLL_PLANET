#include "TATA_SURYA.h"

bool isEmptyParent(ListParent L)
{
    return L.first == NIL;
}

bool isEmptyChild(adrParent P)
{
    return P == NIL || P->firstChild == NIL;
}

void dealokasiParent(adrParent &P)
{
    delete P;
    P = NIL;
}

void dealokasiChild(adrChild &C)
{
    delete C;
    C = NIL;
}

void updateParent(ListParent &L, string namaPlanet, infotypeParent dataBaru)
{
    adrParent P = findParent(L, namaPlanet);
    if (P == NIL)
    {
        cout << "Planet \"" << namaPlanet << "\" tidak ditemukan." << endl;
        return;
    }
    P->info = dataBaru;
}

int nbListParent(ListParent L)
{
    int jumlah = 0;
    adrParent P = L.first;
    while (P != NIL)
    {
        jumlah++;
        P = P->next;
    }
    return jumlah;
}

int totalSatelit(ListParent L)
{
    int total = 0;
    adrParent P = L.first;
    while (P != NIL)
    {
        total = total + countSatelit(P);
        P = P->next;
    }
    return total;
}

void delAll(ListParent &L)
{
    adrParent P = L.first;
    while (P != NIL)
    {
        adrParent nextParent = P->next;
        adrChild C = P->firstChild;
        while (C != NIL)
        {
            adrChild nextChild = C->next;
            dealokasiChild(C);
            C = nextChild;
        }
        dealokasiParent(P);
        P = nextParent;
    }
    L.first = NIL;
}
