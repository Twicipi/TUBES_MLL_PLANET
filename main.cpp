#include "TATA_SURYA.h"
#include "ANIMASI.h"
#include <cstdlib>
#include <sstream>
#include <iomanip>

string bacaTeks(string pesan)
{
    string teks;
    while (true)
    {
        cout << pesan;
        if (!getline(cin, teks))
        {
            cout << endl << "Input berakhir, program ditutup." << endl;
            exit(0);
        }
        size_t awal = teks.find_first_not_of(" \t");
        size_t akhir = teks.find_last_not_of(" \t\r");
        if (awal != string::npos)
        {
            return teks.substr(awal, akhir - awal + 1);
        }
        warna(12);
        cout << "  Input tidak boleh kosong." << endl;
        warna(7);
    }
}

double bacaDesimal(string pesan, double minimal)
{
    while (true)
    {
        string teks = bacaTeks(pesan);
        try
        {
            size_t posisi;
            double nilai = stod(teks, &posisi);
            if (posisi == teks.size() && nilai >= minimal)
            {
                return nilai;
            }
        }
        catch (...)
        {
        }
        warna(12);
        cout << "  Masukkan angka yang valid (minimal " << minimal << "). Gunakan titik untuk desimal." << endl;
        warna(7);
    }
}

int bacaBulat(string pesan, int minimal, int maksimal)
{
    while (true)
    {
        string teks = bacaTeks(pesan);
        try
        {
            size_t posisi;
            int nilai = stoi(teks, &posisi);
            if (posisi == teks.size() && nilai >= minimal && nilai <= maksimal)
            {
                return nilai;
            }
        }
        catch (...)
        {
        }
        warna(12);
        cout << "  Masukkan bilangan bulat antara " << minimal << " sampai " << maksimal << "." << endl;
        warna(7);
    }
}

void pesanBerhasil(string teks)
{
    warna(10);
    cout << "  " << teks << endl;
    warna(7);
}

void pesanGagal(string teks)
{
    warna(12);
    cout << "  " << teks << endl;
    warna(7);
}

void lanjut(string pesan = "Tekan Enter untuk lanjut...")
{
    warna(8);
    cout << endl << pesan;
    warna(7);
    string sisa;
    if (!getline(cin, sisa))
    {
        exit(0);
    }
}

string satuDesimal(double nilai)
{
    ostringstream teks;
    teks << fixed << setprecision(1) << nilai;
    return teks.str();
}

adrParent cariPlanetAtauLewati(ListParent L, string pesan)
{
    while (true)
    {
        string nama = bacaTeks(pesan);
        if (nama == "-")
        {
            return Nil;
        }
        adrParent P = findParent(L, nama);
        if (P != Nil)
        {
            return P;
        }
        pesanGagal("Planet \"" + nama + "\" tidak ditemukan. Coba lagi atau ketik - untuk lewati.");
    }
}

adrChild cariSatelitAtauLewati(adrParent P, string pesan)
{
    while (true)
    {
        string nama = bacaTeks(pesan);
        if (nama == "-")
        {
            return Nil;
        }
        adrChild C = findChild(P, nama);
        if (C != Nil)
        {
            return C;
        }
        pesanGagal("Satelit \"" + nama + "\" tidak ada di planet " + P->info.namaPlanet + ". Coba lagi atau ketik - untuk lewati.");
    }
}

void tampilkanPlanet(adrParent P)
{
    cout << "  Nama              : " << P->info.namaPlanet << endl;
    cout << "  Tipe              : " << P->info.tipePlanet << endl;
    cout << "  Jarak ke Matahari : " << P->info.jarakMatahari << " juta km" << endl;
    cout << "  Diameter          : " << P->info.diameter << " km" << endl;
    cout << "  Jumlah satelit    : " << countSatelit(P) << endl;
}

void inputPlanet(ListParent &L)
{
    judulBagian("INPUT DATA PLANET (PARENT)");
    int jumlah = bacaBulat("Jumlah planet yang akan diinput (minimal 3): ", 3, 50);
    for (int i = 1; i <= jumlah; i++)
    {
        warna(14);
        cout << endl << "Planet ke-" << i << endl;
        warna(7);
        infotypeParent data;
        data.namaPlanet = bacaTeks("  Nama planet                 : ");
        while (findParent(L, data.namaPlanet) != Nil)
        {
            pesanGagal("Planet dengan nama tersebut sudah ada.");
            data.namaPlanet = bacaTeks("  Nama planet                 : ");
        }
        data.tipePlanet = bacaTeks("  Tipe planet                 : ");
        data.jarakMatahari = bacaDesimal("  Jarak ke Matahari (juta km) : ", 0);
        data.diameter = bacaDesimal("  Diameter (km)               : ", 1);
        insertParent(L, createParent(data));
        pesanBerhasil("Planet " + data.namaPlanet + " masuk ke list planet.");
    }
}

void inputSatelitPlanet(adrParent P)
{
    int jumlah = bacaBulat("Jumlah satelit milik " + P->info.namaPlanet + ": ", 0, 30);
    for (int i = 1; i <= jumlah; i++)
    {
        warna(14);
        cout << "  Satelit ke-" << i << " milik " << P->info.namaPlanet << endl;
        warna(7);
        infotypeChild data;
        data.namaSatelit = bacaTeks("    Nama satelit                     : ");
        while (findChild(P, data.namaSatelit) != Nil)
        {
            pesanGagal("Satelit dengan nama tersebut sudah ada di planet ini.");
            data.namaSatelit = bacaTeks("    Nama satelit                     : ");
        }
        data.diameter = bacaDesimal("    Diameter (km)                    : ", 0.1);
        data.tahunDitemukan = bacaBulat("    Tahun ditemukan (0 = zaman kuno) : ", 0, 2100);
        insertChild(P, createChild(data));
        pesanBerhasil("Satelit " + data.namaSatelit + " masuk ke list satelit " + P->info.namaPlanet + ".");
    }
}

void inputSatelit(ListParent &L)
{
    judulBagian("INPUT DATA SATELIT (CHILD)");
    cout << "Masukkan satelit untuk setiap planet. Total minimal 5 satelit." << endl << endl;
    while (true)
    {
        for (adrParent P = L.first; P != Nil; P = P->next)
        {
            inputSatelitPlanet(P);
            cout << endl;
        }
        if (totalSatelit(L) >= 5)
        {
            break;
        }
        pesanGagal("Total satelit baru " + to_string(totalSatelit(L)) + ", minimal 5. Tambahkan satelit lagi.");
        cout << endl;
    }
}

void ujiCariPlanet(ListParent L)
{
    judulBagian("UJI SEARCH PARENT (findParent)");
    adrParent P = cariPlanetAtauLewati(L, "Nama planet yang dicari (ketik - untuk lewati): ");
    if (P != Nil)
    {
        pesanBerhasil("Planet ditemukan:");
        tampilkanPlanet(P);
    }
}

void ujiPrintSatelit(ListParent L)
{
    judulBagian("UJI PRINT CHILD BERDASARKAN PARENT (printChild)");
    adrParent P = cariPlanetAtauLewati(L, "Tampilkan satelit milik planet (ketik - untuk lewati): ");
    if (P != Nil)
    {
        cout << "Planet " << P->info.namaPlanet << ":" << endl;
        printChild(P);
    }
}

void ujiCariSatelit(ListParent L)
{
    judulBagian("UJI SEARCH CHILD (findChild)");
    adrParent P = cariPlanetAtauLewati(L, "Nama planet induk (ketik - untuk lewati): ");
    if (P == Nil)
    {
        return;
    }
    if (isEmptyChild(P))
    {
        pesanGagal("Planet " + P->info.namaPlanet + " belum memiliki satelit.");
        return;
    }
    adrChild C = cariSatelitAtauLewati(P, "Nama satelit yang dicari (ketik - untuk lewati): ");
    if (C != Nil)
    {
        pesanBerhasil("Satelit ditemukan:");
        cout << "  Nama            : " << C->info.namaSatelit << endl;
        cout << "  Planet induk    : " << P->info.namaPlanet << endl;
        cout << "  Diameter        : " << C->info.diameter << " km" << endl;
        cout << "  Tahun ditemukan : ";
        if (C->info.tahunDitemukan > 0)
        {
            cout << C->info.tahunDitemukan << endl;
        }
        else
        {
            cout << "zaman kuno" << endl;
        }
    }
}

void ujiUpdateSatelit(ListParent &L)
{
    judulBagian("UJI UPDATE CHILD (updateChild)");
    adrParent P = cariPlanetAtauLewati(L, "Nama planet induk (ketik - untuk lewati): ");
    if (P == Nil)
    {
        return;
    }
    if (isEmptyChild(P))
    {
        pesanGagal("Planet " + P->info.namaPlanet + " belum memiliki satelit.");
        return;
    }
    printChild(P);
    adrChild C = cariSatelitAtauLewati(P, "Nama satelit yang di-update (ketik - untuk lewati): ");
    if (C == Nil)
    {
        return;
    }
    string namaLama = C->info.namaSatelit;
    infotypeChild dataBaru;
    dataBaru.namaSatelit = bacaTeks("  Nama baru                        : ");
    while (dataBaru.namaSatelit != namaLama && findChild(P, dataBaru.namaSatelit) != Nil)
    {
        pesanGagal("Nama tersebut sudah dipakai satelit lain.");
        dataBaru.namaSatelit = bacaTeks("  Nama baru                        : ");
    }
    dataBaru.diameter = bacaDesimal("  Diameter baru (km)               : ", 0.1);
    dataBaru.tahunDitemukan = bacaBulat("  Tahun ditemukan (0 = zaman kuno) : ", 0, 2100);
    updateChild(P, namaLama, dataBaru);
    pesanBerhasil("Data satelit berhasil di-update.");
    printChild(P);
}

void ujiHapusSatelit(ListParent &L)
{
    judulBagian("UJI DELETE CHILD (deleteChild)");
    adrParent P = cariPlanetAtauLewati(L, "Hapus satelit dari planet (ketik - untuk lewati): ");
    if (P == Nil)
    {
        return;
    }
    if (isEmptyChild(P))
    {
        pesanGagal("Planet " + P->info.namaPlanet + " belum memiliki satelit.");
        return;
    }
    printChild(P);
    adrChild C = cariSatelitAtauLewati(P, "Nama satelit yang dihapus (ketik - untuk lewati): ");
    if (C == Nil)
    {
        return;
    }
    string nama = C->info.namaSatelit;
    deleteChild(P, nama, C);
    dealokasiChild(C);
    pesanBerhasil("Satelit " + nama + " dihapus dari planet " + P->info.namaPlanet + ".");
    printChild(P);
}

void ujiHapusPlanet(ListParent &L)
{
    judulBagian("UJI DELETE PARENT (deleteParent)");
    adrParent P = cariPlanetAtauLewati(L, "Nama planet yang dihapus (ketik - untuk lewati): ");
    if (P == Nil)
    {
        return;
    }
    string nama = P->info.namaPlanet;
    int jumlahSatelit = countSatelit(P);
    deleteParent(L, nama, P);
    dealokasiParent(P);
    pesanBerhasil("Planet " + nama + " beserta " + to_string(jumlahSatelit) + " satelitnya dihapus.");
    printParent(L);
}

void tampilkanStatistik(ListParent L)
{
    cout << "  Jumlah planet  : " << nbListParent(L) << endl;
    cout << "  Jumlah satelit : " << totalSatelit(L) << endl;
    adrChild terbesar = findLargestSatelit(L);
    if (terbesar != Nil)
    {
        warna(14);
        cout << "  Satelit terbesar: " << terbesar->info.namaSatelit
             << " (" << satuDesimal(terbesar->info.diameter) << " km)" << endl;
        warna(7);
    }
}

int main()
{
    ListParent L;
    createList(L);

    animasiPembuka();

    inputPlanet(L);
    inputSatelit(L);

    judulBagian("DATA AWAL TATA SURYA (printAll)");
    animasiMemuat("Menyusun data");
    printAll(L);
    tampilkanStatistik(L);
    lanjut();

    judulBagian("ANIMASI STRUKTUR MULTI LINKED LIST");
    cout << "Pointer P menelusuri list planet (sorot kuning)," << endl;
    cout << "lalu pointer C menelusuri list satelit milik P (sorot biru)." << endl << endl;
    animasiStruktur(L);
    lanjut();

    ujiCariPlanet(L);
    ujiPrintSatelit(L);
    ujiCariSatelit(L);
    ujiUpdateSatelit(L);
    ujiHapusSatelit(L);
    ujiHapusPlanet(L);
    lanjut();

    judulBagian("SIMULASI 3D & TABRAKAN SATELIT");
    if (isEmptyParent(L))
    {
        pesanGagal("Semua planet sudah dihapus, simulasi 3D dilewati.");
    }
    else
    {
        cout << "Jendela 3D menampilkan bentuk setiap planet beserta orbit satelitnya." << endl;
        cout << "Jika dua satelit bertabrakan, satelit yang lebih besar di-update" << endl;
        cout << "(diameternya bertambah) dan satelit yang lebih kecil dihapus dari list." << endl << endl;
        cout << "Kontrol: panah kiri/kanan ganti planet, seret mouse untuk memutar, scroll untuk zoom," << endl;
        cout << "T memicu tabrakan, O auto tabrakan, Spasi jeda, Esc menutup jendela." << endl;
        string jawab = bacaTeks("Buka jendela 3D? (y/n): ");
        if (jawab == "y" || jawab == "Y")
        {
            animasiMemuat("Membuka jendela 3D ");
            tampilkan3D(L);
        }
    }

    judulBagian("HASIL AKHIR");
    animasiMemuat("Menyusun hasil akhir");
    printAll(L);
    tampilkanStatistik(L);
    cout << endl;
    animasiStruktur(L);

    delAll(L);
    cout << endl;
    pesanBerhasil("Seluruh elemen planet dan satelit sudah didealokasi (delAll).");
    warna(11);
    ketik("Terima kasih telah menjelajahi tata surya!", 15);
    warna(7);
    lanjut("Tekan Enter untuk keluar...");
    return 0;
}
