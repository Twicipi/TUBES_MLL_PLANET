#include "TATA_SURYA.h"

adrChild createChild(infotypeChild data)
{
    adrChild C = new ElmChild;
    C->info = data;
    C->next = nullptr;
    return C;
}

void insertChild(adrParent P, adrChild C)
{
    if (P == nullptr)
    {
        cout << "[Info] Planet tidak ditemukan, satelit gagal ditambahkan." << endl;
        return;
    }

    if (P->firstChild == nullptr)
    {
        P->firstChild = C;
    }
    else
    {
        adrChild Q = P->firstChild;
        while (Q->next != nullptr)
        {
            Q = Q->next;
        }
        Q->next = C;
    }
}

adrChild findChild(adrParent P, string namaSatelit)
{
    if (P == nullptr)
    {
        return nullptr;
    }

    adrChild C = P->firstChild;
    while (C != nullptr)
    {
        if (C->info.namaSatelit == namaSatelit)
        {
            return C;
        }
        C = C->next;
    }
    return nullptr;
}

void deleteChild(adrParent P, string namaSatelit, adrChild &C)
{
    C = findChild(P, namaSatelit);
    if (C == nullptr)
    {
        cout << "[Info] Satelit \"" << namaSatelit << "\" tidak ditemukan." << endl;
        return;
    }

    if (C == P->firstChild)
    {
        P->firstChild = C->next;
    }
    else
    {
        adrChild prev = P->firstChild;
        while (prev->next != C)
        {
            prev = prev->next;
        }
        prev->next = C->next;
    }
    C->next = nullptr;
}

void printChild(adrParent P)
{
    if (P == nullptr)
    {
        cout << "[Info] Planet tidak ditemukan." << endl;
        return;
    }

    if (P->firstChild == nullptr)
    {
        cout << "   Satelit: belum ada satelit yang tercatat." << endl;
        return;
    }

    adrChild C = P->firstChild;
    int no = 1;
    cout << "   Satelit (" << countSatelit(P) << "):" << endl;
    while (C != nullptr)
    {
        cout << "   " << no << ". " << C->info.namaSatelit
             << " | Diameter: " << C->info.diameter << " km"
             << " | Ditemukan: " << C->info.tahunDitemukan << endl;
        C = C->next;
        no++;
    }
}

int countSatelit(adrParent P)
{
    if (P == nullptr)
    {
        return 0;
    }

    int jumlah = 0;
    adrChild C = P->firstChild;
    while (C != nullptr)
    {
        jumlah++;
        C = C->next;
    }
    return jumlah;
}

adrChild findLargestSatelit(ListParent L)
{
    adrChild terbesar = nullptr;
    adrParent P = L.first;
    while (P != nullptr)
    {
        adrChild C = P->firstChild;
        while (C != nullptr)
        {
            if (terbesar == nullptr || C->info.diameter > terbesar->info.diameter)
            {
                terbesar = C;
            }
            C = C->next;
        }
        P = P->next;
    }
    return terbesar;
}
