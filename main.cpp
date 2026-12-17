#include "TATA_SURYA.h"

void tampilkanMenu()
{
    cout << "\n=== SISTEM EKSPLORASI TATA SURYA ===" << endl;
    cout << "1. Tambah planet" << endl;
    cout << "2. Hapus planet" << endl;
    cout << "3. Cari planet" << endl;
    cout << "4. Update planet" << endl;
    cout << "5. Tampilkan daftar planet" << endl;
    cout << "6. Tambah satelit" << endl;
    cout << "7. Hapus satelit" << endl;
    cout << "8. Update satelit" << endl;
    cout << "9. Simulasi tabrakan satelit" << endl;
    cout << "10. Tampilkan semua planet dan satelit" << endl;
    cout << "11. Ringkasan data tata surya" << endl;
    cout << "0. Keluar" << endl;
}

int main()
{
    ListParent L;
    createList(L);

    int pilihan = -1;
    while (pilihan != 0)
    {
        tampilkanMenu();
        cout << "Pilih menu: ";
        cin >> pilihan;
        cin.ignore();

        if (pilihan == 1)
        {
            infotypeParent data;
            cout << "Nama planet: ";
            getline(cin, data.namaPlanet);
            cout << "Tipe planet: ";
            getline(cin, data.tipePlanet);
            cout << "Jarak dari Matahari (juta km): ";
            cin >> data.jarakMatahari;
            cout << "Diameter (km): ";
            cin >> data.diameter;
            cin.ignore();

            adrParent P = createParent(data);
            insertParent(L, P);
            cout << "Planet berhasil ditambahkan." << endl;
        }
        else if (pilihan == 2)
        {
            string namaPlanet;
            cout << "Nama planet yang akan dihapus: ";
            getline(cin, namaPlanet);

            adrParent P = nullptr;
            deleteParent(L, namaPlanet, P);
            if (P != nullptr)
            {
                dealokasiParent(P);
                cout << "Planet berhasil dihapus." << endl;
            }
        }
        else if (pilihan == 3)
        {
            string namaPlanet;
            cout << "Nama planet yang dicari: ";
            getline(cin, namaPlanet);

            adrParent P = findParent(L, namaPlanet);
            if (P == nullptr)
            {
                cout << "Planet \"" << namaPlanet << "\" tidak ditemukan." << endl;
            }
            else
            {
                cout << "Planet: " << P->info.namaPlanet
                     << " | Tipe: " << P->info.tipePlanet
                     << " | Jarak: " << P->info.jarakMatahari << " juta km"
                     << " | Diameter: " << P->info.diameter << " km" << endl;
                printChild(P);
            }
        }
        else if (pilihan == 4)
        {
            string namaPlanet;
            cout << "Nama planet yang akan diupdate: ";
            getline(cin, namaPlanet);

            if (findParent(L, namaPlanet) == nullptr)
            {
                cout << "Planet \"" << namaPlanet << "\" tidak ditemukan." << endl;
            }
            else
            {
                infotypeParent dataBaru;
                cout << "Nama planet baru: ";
                getline(cin, dataBaru.namaPlanet);
                cout << "Tipe planet baru: ";
                getline(cin, dataBaru.tipePlanet);
                cout << "Jarak dari Matahari baru (juta km): ";
                cin >> dataBaru.jarakMatahari;
                cout << "Diameter baru (km): ";
                cin >> dataBaru.diameter;
                cin.ignore();

                updateParent(L, namaPlanet, dataBaru);
                cout << "Data planet berhasil diupdate." << endl;
            }
        }
        else if (pilihan == 5)
        {
            printParent(L);
        }
        else if (pilihan == 6)
        {
            string namaPlanet;
            cout << "Tambahkan satelit ke planet: ";
            getline(cin, namaPlanet);

            adrParent P = findParent(L, namaPlanet);
            if (P == nullptr)
            {
                cout << "Planet \"" << namaPlanet << "\" tidak ditemukan." << endl;
            }
            else
            {
                infotypeChild data;
                cout << "Nama satelit: ";
                getline(cin, data.namaSatelit);
                cout << "Diameter (km): ";
                cin >> data.diameter;
                cout << "Tahun ditemukan: ";
                cin >> data.tahunDitemukan;
                cin.ignore();

                adrChild C = createChild(data);
                insertChild(P, C);
                cout << "Satelit berhasil ditambahkan." << endl;
            }
        }
        else if (pilihan == 7)
        {
            string namaPlanet, namaSatelit;
            cout << "Nama planet: ";
            getline(cin, namaPlanet);
            cout << "Nama satelit yang akan dihapus: ";
            getline(cin, namaSatelit);

            adrParent P = findParent(L, namaPlanet);
            if (P == nullptr)
            {
                cout << "Planet \"" << namaPlanet << "\" tidak ditemukan." << endl;
            }
            else
            {
                adrChild C = nullptr;
                deleteChild(P, namaSatelit, C);
                if (C != nullptr)
                {
                    dealokasiChild(C);
                    cout << "Satelit berhasil dihapus." << endl;
                }
            }
        }
        else if (pilihan == 8)
        {
            string namaPlanet, namaSatelit;
            cout << "Nama planet: ";
            getline(cin, namaPlanet);
            cout << "Nama satelit yang akan diupdate: ";
            getline(cin, namaSatelit);

            adrParent P = findParent(L, namaPlanet);
            if (P == nullptr)
            {
                cout << "Planet \"" << namaPlanet << "\" tidak ditemukan." << endl;
            }
            else if (findChild(P, namaSatelit) == nullptr)
            {
                cout << "Satelit \"" << namaSatelit << "\" tidak ditemukan." << endl;
            }
            else
            {
                infotypeChild dataBaru;
                cout << "Nama satelit baru: ";
                getline(cin, dataBaru.namaSatelit);
                cout << "Diameter baru (km): ";
                cin >> dataBaru.diameter;
                cout << "Tahun ditemukan baru: ";
                cin >> dataBaru.tahunDitemukan;
                cin.ignore();

                updateChild(P, namaSatelit, dataBaru);
                cout << "Data satelit berhasil diupdate." << endl;
            }
        }
        else if (pilihan == 9)
        {
            string namaPlanet, namaA, namaB;
            cout << "Nama planet: ";
            getline(cin, namaPlanet);

            adrParent P = findParent(L, namaPlanet);
            if (P == nullptr)
            {
                cout << "Planet \"" << namaPlanet << "\" tidak ditemukan." << endl;
            }
            else
            {
                cout << "Nama satelit pertama: ";
                getline(cin, namaA);
                cout << "Nama satelit kedua: ";
                getline(cin, namaB);

                adrChild hasil = tabrakanSatelit(P, namaA, namaB);
                if (hasil != nullptr)
                {
                    cout << "Tabrakan selesai. Satelit tersisa: " << hasil->info.namaSatelit
                         << " (Diameter baru: " << hasil->info.diameter << " km)" << endl;
                }
            }
        }
        else if (pilihan == 10)
        {
            printAll(L);
        }
        else if (pilihan == 11)
        {
            cout << "Jumlah planet : " << nbListParent(L) << endl;
            cout << "Total satelit : " << totalSatelit(L) << endl;

            adrChild terbesar = findLargestSatelit(L);
            if (terbesar == nullptr)
            {
                cout << "Satelit terbesar: belum ada data satelit." << endl;
            }
            else
            {
                cout << "Satelit terbesar: " << terbesar->info.namaSatelit
                     << " (Diameter: " << terbesar->info.diameter << " km)" << endl;
            }
        }
        else if (pilihan != 0)
        {
            cout << "Pilihan tidak tersedia. Pilih menu 0 sampai 11." << endl;
        }
    }

    delAll(L);
    cout << "Program selesai." << endl;
    return 0;
}
