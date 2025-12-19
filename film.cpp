#include "film.h"
#include <iostream>
using namespace std;

/* =======================
   CREATE & MEMORY
   ======================= */

void createList(List_FILM &L) {
    L.head = NULL;
    L.tail = NULL;
}

adrFILM alokasi(infotypeFILM dataFilm) {
    adrFILM P = new Film;
    if (P != NULL) {
        P->info = dataFilm;
        P->next = NULL;
    }
    return P;
}

void dealokasi(adrFILM P) {
    delete P;
}

/* =======================
   INSERT
   ======================= */

void insertFirst(List_FILM &L, adrFILM P) {
    if (P == NULL) return;

    if (L.head == NULL) {
        L.head = P;
        L.tail = P;
    } else {
        P->next = L.head;
        L.head = P;
    }
}

/* =======================
   SEARCH
   ======================= */

adrFILM find_Id_Film(List_FILM L, string id) {
    adrFILM P = L.head;
    while (P != NULL) {
        if (P->info.idFilm == id) {
            return P;
        }
        P = P->next;
    }
    return NULL;
}

adrFILM find_Tahun_Film(List_FILM L, int tahun) {
    adrFILM P = L.head;
    while (P != NULL) {
        if (P->info.tahunRilis == tahun) {
            return P;
        }
        P = P->next;
    }
    return NULL;
}

adrFILM find_Judul_Film(List_FILM L, string judul) {
    adrFILM P = L.head;
    while (P != NULL) {
        if (P->info.judulFilm == judul) {
            return P;
        }
        P = P->next;
    }
    return NULL;
}

/* =======================
   DELETE
   ======================= */

void deleteFirst(List_FILM &L, adrFILM &P) {
    if (L.head == NULL) {
        P = NULL;
        return;
    }

    P = L.head;

    if (L.head == L.tail) {
        L.head = NULL;
        L.tail = NULL;
    } else {
        L.head = L.head->next;
    }

    P->next = NULL;
}

/* =======================
   DISPLAY
   ======================= */

void printAktor(List_FILM L) {
    adrFILM P = L.head;

    if (P == NULL) {
        cout << "Daftar film kosong." << endl;
        return;
    }

    while (P != NULL) {
        cout << "ID Film : " << P->info.idFilm << endl;
        cout << "Judul   : " << P->info.judulFilm << endl;
        cout << "Tahun   : " << P->info.tahunRilis << endl;
        cout << "------------------------" << endl;
        P = P->next;
    }
}


void showAllFilm(List_FILM L) {
    adrFILM P = L.head;

    if (P == NULL) {
        cout << "Data film kosong." << endl;
        return;
    }

    while (P != NULL) {
        cout << "ID Film : " << P->info.idFilm << endl;
        cout << "Judul   : " << P->info.judulFilm << endl;
        cout << "Tahun   : " << P->info.tahunRilis << endl;
        cout << "------------------------" << endl;
        P = P->next;
    }
}
