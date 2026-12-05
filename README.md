# Sistem Eksplorasi Tata Surya

Tugas Besar mata kuliah Struktur Data (S1 Rekayasa Perangkat Lunak, Telkom University).

Program ini menyimpan data planet beserta satelit alaminya menggunakan **Multi Linked List** dalam bahasa C++.

## Struktur Data

- **Parent (Planet)**: Singly Linked List, disimpan di `ListParent` dengan pointer `first`.
- **Child (Satelit)**: setiap elemen planet punya list satelit sendiri yang diakses lewat `firstChild`.

| Data | Atribut |
|---|---|
| Planet | `namaPlanet`, `tipePlanet`, `jarakMatahari` (juta km), `diameter` (km) |
| Satelit | `namaSatelit`, `diameter` (km), `tahunDitemukan` |

## Struktur File

| File | Isi |
|---|---|
| `TATA_SURYA.h` | Deklarasi struct, tipe data, dan prototype fungsi |
| `planet.cpp` | Fungsi-fungsi untuk list planet (parent) |
| `satelit.cpp` | Fungsi-fungsi untuk list satelit (child) |
| `main.cpp` | Program utama |
| `TUBESSTD.cbp` | File project Code::Blocks |

## Fungsi Satelit (Child)

| Fungsi | Keterangan |
|---|---|
| `createChild` | Mengalokasikan elemen satelit baru |
| `insertChild` | Menambahkan satelit di akhir list satelit milik sebuah planet |
| `findChild` | Mencari satelit berdasarkan nama pada planet tertentu |
| `deleteChild` | Melepas satelit dari list planetnya, alamatnya dikembalikan lewat parameter `C` |
| `printChild` | Menampilkan semua satelit milik sebuah planet |
| `countSatelit` | Menghitung jumlah satelit pada sebuah planet |
| `findLargestSatelit` | Mencari satelit dengan diameter terbesar di seluruh tata surya |

## Cara Menjalankan

1. Buka `TUBESSTD.cbp` di Code::Blocks.
2. Tekan **F9** (Build and Run).

## Pembagian Tugas

- **Muhamad Wifi Shobron Aryapasha**: struktur data, fungsi planet (parent), dan program utama
- **Grace Jessica**: fungsi satelit (child) dan README
