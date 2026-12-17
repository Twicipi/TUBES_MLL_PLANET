#include "TATA_SURYA.h"

bool isEmptyParent(ListParent L)
{
    return L.first == nullptr;
}

bool isEmptyChild(adrParent P)
{
    return P == nullptr || P->firstChild == nullptr;
}

void dealokasiParent(adrParent &P)
{
    delete P;
    P = nullptr;
}

void dealokasiChild(adrChild &C)
{
    delete C;
    C = nullptr;
}

void updateParent(ListParent &L, string namaPlanet, infotypeParent dataBaru)
{
    adrParent P = findParent(L, namaPlanet);
    if (P == nullptr)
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
    while (P != nullptr)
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
    while (P != nullptr)
    {
        total = total + countSatelit(P);
        P = P->next;
    }
    return total;
}

void delAll(ListParent &L)
{
    adrParent P = L.first;
    while (P != nullptr)
    {
        adrParent nextParent = P->next;
        adrChild C = P->firstChild;
        while (C != nullptr)
        {
            adrChild nextChild = C->next;
            dealokasiChild(C);
            C = nextChild;
        }
        dealokasiParent(P);
        P = nextParent;
    }
    L.first = nullptr;
}
