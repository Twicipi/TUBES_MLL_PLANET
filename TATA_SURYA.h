/* file : TATA_SURYA.h */
/* ADT Multi Linked List Sistem Eksplorasi Tata Surya */
/* list induk (parent) : list planet, singly linked list */
/* list anak (child)   : list satelit milik setiap planet, singly linked list */

#ifndef TATA_SURYA_H_INCLUDED
#define TATA_SURYA_H_INCLUDED
#include <iostream>
#include <string>
#define Nil NULL

using namespace std;

struct Planet {
    string namaPlanet;
    string tipePlanet;
    double jarakMatahari;
    double diameter;
};

struct Satelit {
    string namaSatelit;
    double diameter;
    int tahunDitemukan;
};

typedef Planet infotypeParent;
typedef Satelit infotypeChild;

typedef struct ElmParent *adrParent;
typedef struct ElmChild *adrChild;

/* list kosong jika L.first = Nil
   setiap elemen dengan address P dapat diacu P->info, P->next, dan P->firstChild
   elemen terakhir list jika P->next = Nil */

struct ElmChild {
/* elemen anak: menyimpan data satelit dan pointer ke satelit berikutnya */
    infotypeChild info;
    adrChild next;
};

struct ElmParent {
/* elemen induk: menyimpan data planet, pointer ke planet berikutnya,
   dan pointer ke satelit pertama milik planet tersebut */
    infotypeParent info;
    adrParent next;
    adrChild firstChild;
};

struct ListParent {
/* list induk itu sendiri */
    adrParent first;
};

/********* pembuatan list dan pengecekan list kosong *********/
void createList(ListParent &L);
/* I.S. sembarang
   F.S. terbentuk list planet kosong, L.first = Nil */
bool isEmptyParent(ListParent L);
/* mengembalikan true jika list planet kosong */
bool isEmptyChild(adrParent P);
/* mengembalikan true jika planet P belum memiliki satelit */

/********* manajemen memori *********/
adrParent createParent(infotypeParent data);
/* mengirimkan address elemen planet baru berisi data,
   next dan firstChild bernilai Nil */
adrChild createChild(infotypeChild data);
/* mengirimkan address elemen satelit baru berisi data, next bernilai Nil */
void dealokasiParent(adrParent &P);
/* I.S. P terdefinisi
   F.S. memori P dikembalikan ke sistem, P = Nil */
void dealokasiChild(adrChild &C);
/* I.S. C terdefinisi
   F.S. memori C dikembalikan ke sistem, C = Nil */

/********* operasi list planet (parent) *********/
void insertParent(ListParent &L, adrParent P);
/* I.S. sembarang, P sudah dialokasikan
   F.S. P menjadi elemen terakhir list planet (insert last) */
void deleteParent(ListParent &L, string namaPlanet, adrParent &P);
/* I.S. sembarang
   F.S. jika planet dengan nama namaPlanet ada, planet dilepas dari list
        beserta seluruh satelitnya dihapus, address planet dikirim lewat P;
        jika tidak ada, P = Nil */
adrParent findParent(ListParent L, string namaPlanet);
/* mengirimkan address planet dengan nama namaPlanet, Nil jika tidak ada */
void printParent(ListParent L);
/* I.S. list mungkin kosong
   F.S. menampilkan data seluruh planet */
void updateParent(ListParent &L, string namaPlanet, infotypeParent dataBaru);
/* I.S. sembarang
   F.S. jika planet ditemukan, info planet diganti dataBaru (satelit tetap) */
int nbListParent(ListParent L);
/* mengirimkan jumlah planet pada list */

/********* operasi list satelit (child) *********/
void insertChild(adrParent P, adrChild C);
/* I.S. P planet tujuan, C sudah dialokasikan
   F.S. C menjadi satelit terakhir milik planet P (insert last anak) */
void deleteChild(adrParent P, string namaSatelit, adrChild &C);
/* I.S. sembarang
   F.S. jika satelit ditemukan pada planet P, satelit dilepas dari list
        dan address-nya dikirim lewat C; jika tidak ada, C = Nil */
adrChild findChild(adrParent P, string namaSatelit);
/* mengirimkan address satelit dengan nama namaSatelit milik planet P,
   Nil jika tidak ada */
void printChild(adrParent P);
/* I.S. P mungkin Nil atau belum memiliki satelit
   F.S. menampilkan seluruh satelit milik planet P */
void updateChild(adrParent P, string namaSatelit, infotypeChild dataBaru);
/* I.S. sembarang
   F.S. jika satelit ditemukan, info satelit diganti dataBaru */
adrChild tabrakanSatelit(adrParent P, string namaA, string namaB);
/* I.S. A dan B satelit berbeda milik planet P
   F.S. satelit yang lebih besar di-update diameternya (volume digabung),
        satelit yang lebih kecil dihapus dan didealokasi;
        mengirimkan address satelit yang tersisa, Nil jika gagal */
int countSatelit(adrParent P);
/* mengirimkan jumlah satelit milik planet P */

/********* proses terhadap seluruh list *********/
void printAll(ListParent L);
/* I.S. list mungkin kosong
   F.S. menampilkan seluruh planet beserta satelitnya */
adrChild findLargestSatelit(ListParent L);
/* mengirimkan address satelit dengan diameter terbesar, Nil jika tidak ada */
int totalSatelit(ListParent L);
/* mengirimkan jumlah seluruh satelit pada semua planet */
void delAll(ListParent &L);
/* I.S. sembarang
   F.S. seluruh planet dan satelit dihapus dan didealokasi, list kosong */

#endif // TATA_SURYA_H_INCLUDED
