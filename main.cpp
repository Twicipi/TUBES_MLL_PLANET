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
    cout << "9. Cari satelit" << endl;
    cout << "10. Simulasi tabrakan satelit" << endl;
    cout << "11. Tampilkan semua planet dan satelit" << endl;
    cout << "12. Ringkasan data tata surya" << endl;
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
        pilihan = ValidasiInputInt("Pilih menu: ");

        if (pilihan == 1)
        {
            infotypeParent data;
            cout << "Nama planet: ";
            cin >> data.namaPlanet;
            if (findParent(L, data.namaPlanet) != nullptr)
            {
                cout << "Planet \"" << data.namaPlanet << "\" sudah ada." << endl;
                continue;
            }
            cout << "Tipe planet: ";
            cin >> data.tipePlanet;
            data.jarakMatahari = ValidasiInputDouble("Jarak dari Matahari (juta km): ");
            data.diameter = ValidasiInputDouble("Diameter (km): ");

            adrParent P = createParent(data);
            insertParent(L, P);
            cout << "Planet berhasil ditambahkan." << endl;
        }
        else if (pilihan == 2)
        {
            string namaPlanet;
            cout << "Nama planet yang akan dihapus: ";
            cin >> namaPlanet;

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
            cin >> namaPlanet;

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
            cin >> namaPlanet;

            if (findParent(L, namaPlanet) == nullptr)
            {
                cout << "Planet \"" << namaPlanet << "\" tidak ditemukan." << endl;
            }
            else
            {
                infotypeParent dataBaru;
                cout << "Nama planet baru: ";
                cin >> dataBaru.namaPlanet;
                if (dataBaru.namaPlanet != namaPlanet && findParent(L, dataBaru.namaPlanet) != nullptr)
                {
                    cout << "Planet \"" << dataBaru.namaPlanet << "\" sudah ada." << endl;
                    continue;
                }
                cout << "Tipe planet baru: ";
                cin >> dataBaru.tipePlanet;
                dataBaru.jarakMatahari = ValidasiInputDouble("Jarak dari Matahari baru (juta km): ");
                dataBaru.diameter = ValidasiInputDouble("Diameter baru (km): ");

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
            cin >> namaPlanet;

            adrParent P = findParent(L, namaPlanet);
            if (P == nullptr)
            {
                cout << "Planet \"" << namaPlanet << "\" tidak ditemukan." << endl;
            }
            else
            {
                infotypeChild data;
                cout << "Nama satelit: ";
                cin >> data.namaSatelit;
                if (findChild(P, data.namaSatelit) != nullptr)
                {
                    cout << "Satelit \"" << data.namaSatelit << "\" sudah ada di planet " << namaPlanet << "." << endl;
                    continue;
                }
                data.diameter = ValidasiInputDouble("Diameter (km): ");
                data.tahunDitemukan = ValidasiInputInt("Tahun ditemukan (<= 0 untuk zaman kuno): ");

                adrChild C = createChild(data);
                insertChild(P, C);
                cout << "Satelit berhasil ditambahkan." << endl;
            }
        }
        else if (pilihan == 7)
        {
            string namaPlanet, namaSatelit;
            cout << "Nama planet: ";
            cin >> namaPlanet;
            cout << "Nama satelit yang akan dihapus: ";
            cin >> namaSatelit;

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
            cin >> namaPlanet;
            cout << "Nama satelit yang akan diupdate: ";
            cin >> namaSatelit;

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
                cin >> dataBaru.namaSatelit;
                if (dataBaru.namaSatelit != namaSatelit && findChild(P, dataBaru.namaSatelit) != nullptr)
                {
                    cout << "Satelit \"" << dataBaru.namaSatelit << "\" sudah ada di planet " << namaPlanet << "." << endl;
                    continue;
                }
                dataBaru.diameter = ValidasiInputDouble("Diameter baru (km): ");
                dataBaru.tahunDitemukan = ValidasiInputInt("Tahun ditemukan baru (<= 0 untuk zaman kuno): ");

                updateChild(P, namaSatelit, dataBaru);
                cout << "Data satelit berhasil diupdate." << endl;
            }
        }
        else if (pilihan == 9)
        {
            string namaSatelit;
            cout << "Nama satelit yang dicari: ";
            cin >> namaSatelit;

            adrParent P = L.first;
            bool ditemukan = false;
            while (P != nullptr)
            {
                adrChild C = findChild(P, namaSatelit);
                if (C != nullptr)
                {
                    cout << "Satelit: " << C->info.namaSatelit
                         << " | Planet: " << P->info.namaPlanet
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
                    ditemukan = true;
                }
                P = P->next;
            }

            if (!ditemukan)
            {
                cout << "Satelit \"" << namaSatelit << "\" tidak ditemukan." << endl;
            }
        }
        else if (pilihan == 10)
        {
            string namaPlanet, namaA, namaB;
            cout << "Nama planet: ";
            cin >> namaPlanet;

            adrParent P = findParent(L, namaPlanet);
            if (P == nullptr)
            {
                cout << "Planet \"" << namaPlanet << "\" tidak ditemukan." << endl;
            }
            else
            {
                cout << "Nama satelit pertama: ";
                cin >> namaA;
                cout << "Nama satelit kedua: ";
                cin >> namaB;

                adrChild hasil = tabrakanSatelit(P, namaA, namaB);
                if (hasil != nullptr)
                {
                    cout << "Tabrakan selesai. Satelit tersisa: " << hasil->info.namaSatelit
                         << " (Diameter baru: " << hasil->info.diameter << " km)" << endl;
                }
            }
        }
        else if (pilihan == 11)
        {
            printAll(L);
        }
        else if (pilihan == 12)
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
            cout << "Pilihan tidak tersedia. Pilih menu 0 sampai 12." << endl;
        }
    }

    delAll(L);
    cout << "Program selesai." << endl;
    return 0;
}
