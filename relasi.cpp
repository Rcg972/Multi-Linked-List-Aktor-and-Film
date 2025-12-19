#include <iostream>
#include <string>
#include "relasi.h"
#include "aktor.h"
#include "film.h"


void createList(List_Relasi &L){
    L.head = nullptr;
    L.tail = nullptr;
}

adrRL alokasi(adrAktor aktor, adrFILM film){
    adrRL P = new Relasi {nullptr, aktor, film };
    return P;
}

void dealokasi(adrRL P){
    delete P;
}

void inserFirstRelasi(List_Relasi &L, adrRL P){
    if (L.head == nullptr){
        L.head = P;
        L.tail = P;
    }else{
        P->next = L.head;
        L.head = P;
    }
}

void insertLastRelasi(List_Relasi &L, adrRL P){
    if (L.head == nullptr){
        L.head = P;
        L.tail = P;
    }else{
        L.tail->next = P;
        L.tail = P;
    }
}

void deleteFirstRelasi(List_Relasi &L){
    if (L.head == nullptr){
        cout << "List Kosong" << endl;
        return;
    }

    if (L.head == L.tail){
        adrRL temp = L.head;
        L.head = nullptr;
        L.tail = nullptr;
        dealokasi(temp);
        return;
    }

    adrRL temp = L.head;
    L.head = L.head->next;
    dealokasi(temp);
}

void deleteLastRelasi(List_Relasi &L){
    if (L.head == nullptr){
        cout << "List Kosong" << endl;
        return;
    }

    if (L.head == L.tail){
        adrRL temp = L.head;
        L.head = nullptr;
        L.tail = nullptr;
        dealokasi(temp);
        return;
    }

    adrRL temp = L.head;
    while (temp != nullptr){
        temp = temp->next;
    }

    dealokasi(L.tail);
    L.tail = temp;
    L.tail->next = nullptr;
}

void deleteAfterRelasi(List_Relasi &L, adrRL Target){
    if (L.head == nullptr){
        cout << "List Kosong" << endl;
        return;
    }

    if (Target->next == nullptr){
        cout << "Tidak bisa hapus setelah node ini" << endl;
        return;
    }

    if (Target->next == L.tail){
        deleteLastRelasi(L);
        return;
    }

    adrRL temp = Target->next;
    Target->next = temp->next;
    dealokasi(temp);
}

adrRL Find_Relasi_Aktor(List_Relasi L, adrAktor PA){
    adrRL temp = L.head;

    while (temp != nullptr){
        if (temp->aktor == PA){
            return temp;
        }
        temp = temp->next;
    }

    return NULL;
}

adrRL Find_Relasi_Film(List_Relasi L, adrFILM PF){
    adrRL temp = L.head;

    while (temp != nullptr){
        if (temp->film == PF){
            return temp;
        }
        temp = temp->next;
    }

    return NULL;
}

bool Hubungan_Aktor_Film(List_Relasi L, adrAktor PA, adrFILM PF ){
    adrRL temp = L.head;

    while (temp != nullptr){
        if (temp->aktor == PA && temp->film == PF){
            return true;
        }
        temp = temp->next;
    }
    return false;
}

void Show_Film_Dari_Aktor_tertentu(List_Relasi L, adrAktor PA){
    if (L.head == nullptr){
        cout << "List Kosong" << endl;
        return;
    }

    adrRL temp = L.head;
    bool status = false;

    cout << "Daftar film dari aktor: " << PA->info.namaAktor << endl;
    while(temp != nullptr){
        if (temp->aktor == PA){
            status = true;
            cout << " (" 
                 << temp->film->info.idFilm << ", " 
                 << temp->film->info.judulFilm << ", " 
                 << temp->film->info.tahunRilis 
                 << ")" << endl;
        }
        temp = temp->next;
    }
    if (!status){
        cout << " Tidak ada film yang berkaitan dengan aktor tersebut";
    }
}

void Show_Aktor_Dari_Film_tertentu(List_Relasi L, adrFILM PF){
    if (L.head == nullptr){
        cout << "List Kosong" << endl;
        return;
    }

    adrRL temp = L.head;
    bool status = false;

    cout << "Daftar aktor dari Judul Film: " << PF->info.judulFilm << endl;
    while(temp != nullptr){
        if (temp->film == PF){
            status = true;
            cout << " (" 
                 << temp->aktor->info.idAktor << ", " 
                 << temp->aktor->info.namaAktor << ", " 
                 << temp->aktor->info.negaraAsal << ", " 
                 << temp->aktor->info.tahunLahir 
                 <<")" << endl;
        }
        temp = temp->next;
    }
    if (!status){
        cout << " Tidak ada aktor yang terkait dengan film tersebut ";
    }
}


void Show_setiap_data_aktor_beserta_data_film_yang_berelasi_dengannya(List_Relasi LR, ListAktor LA){
    if (LR.head == nullptr){
        cout << "List Kosong" << endl;
        return;
    }

    adrAktor PA = LA.first;

    while (PA != nullptr){
        cout << "List film yang berlasi dengan " << PA->info.namaAktor << ": " << endl;
        bool status_ada = false;
        adrRL PR = LR.head;
        while (PR != nullptr){
            if (PR->aktor == PA){
                status_ada = true;
                cout << " (" 
                     << PR->film->info.idFilm << ", " 
                     << PR->film->info.judulFilm << ", " 
                     << PR->film->info.tahunRilis 
                     << ")" << endl;
            }
            PR = PR->next;
            
        }
        if (!status_ada){
                cout << " Tidak ada film yang berelasi dengan aktor ini" << endl;
        }
        cout << endl;
        PA = PA->next;
    }

}

void Show_setiap_data_film_beserta_data_aktor_yang_berelasi_dengannya(List_Relasi LR, List_FILM LF){
    if (LR.head == nullptr){
        cout << "List Kosong" << endl;
        return;
    }

    adrFILM PF = LF.head;

    while (PF != nullptr){
        cout << "List aktor yang berelasi dengan film " << PF->info.judulFilm << ":" << endl;

         adrRL PR = LR.head;
         bool status_ada = false;

         while (PR != nullptr){
            if (PR->film == PF){
                status_ada = true;
                cout << " (" 
                     << PR->aktor->info.idAktor << ", " 
                     << PR->aktor->info.namaAktor << ", " 
                     << PR->aktor->info.negaraAsal << ", " 
                     << PR->aktor->info.tahunLahir 
                     <<")" << endl;
            }
            PR = PR->next;
         }
         
         if (!status_ada){
            cout << "Tidak ada aktor yang berelasi dengan film ini" << endl;
         }

         cout << endl;
         PF = PF->next;
    }
}

int Count_jumlah_Film_dari_Aktor_tertentu(List_Relasi L, adrAktor LA){
    if (L.head == nullptr){
        cout << "List Kosong" << endl;
        return 0;
    }

    int count = 0;

    adrRL temp = L.head;

    while (temp != nullptr){
        if (temp->aktor == LA){
            count += 1;
        }
        temp = temp->next;
    }

    return count;
}

int Count_jumlah_Aktor_dari_Film_tertentu(List_Relasi L, adrFILM film){
    if (L.head == nullptr){
        cout << "List Kosong" << endl;
        return 0;
    }

    int count = 0;

    adrRL temp = L.head;

    while (temp != nullptr){
        if (temp->film->info.judulFilm == film->info.judulFilm){
            count += 1;
        }
        temp = temp->next;
    }

    return count;
}

int Count_jumlah_Film_yang_tidak_ada_Aktor(List_Relasi LR, List_FILM LF){
    if (LR.head == nullptr){
        cout << "List Kosong" << endl;
        return 0;
    }

    adrFILM PF = LF.head;
    int count = 0;

    while (PF != nullptr){
        bool adaRelasi = false;
        adrRL PR = LR.head;

        while (PR != nullptr){
            if (PR->film == PF){
                adaRelasi = true;
                break;
            }
            PR = PR->next;
        }

        if (!adaRelasi){
            count += 1;
        }

        PF = PF->next;
    }

    return count;
}

int Count_jumlah_Aktor_yang_tidak_ada_Film(List_Relasi LR, ListAktor LA){
    if (LR.head == nullptr){
        cout << "List Kosong" << endl;
        return 0;
    }

    adrAktor PA = LA.first;
    int count = 0;

    while (PA != nullptr){
        bool adaRelasi = false;
        adrRL PR = LR.head;

        while (PR != nullptr){
            if (PR->aktor == PA){
                adaRelasi = true;
                break;
            }
            PR = PR->next;
        }

        if (!adaRelasi){
            count += 1;
        }
        PA = PA->next;
    }

    return count;
}

void Edit_Mengganti_Film_Dari_Aktor_Tertentu(List_Relasi &LR, adrAktor aktor, adrFILM oldFilm, adrFILM newFilm ){
    if (LR.head == nullptr){
        cout << "List Kosong" << endl;
    }

    adrRL PR = LR.head;

    while (PR != nullptr){
        if (PR->film == oldFilm && PR->aktor == aktor){
            PR->film = newFilm;
            break;
        }
        PR = PR->next;
    }

    
}

void Edit_Mengganti_Aktor_Dari_Film_Tertentu(List_Relasi &LR, adrFILM Film, adrAktor oldAktor, adrAktor newAktor ){
    if (LR.head == nullptr){
        cout << "List Kosong" << endl;
    }

    adrRL PR = LR.head;

    while (PR != nullptr){
        if (PR->film == Film && PR->aktor == oldAktor){
            PR->aktor = newAktor;
            break;
        }
        PR = PR->next;
    }
}