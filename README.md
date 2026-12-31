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
| `tata_surya.cpp` | Fungsi bantu sesuai konvensi modul: `isEmptyParent`, `isEmptyChild`, `dealokasiParent`, `dealokasiChild`, `updateParent`, `nbListParent`, `totalSatelit`, `delAll` |
| `ANIMASI.h` / `animasi.cpp` | Animasi console dan jendela tampilan 3D planet beserta simulasi tabrakan satelit |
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
| `updateChild` | Mengganti data satelit berdasarkan nama pada planet tertentu |
| `tabrakanSatelit` | Menggabungkan dua satelit yang bertabrakan: satelit yang lebih besar di-update diameternya (volume digabung), satelit yang lebih kecil dihapus dari list |
| `countSatelit` | Menghitung jumlah satelit pada sebuah planet |
| `findLargestSatelit` | Mencari satelit dengan diameter terbesar di seluruh tata surya |

## Cara Menjalankan

1. Buka `TUBESSTD.cbp` di Code::Blocks.
2. Tekan **F9** (Build and Run).
3. Program berjalan otomatis di terminal dengan urutan:
   1. Animasi pembuka.
   2. Input data planet (minimal 3) lalu input satelit tiap planet (total minimal 5).
   3. Data awal ditampilkan (`printAll`) beserta animasi penelusuran struktur Multi Linked List.
   4. Pengujian operasi: search parent, print child per parent, search child, update child, delete child, dan delete parent. Setiap langkah bisa dilewati dengan mengetik `-`.
   5. Simulasi 3D (opsional, jawab `y`) lalu hasil akhir beserta statistik, kemudian semua elemen didealokasi dengan `delAll`.
4. Kontrol jendela 3D: panah kiri/kanan ganti planet, seret mouse untuk memutar, scroll untuk zoom, **T** memicu tabrakan satelit, **O** menyalakan/mematikan tabrakan otomatis, **Spasi** jeda, **R** reset kamera, **Esc** menutup jendela.

Project memakai library `gdi32` (sudah terpasang di MinGW bawaan Code::Blocks dan sudah ditambahkan di pengaturan project).

## Pembagian Tugas

- **Muhamad Wifi Shobron Aryapasha**: struktur data dan fungsi planet (parent)
- **Grace Jessica**: fungsi satelit (child), program utama, animasi & tampilan 3D, dan README
