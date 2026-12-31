# Sistem Eksplorasi Tata Surya

Tugas Besar Mata Kuliah Struktur Data — Kelas SE-49-01 (S1 Rekayasa Perangkat Lunak, Telkom University).

Program terminal C++ untuk mencatat dan mengelola data planet beserta satelit alaminya menggunakan struktur data **Multi Linked List (MLL)** dengan model parent–child.

## Struktur Data

- **Parent (Planet)**: Singly Linked List yang disimpan pada `ListParent` melalui pointer `first` (*insert last*).
- **Child (Satelit Alami)**: Setiap elemen planet memiliki Singly Linked List satelitnya sendiri melalui pointer `firstChild` (*insert last*).

| Data | Atribut |
|---|---|
| `Planet` | `namaPlanet`, `tipePlanet`, `jarakMatahari` (juta km), `diameter` (km) |
| `Satelit` | `namaSatelit`, `diameter` (km), `tahunDitemukan` (`<= 0` ditampilkan sebagai `zaman kuno`) |

## Struktur File

| File | Isi |
|---|---|
| `TATA_SURYA.h` | Deklarasi `struct` (`Planet`, `Satelit`, `ElmParent`, `ElmChild`, `ListParent`), `typedef`, dan prototipe seluruh fungsi |
| `planet.cpp` | Operasi list planet (parent) dan traversal gabungan: `createList`, `createParent`, `insertParent`, `findParent`, `deleteParent`, `printParent`, `printAll` |
| `satelit.cpp` | Operasi list satelit (child) dan fitur studi kasus: `createChild`, `insertChild`, `findChild`, `deleteChild`, `printChild`, `updateChild`, `tabrakanSatelit`, `countSatelit`, `findLargestSatelit` |
| `tata_surya.cpp` | Fungsi bantu, perhitungan, dealokasi, dan validasi input: `isEmptyParent`, `isEmptyChild`, `dealokasiParent`, `dealokasiChild`, `updateParent`, `nbListParent`, `totalSatelit`, `delAll`, `ValidasiInputInt`, `ValidasiInputDouble` |
| `main.cpp` | Program utama (`tampilkanMenu`, menu interaktif `0–12`, serta pengecekan duplikat nama planet dan satelit) |
| `TUBESSTD.cbp` | File project Code::Blocks |

## Daftar Menu Program

| Menu | Operasi | Keterangan |
|---|---|---|
| `1` | Tambah planet | Cek duplikat nama planet dan validasi input jarak serta diameter (`> 0`) |
| `2` | Hapus planet | Penghapusan kaskade: seluruh satelit milik planet tersebut ikut dihapus dan didealokasi |
| `3` | Cari planet | Mencari planet berdasarkan nama dan menampilkan daftar satelitnya |
| `4` | Update planet | Memperbarui data planet beserta pengecekan duplikat bila nama diubah |
| `5` | Tampilkan daftar planet | Traversal seluruh elemen parent (`printParent`) |
| `6` | Tambah satelit | Menambahkan satelit ke planet tertentu dengan cek duplikat nama satelit |
| `7` | Hapus satelit | Menghapus dan mendealokasi satu satelit dari planet induknya |
| `8` | Update satelit | Memperbarui data satelit beserta pengecekan duplikat bila nama diubah |
| `9` | Cari satelit | Menelusuri seluruh planet untuk mencari satelit berdasarkan nama |
| `10` | Simulasi tabrakan satelit | Menggabungkan dua satelit pada planet yang sama dengan diameter baru `d = ∛(dA³ + dB³)` (dibulatkan 1 desimal); satelit terbesar dipertahankan dan satelit terkecil dihapus |
| `11` | Tampilkan semua planet dan satelit | Traversal dua tingkat parent dan child (`printAll`) |
| `12` | Ringkasan data tata surya | Menampilkan jumlah planet, total satelit, dan satelit berdiameter terbesar |
| `0` | Keluar | Membebaskan seluruh memori dengan `delAll` sebelum program berakhir |

## Cara Menjalankan

### Melalui Code::Blocks
1. Buka `TUBESSTD.cbp` di Code::Blocks.
2. Tekan **F9** (*Build and Run*).

### Melalui Terminal (g++)
```bash
g++ -Wall -fexceptions main.cpp planet.cpp satelit.cpp tata_surya.cpp -o TUBESSTD
./TUBESSTD
```

> **Catatan input:** Pembacaan string menggunakan `cin >>`, sehingga nama atau tipe yang terdiri dari dua kata atau lebih ditulis menggunakan garis bawah (contoh: `Raksasa_Gas`).

## Pembagian Tugas

- **Muhamad Wifi Shobron Aryapasha (103022500040)**: Struktur data (`TATA_SURYA.h`), fungsi planet (parent), dan refaktor kode
- **Grace Jessica (103022530030)**: Fungsi satelit (child), program utama (`main.cpp`), README, dan laporan
