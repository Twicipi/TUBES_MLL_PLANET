#include "TATA_SURYA.h"

void createList(ListParent &L)
{
    L.first = nullptr;
}

adrParent createParent(infotypeParent data)
{
    adrParent P = new ElmParent;
    P->info = data;
    P->next = nullptr;
    P->firstChild = nullptr;
    return P;
}

void insertParent(ListParent &L, adrParent P)
{
    if (isEmptyParent(L))
    {
        L.first = P;
    }
    else
    {
        adrParent Q = L.first;
        while (Q->next != nullptr)
        {
            Q = Q->next;
        }
        Q->next = P;
    }
}

adrParent findParent(ListParent L, string namaPlanet)
{
    adrParent P = L.first;
    while (P != nullptr && P->info.namaPlanet != namaPlanet)
    {
        P = P->next;
    }
    return P;
}

void deleteParent(ListParent &L, string namaPlanet, adrParent &P)
{
    P = findParent(L, namaPlanet);
    if (P == nullptr)
    {
        cout << "Planet \"" << namaPlanet << "\" tidak ditemukan." << endl;
        return;
    }

    // Kosongkan dulu list satelit milik planet sebelum planet dilepas.
    adrChild C = P->firstChild;
    while (C != nullptr)
    {
        adrChild hapus = C;
        C = C->next;
        dealokasiChild(hapus);
    }
    P->firstChild = nullptr;

    if (P == L.first)
    {
        L.first = P->next;
    }
    else
    {
        adrParent prec = L.first;
        while (prec->next != P)
        {
            prec = prec->next;
        }
        prec->next = P->next;
    }
    P->next = nullptr;
}

void printParent(ListParent L)
{
    if (isEmptyParent(L))
    {
        cout << "Daftar planet masih kosong." << endl;
        return;
    }

    adrParent P = L.first;
    int no = 1;
    cout << "=== DAFTAR PLANET TATA SURYA ===" << endl;
    while (P != nullptr)
    {
        cout << no << ". " << P->info.namaPlanet
             << " | Tipe: " << P->info.tipePlanet
             << " | Jarak: " << P->info.jarakMatahari << " juta km"
             << " | Diameter: " << P->info.diameter << " km" << endl;
        P = P->next;
        no++;
    }
}

void printAll(ListParent L)
{
    if (isEmptyParent(L))
    {
        cout << "Data tata surya masih kosong." << endl;
        return;
    }

    adrParent P = L.first;
    int no = 1;
    cout << "=== DATA TATA SURYA & SATELIT ===" << endl;
    while (P != nullptr)
    {
        cout << no << ". Planet: " << P->info.namaPlanet
             << " (" << P->info.tipePlanet << ")" << endl;
        cout << "   Jarak Matahari: " << P->info.jarakMatahari << " juta km"
             << " | Diameter: " << P->info.diameter << " km" << endl;
        printChild(P);
        cout << "------------------------------------------" << endl;
        P = P->next;
        no++;
    }
}
