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

int ValidasiInputInt(string prompt)
{
    string input;
    while (true)
    {
        cout << prompt;
        cin >> input;

        bool valid = !input.empty();
        int mulai = 0;
        if (valid && input[0] == '-')
        {
            if (input.length() == 1)
            {
                valid = false;
            }
            mulai = 1;
        }

        for (int i = mulai; i < (int)input.length() && valid; i++)
        {
            if (input[i] < '0' || input[i] > '9')
            {
                valid = false;
            }
        }

        if (valid)
        {
            return stoi(input);
        }
        cout << "Input tidak valid. Masukkan angka bulat." << endl;
    }
}

double ValidasiInputDouble(string prompt)
{
    string input;
    while (true)
    {
        cout << prompt;
        cin >> input;

        bool valid = !input.empty();
        bool adaTitik = false;
        bool adaAngka = false;

        for (int i = 0; i < (int)input.length() && valid; i++)
        {
            if (input[i] >= '0' && input[i] <= '9')
            {
                adaAngka = true;
            }
            else if (input[i] == '.' && !adaTitik)
            {
                adaTitik = true;
            }
            else
            {
                valid = false;
            }
        }

        if (valid && adaAngka)
        {
            double nilai = stod(input);
            if (nilai > 0)
            {
                return nilai;
            }
            cout << "Nilai harus lebih dari 0." << endl;
        }
        else
        {
            cout << "Input tidak valid. Masukkan angka positif." << endl;
        }
    }
}
