#ifndef AKTOR_H
#define AKTOR_H

#include <iostream>
using namespace std;

/* =======================
   Struktur Data Aktor
   ======================= */

// Data aktor
struct infotypeAktor {
    string idAktor;
    string namaAktor;
    string negaraAsal;
    int tahunLahir;
};

// Pointer ke node aktor
typedef struct elmAktor *adrAktor;

// Node aktor (Double Linked List)
struct elmAktor {
    infotypeAktor info;
    adrAktor next;
    adrAktor prev;
};

// List aktor
struct ListAktor {
    adrAktor first;
    adrAktor last;
};

/* =======================
   Deklarasi Fungsi
   ======================= */

// Inisialisasi list
void createListAktor(ListAktor &LA);

// Alokasi & dealokasi
adrAktor createElmAktor(infotypeAktor x);

// Insert aktor
void insertFirstAktor(ListAktor &LA, adrAktor P);
void insertLastAktor(ListAktor &LA, adrAktor P);

// Delete aktor
void deleteFirstAktor(ListAktor &LA, adrAktor &P);
void deleteLastAktor(ListAktor &LA, adrAktor &P);
void deleteAfterAktor(ListAktor &LA, adrAktor Prec, adrAktor &P);

// Find aktor
adrAktor findAktorByID(ListAktor LA, string idAktor);
adrAktor findAktorByNama(ListAktor LA, string namaAktor);
adrAktor findAktorByNegara(ListAktor LA, string negaraAsal);
adrAktor findAktorByTahunLahir(ListAktor LA, int tahunLahir);

// Tampilkan data aktor
void showAktor(ListAktor LA);

#endif
