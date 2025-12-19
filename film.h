#ifndef FILM_H
#define FILM_H

#include <string>
using namespace std;

/* =======================
   TYPE DEFINITION
   ======================= */

struct FilmInfo {
    string idFilm;
    string judulFilm;
    int tahunRilis;
};

typedef FilmInfo infotypeFILM;

/* =======================
   POINTER & NODE
   ======================= */

struct Film {
    infotypeFILM info;
    Film *next;
};

typedef Film* adrFILM;

/* =======================
   LIST
   ======================= */

struct List_FILM {
    adrFILM head;
    adrFILM tail;
};

/* =======================
   PRIMITIVE OPERATION
   ======================= */

void createList(List_FILM &L);

adrFILM alokasi(infotypeFILM dataFilm);
void dealokasi(adrFILM P);

void insertFirst(List_FILM &L, adrFILM P);

adrFILM find_Id_Film(List_FILM L, string id);
adrFILM find_Tahun_Film(List_FILM L, int tahun);
adrFILM find_Judul_Film(List_FILM L, string judul);

void deleteFirst(List_FILM &L, adrFILM &P);
void showAllFilm(List_FILM L);
void printAktor(List_FILM L);

#endif
