#include "TATA_SURYA.h"
#include <cmath>

adrChild createChild(infotypeChild data)
{
    adrChild C = new ElmChild;
    C->info = data;
    C->next = NIL;
    return C;
}

void insertChild(adrParent P, adrChild C)
{
    if (P == NIL)
    {
        cout << "Planet tidak ditemukan, satelit gagal ditambahkan." << endl;
        return;
    }

    if (isEmptyChild(P))
    {
        P->firstChild = C;
    }
    else
    {
        adrChild Q = P->firstChild;
        while (Q->next != NIL)
        {
            Q = Q->next;
        }
        Q->next = C;
    }
}

adrChild findChild(adrParent P, string namaSatelit)
{
    if (P == NIL)
    {
        return NIL;
    }

    adrChild C = P->firstChild;
    while (C != NIL && C->info.namaSatelit != namaSatelit)
    {
        C = C->next;
    }
    return C;
}

void deleteChild(adrParent P, string namaSatelit, adrChild &C)
{
    C = findChild(P, namaSatelit);
    if (C == NIL)
    {
        cout << "Satelit \"" << namaSatelit << "\" tidak ditemukan." << endl;
        return;
    }

    if (C == P->firstChild)
    {
        P->firstChild = C->next;
    }
    else
    {
        adrChild prec = P->firstChild;
        while (prec->next != C)
        {
            prec = prec->next;
        }
        prec->next = C->next;
    }
    C->next = NIL;
}

void printChild(adrParent P)
{
    if (P == NIL)
    {
        cout << "Planet tidak ditemukan." << endl;
        return;
    }

    if (isEmptyChild(P))
    {
        cout << "   Satelit: belum ada satelit." << endl;
        return;
    }

    adrChild C = P->firstChild;
    int no = 1;
    cout << "   Satelit (" << countSatelit(P) << "):" << endl;
    while (C != NIL)
    {
        cout << "   " << no << ". " << C->info.namaSatelit
             << " | Diameter: " << C->info.diameter << " km"
             << " | Ditemukan: ";
        if (C->info.tahunDitemukan > 0)
        {
            cout << C->info.tahunDitemukan << endl;
        }
        else
        {
            cout << "zaman kuno" << endl;
        }
        C = C->next;
        no++;
    }
}

void updateChild(adrParent P, string namaSatelit, infotypeChild dataBaru)
{
    adrChild C = findChild(P, namaSatelit);
    if (C == NIL)
    {
        cout << "Satelit \"" << namaSatelit << "\" tidak ditemukan." << endl;
        return;
    }
    C->info = dataBaru;
}

adrChild tabrakanSatelit(adrParent P, string namaA, string namaB)
{
    adrChild A = findChild(P, namaA);
    adrChild B = findChild(P, namaB);
    if (A == NIL || B == NIL || A == B)
    {
        cout << "Tabrakan dibatalkan, satelit tidak valid." << endl;
        return NIL;
    }

    adrChild besar = A;
    adrChild kecil = B;
    if (B->info.diameter > A->info.diameter)
    {
        besar = B;
        kecil = A;
    }

    infotypeChild dataBaru = besar->info;
    double volume = pow(besar->info.diameter, 3) + pow(kecil->info.diameter, 3);
    dataBaru.diameter = round(cbrt(volume) * 10.0) / 10.0;

    string namaBesar = besar->info.namaSatelit;
    string namaKecil = kecil->info.namaSatelit;

    updateChild(P, namaBesar, dataBaru);

    adrChild hancur = NIL;
    deleteChild(P, namaKecil, hancur);
    dealokasiChild(hancur);

    return findChild(P, namaBesar);
}

int countSatelit(adrParent P)
{
    if (P == NIL)
    {
        return 0;
    }

    int jumlah = 0;
    adrChild C = P->firstChild;
    while (C != NIL)
    {
        jumlah++;
        C = C->next;
    }
    return jumlah;
}

adrChild findLargestSatelit(ListParent L)
{
    adrChild terbesar = NIL;
    adrParent P = L.first;
    while (P != NIL)
    {
        adrChild C = P->firstChild;
        while (C != NIL)
        {
            if (terbesar == NIL || C->info.diameter > terbesar->info.diameter)
            {
                terbesar = C;
            }
            C = C->next;
        }
        P = P->next;
    }
    return terbesar;
}
