#include "aktor.h"

/* =======================
   Create List
   ======================= */
void createListAktor(ListAktor &LA) {
    LA.first = NULL;
    LA.last = NULL;
}

/* =======================
   Alokasi Node Aktor
   ======================= */
adrAktor createElmAktor(infotypeAktor x) {
    adrAktor P = new elmAktor;
    P->info = x;
    P->next = NULL;
    P->prev = NULL;
    return P;
}

/* =======================
   Insert Aktor
   ======================= */
void insertFirstAktor(ListAktor &LA, adrAktor P) {
    if (LA.first == NULL) {
        LA.first = P;
        LA.last = P;
    } else {
        P->next = LA.first;
        LA.first->prev = P;
        LA.first = P;
    }
}

void insertLastAktor(ListAktor &LA, adrAktor P) {
    if (LA.first == NULL) {
        LA.first = P;
        LA.last = P;
    } else {
        LA.last->next = P;
        P->prev = LA.last;
        LA.last = P;
    }
}

/* =======================
   Delete Aktor
   ======================= */
void deleteFirstAktor(ListAktor &LA, adrAktor &P) {
    if (LA.first != NULL) {
        P = LA.first;
        if (LA.first == LA.last) {
            LA.first = NULL;
            LA.last = NULL;
        } else {
            LA.first = LA.first->next;
            LA.first->prev = NULL;
            P->next = NULL;
        }
    }
}

void deleteLastAktor(ListAktor &LA, adrAktor &P) {
    if (LA.first != NULL) {
        P = LA.last;
        if (LA.first == LA.last) {
            LA.first = NULL;
            LA.last = NULL;
        } else {
            LA.last = LA.last->prev;
            LA.last->next = NULL;
            P->prev = NULL;
        }
    }
}

void deleteAfterAktor(ListAktor &LA, adrAktor Prec, adrAktor &P) {
    P = Prec->next;
    Prec->next = P->next;
    if (P->next != NULL) {
        P->next->prev = Prec;
    } else {
        LA.last = Prec;
    }
    P->next = NULL;
    P->prev = NULL;
}

/* =======================
   Find Aktor
   ======================= */
adrAktor findAktorByID(ListAktor LA, string idAktor) {
    adrAktor P = LA.first;
    while (P != NULL) {
        if (P->info.idAktor == idAktor) {
            return P;
        }
        P = P->next;
    }
    return NULL;
}

adrAktor findAktorByNama(ListAktor LA, string namaAktor) {
    adrAktor P = LA.first;
    while (P != NULL) {
        if (P->info.namaAktor == namaAktor) {
            return P;
        }
        P = P->next;
    }
    return NULL;
}

adrAktor findAktorByNegara(ListAktor LA, string negaraAsal) {
    adrAktor P = LA.first;
    while (P != NULL) {
        if (P->info.negaraAsal == negaraAsal) {
            return P;
        }
        P = P->next;
    }
    return NULL;
}

adrAktor findAktorByTahunLahir(ListAktor LA, int tahunLahir) {
    adrAktor P = LA.first;
    while (P != NULL) {
        if (P->info.tahunLahir == tahunLahir) {
            return P;
        }
        P = P->next;
    }
    return NULL;
}

/* =======================
   Show Aktor
   ======================= */
void showAktor(ListAktor LA) {
    adrAktor P = LA.first;
    while (P != NULL) {
        cout << "ID Aktor     : " << P->info.idAktor << endl;
        cout << "Nama Aktor   : " << P->info.namaAktor << endl;
        cout << "Negara Asal  : " << P->info.negaraAsal << endl;
        cout << "Tahun Lahir  : " << P->info.tahunLahir << endl;
        cout << "------------------------" << endl;
        P = P->next;
    }
}
