#ifndef RELASI_H
#define RELASI_H

#include "aktor.h"
#include "film.h"
#include <iostream>
#include <string>
using namespace std;

typedef struct Relasi *adrRL;

struct Relasi{
    adrRL next;
    adrAktor aktor;
    adrFILM film;
};

struct List_Relasi{
    adrRL head;
    adrRL tail;
};

void createList(List_Relasi &L);
adrRL alokasi(adrAktor aktor, adrFILM film);
void dealokasi(adrRL P);
void inserFirstRelasi(List_Relasi &L, adrRL P);
void insertLastRelasi(List_Relasi &L, adrRL P);
void deleteFirstRelasi(List_Relasi &L);
void deleteLastRelasi(List_Relasi &L);
void deleteAfterRelasi(List_Relasi &L, adrRL Target);
adrRL Find_Relasi_Aktor_by_Nama(List_Relasi L, string namaAktor);
adrRL Find_Relasi_Film_by_Judul(List_Relasi L, string Judul);
bool Hubungan_Aktor_Film(List_Relasi L, adrAktor aktor, adrFILM Film );
void Show_Film_Dari_Aktor_tertentu(List_Relasi L, adrAktor aktor);
void Show_Aktor_Dari_Film_tertentu(List_Relasi L, adrFILM film);
void Show_setiap_data_aktor_beserta_data_film_yang_berelasi_dengannya(List_Relasi LR, ListAktor LA);
void Show_setiap_data_film_beserta_data_aktor_yang_berelasi_dengannya(List_Relasi L, List_FILM LF);
int Count_jumlah_Film_dari_Aktor_tertentu(List_Relasi L, adrAktor aktor);
int Count_jumlah_Aktor_dari_Film_tertentu(List_Relasi L, adrFILM Film);
int Count_jumlah_Film_yang_tidak_ada_Aktor(List_Relasi LR, List_FILM LF);
int Count_jumlah_Aktor_yang_tidak_ada_Film(List_Relasi LR, ListAktor LA);
void Edit_Mengganti_Film_Dari_Aktor_Tertentu(List_Relasi &L, adrAktor aktor, adrFILM oldFilm, adrFILM newFilm );
void Edit_Mengganti_Aktor_Dari_Film_Tertentu(List_Relasi &L, adrFILM Film, adrAktor oldAktor, adrAktor newAktor );


#endif