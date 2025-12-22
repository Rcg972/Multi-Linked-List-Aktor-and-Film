#include <iostream>
#include <string>
#include "aktor.h"
#include "film.h"
#include "relasi.h"

using namespace std;

void displayMenu() {
    cout << "\n=====================================" << endl;
    cout << "  SISTEM MANAJEMEN AKTOR DAN FILM" << endl;
    cout << "=====================================" << endl;
    cout << "1. INSERT" << endl;
    cout << "2. DELETE" << endl;
    cout << "3. FIND" << endl;
    cout << "4. SHOW" << endl;
    cout << "5. COUNT" << endl;
    cout << "6. EDIT RELASI" << endl;
    cout << "0. EXIT" << endl;
    cout << "=====================================" << endl;
    cout << "Pilihan: ";
}

void menuInsert(ListAktor &LA, List_FILM &LF, List_Relasi &LR) {
    int pilihan;
    cout << "\n--- MENU INSERT ---" << endl;
    cout << "1. Insert Element Aktor" << endl;
    cout << "2. Insert Element Film" << endl;
    cout << "3. Insert Element Relasi Aktor-Film" << endl;
    cout << "Pilihan: ";
    cin >> pilihan;
    cin.ignore();

    if (pilihan == 1) {
        infotypeAktor dataAktor;
        cout << "Masukkan ID Aktor: ";
        getline(cin, dataAktor.idAktor);
        cout << "Masukkan Nama Aktor: ";
        getline(cin, dataAktor.namaAktor);
        cout << "Masukkan Negara Asal: ";
        getline(cin, dataAktor.negaraAsal);
        cout << "Masukkan Tahun Lahir: ";
        cin >> dataAktor.tahunLahir;
        
        adrAktor P = createElmAktor(dataAktor);
        insertLastAktor(LA, P);
        cout << "Data aktor berhasil ditambahkan!" << endl;
        
    } else if (pilihan == 2) {
        infotypeFILM dataFilm;
        cout << "Masukkan ID Film: ";
        getline(cin, dataFilm.idFilm);
        cout << "Masukkan Judul Film: ";
        getline(cin, dataFilm.judulFilm);
        cout << "Masukkan Tahun Rilis: ";
        cin >> dataFilm.tahunRilis;
        
        adrFILM P = alokasi(dataFilm);
        insertFirst(LF, P);
        cout << "Data film berhasil ditambahkan!" << endl;
        
    } else if (pilihan == 3) {
        string namaAktor, judulFilm;
        cout << "Masukkan Nama Aktor: ";
        getline(cin, namaAktor);
        cout << "Masukkan Judul Film: ";
        getline(cin, judulFilm);
        
        adrAktor PA = findAktorByNama(LA, namaAktor);
        adrFILM PF = find_Judul_Film(LF, judulFilm);
        
        if (PA != NULL && PF != NULL) {
            adrRL PR = alokasi(PA, PF);
            insertLastRelasi(LR, PR);
            cout << "Relasi berhasil ditambahkan!" << endl;
        } else {
            cout << "Aktor atau Film tidak ditemukan!" << endl;
        }
    } else {
        cout << "Pilihan tidak valid!" << endl;
    }
}

void menuDelete(ListAktor &LA, List_FILM &LF, List_Relasi &LR) {
    int pilihan;
    cout << "\n--- MENU DELETE ---" << endl;
    cout << "1. Delete Element Aktor" << endl;
    cout << "2. Delete Element Film" << endl;
    cout << "3. Delete Element Relasi" << endl;
    cout << "Pilihan: ";
    cin >> pilihan;
    cin.ignore();

    if (pilihan == 1) {
        string namaAktor;
        cout << "Masukkan ID Aktor yang akan dihapus: ";
        getline(cin, namaAktor);
        
        adrAktor P = findAktorByNama(LA, namaAktor);
        if (P != NULL) {
            if (P == LA.first) {
                adrAktor temp;
                deleteFirstAktor(LA, temp);
                delete temp;
            } else if (P == LA.last) {
                adrAktor temp;
                deleteLastAktor(LA, temp);
                delete temp;
            } else {
                adrAktor Prec = LA.first;
                while (Prec->next != P) {
                    Prec = Prec->next;
                }
                adrAktor temp;
                deleteAfterAktor(LA, Prec, temp);
                delete temp;
            }
            cout << "Data aktor berhasil dihapus!" << endl;
        } else {
            cout << "Aktor tidak ditemukan!" << endl;
        }
        
    } else if (pilihan == 2) {
        string judulFilm;
        cout << "Masukkan ID Film yang akan dihapus: ";
        getline(cin, judulFilm);
        
        adrFILM P = find_Id_Film(LF, judulFilm);
        if (P != NULL) {
            adrFILM temp;
            deleteFirst(LF, temp);
            dealokasi(temp);
            cout << "Data film berhasil dihapus!" << endl;
        } else {
            cout << "Film tidak ditemukan!" << endl;
        }
        
    } else if (pilihan == 3) {
        deleteFirstRelasi(LR);
        cout << "Relasi pertama berhasil dihapus!" << endl;
    } else {
        cout << "Pilihan tidak valid!" << endl;
    }
}

void menuFind(ListAktor LA, List_FILM LF, List_Relasi LR) {
    int pilihan;
    cout << "\n--- MENU FIND ---" << endl;
    cout << "1. Find Element Aktor" << endl;
    cout << "2. Find Element Film" << endl;
    cout << "3. Find Relasi Aktor dan Film" << endl;
    cout << "Pilihan: ";
    cin >> pilihan;
    cin.ignore();

    if (pilihan == 1) {
        string namaAktor;
        cout << "Masukkan Nama Aktor: ";
        getline(cin, namaAktor);
        
        adrAktor P = findAktorByNama(LA, namaAktor);
        if (P != NULL) {
            cout << "\n--- Data Ditemukan ---" << endl;
            cout << "ID Aktor: " << P->info.idAktor << endl;
            cout << "Nama: " << P->info.namaAktor << endl;
            cout << "Negara: " << P->info.negaraAsal << endl;
            cout << "Tahun Lahir: " << P->info.tahunLahir << endl;
        } else {
            cout << "Aktor tidak ditemukan!" << endl;
        }
        
    } else if (pilihan == 2) {
        string judulFilm;
        cout << "Masukkan Judul Film: ";
        getline(cin, judulFilm);
        
        adrFILM P = find_Judul_Film(LF, judulFilm);
        if (P != NULL) {
            cout << "\n--- Data Ditemukan ---" << endl;
            cout << "ID Film: " << P->info.idFilm << endl;
            cout << "Judul: " << P->info.judulFilm << endl;
            cout << "Tahun: " << P->info.tahunRilis << endl;
        } else {
            cout << "Film tidak ditemukan!" << endl;
        }
        
    } else if (pilihan == 3) {
        string namaAktor, judulFilm;
        cout << "Masukkan ID Aktor: ";
        getline(cin, namaAktor);
        cout << "Masukkan ID Film: ";
        getline(cin, judulFilm);
        
        adrAktor PA = findAktorByID(LA, namaAktor);
        adrFILM PF = find_Id_Film(LF, judulFilm);
        
        if (PA != NULL && PF != NULL) {
            bool ada = Hubungan_Aktor_Film(LR, PA, PF);
            if (ada) {
                cout << "Relasi ditemukan!" << endl;
            } else {
                cout << "Relasi tidak ditemukan!" << endl;
            }
        } else {
            cout << "Aktor atau Film tidak ditemukan!" << endl;
        }
    } else {
        cout << "Pilihan tidak valid!" << endl;
    }
}

void menuShow(ListAktor LA, List_FILM LF, List_Relasi LR) {
    int pilihan;
    cout << "\n--- MENU SHOW ---" << endl;
    cout << "1. Show Aktor dari Film Tertentu" << endl;
    cout << "2. Show Semua Data Aktor" << endl;
    cout << "3. Show Semua Data Film" << endl;
    cout << "4. Show Film dari Aktor Tertentu" << endl;
    cout << "5. Show Setiap Aktor dan Film yang Berelasi" << endl;
    cout << "6. Show Setiap Film dan Aktor yang Berelasi" << endl;
    cout << "Pilihan: ";
    cin >> pilihan;
    cin.ignore();

    if (pilihan == 1) {
        string judulFilm;
        cout << "Masukkan Judul Film: ";
        getline(cin, judulFilm);
        
        adrFILM PF = find_Judul_Film(LF, judulFilm);
        if (PF != NULL) {
            Show_Aktor_Dari_Film_tertentu(LR, PF);
        } else {
            cout << "Film tidak ditemukan!" << endl;
        }
        
    } else if (pilihan == 2) {
        cout << "\n--- SEMUA DATA AKTOR ---" << endl;
        showAktor(LA);
        
    } else if (pilihan == 3) {
        cout << "\n--- SEMUA DATA FILM ---" << endl;
        showAllFilm(LF);
        
    } else if (pilihan == 4) {
        string namaAktor;
        cout << "Masukkan Nama Aktor: ";
        getline(cin, namaAktor);
        
        adrAktor PA = findAktorByNama(LA, namaAktor);
        if (PA != NULL) {
            Show_Film_Dari_Aktor_tertentu(LR, PA);
        } else {
            cout << "Aktor tidak ditemukan!" << endl;
        }
        
    } else if (pilihan == 5) {
        cout << "\n--- SETIAP AKTOR DAN FILM YANG BERELASI ---" << endl;
        Show_setiap_data_aktor_beserta_data_film_yang_berelasi_dengannya(LR, LA);
        
    } else if (pilihan == 6) {
        cout << "\n--- SETIAP FILM DAN AKTOR YANG BERELASI ---" << endl;
        Show_setiap_data_film_beserta_data_aktor_yang_berelasi_dengannya(LR, LF);
        
    } else {
        cout << "Pilihan tidak valid!" << endl;
    }
}

void menuCount(ListAktor LA, List_FILM LF, List_Relasi LR) {
    int pilihan;
    cout << "\n--- MENU COUNT ---" << endl;
    cout << "1. Count Jumlah Film dari Aktor Tertentu" << endl;
    cout << "2. Count Jumlah Aktor dari Film Tertentu" << endl;
    cout << "3. Count Film Tanpa Aktor" << endl;
    cout << "4. Count Aktor Tanpa Film" << endl;
    cout << "Pilihan: ";
    cin >> pilihan;
    cin.ignore();

    if (pilihan == 1) {
        string namaAktor;
        cout << "Masukkan Nama Aktor: ";
        getline(cin, namaAktor);
        
        adrAktor PA = findAktorByNama(LA, namaAktor);
        if (PA != NULL) {
            int jumlah = Count_jumlah_Film_dari_Aktor_tertentu(LR, PA);
            cout << "Jumlah film dari aktor " << namaAktor << ": " << jumlah << endl;
        } else {
            cout << "Aktor tidak ditemukan!" << endl;
        }
        
    } else if (pilihan == 2) {
        string judulFilm;
        cout << "Masukkan Judul Film: ";
        getline(cin, judulFilm);
        
        adrFILM PF = find_Judul_Film(LF, judulFilm);
        if (PF != NULL) {
            int jumlah = Count_jumlah_Aktor_dari_Film_tertentu(LR, PF);
            cout << "Jumlah aktor dari film " << judulFilm << ": " << jumlah << endl;
        } else {
            cout << "Film tidak ditemukan!" << endl;
        }
        
    } else if (pilihan == 3) {
        int jumlah = Count_jumlah_Film_yang_tidak_ada_Aktor(LR, LF);
        cout << "Jumlah film tanpa aktor: " << jumlah << endl;
        
    } else if (pilihan == 4) {
        int jumlah = Count_jumlah_Aktor_yang_tidak_ada_Film(LR, LA);
        cout << "Jumlah aktor tanpa film: " << jumlah << endl;
        
    } else {
        cout << "Pilihan tidak valid!" << endl;
    }
}

void menuEditRelasi(ListAktor LA, List_FILM LF, List_Relasi &LR) {
    int pilihan;
    cout << "\n--- MENU EDIT RELASI ---" << endl;
    cout << "1. Edit: Ganti Aktor dari Film Tertentu" << endl;
    cout << "2. Edit: Ganti Film dari Aktor Tertentu" << endl;
    cout << "Pilihan: ";
    cin >> pilihan;
    cin.ignore();

    if (pilihan == 1) {
        string judulFilm, namaAktorLama, namaAktorBaru;
        cout << "Masukkan Judul Film: ";
        getline(cin, judulFilm);
        cout << "Masukkan Nama Aktor Lama: ";
        getline(cin, namaAktorLama);
        cout << "Masukkan Nama Aktor Baru: ";
        getline(cin, namaAktorBaru);
        
        adrFILM PF = find_Judul_Film(LF, judulFilm);
        adrAktor oldAktor = findAktorByNama(LA, namaAktorLama);
        adrAktor newAktor = findAktorByNama(LA, namaAktorBaru);
        
        if (PF != NULL && oldAktor != NULL && newAktor != NULL) {
            Edit_Mengganti_Aktor_Dari_Film_Tertentu(LR, PF, oldAktor, newAktor);
            cout << "Relasi berhasil diubah!" << endl;
        } else {
            cout << "Data tidak ditemukan!" << endl;
        }
        
    } else if (pilihan == 2) {
        string namaAktor, judulFilmLama, judulFilmBaru;
        cout << "Masukkan Nama Aktor: ";
        getline(cin, namaAktor);
        cout << "Masukkan Judul Film Lama: ";
        getline(cin, judulFilmLama);
        cout << "Masukkan Judul Film Baru: ";
        getline(cin, judulFilmBaru);
        
        adrAktor PA = findAktorByNama(LA, namaAktor);
        adrFILM oldFilm = find_Judul_Film(LF, judulFilmLama);
        adrFILM newFilm = find_Judul_Film(LF, judulFilmBaru);
        
        if (PA != NULL && oldFilm != NULL && newFilm != NULL) {
            Edit_Mengganti_Film_Dari_Aktor_Tertentu(LR, PA, oldFilm, newFilm);
            cout << "Relasi berhasil diubah!" << endl;
        } else {
            cout << "Data tidak ditemukan!" << endl;
        }
        
    } else {
        cout << "Pilihan tidak valid!" << endl;
    }
}

int main() {
    ListAktor LA;
    List_FILM LF;
    List_Relasi LR;
    
    // Inisialisasi semua list
    createListAktor(LA);
    createList(LF);
    createList(LR);
    
    cout << "==================================" << endl;
    cout << "  SELAMAT DATANG" << endl;
    cout << "  Sistem Manajemen Aktor dan Film" << endl;
    cout << "==================================" << endl;
    
    int pilihan;
    do {
        displayMenu();
        cin >> pilihan;
        cin.ignore();
        
        switch (pilihan) {
            case 1:
                menuInsert(LA, LF, LR);
                break;
            case 2:
                menuDelete(LA, LF, LR);
                break;
            case 3:
                menuFind(LA, LF, LR);
                break;
            case 4:
                menuShow(LA, LF, LR);
                break;
            case 5:
                menuCount(LA, LF, LR);
                break;
            case 6:
                menuEditRelasi(LA, LF, LR);
                break;
            case 0:
                cout << "\nTerima kasih telah menggunakan program ini!" << endl;
                break;
            default:
                cout << "\nPilihan tidak valid! Silakan coba lagi." << endl;
        }
        
    } while (pilihan != 0);
    
    return 0;
}