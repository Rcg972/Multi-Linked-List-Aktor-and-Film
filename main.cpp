#include <iostream>
#include "aktor.h"
#include "film.h"
#include "relasi.h"

using namespace std;

void tampilkanMenu() {
    cout << "\n========================================" << endl;
    cout << "   SISTEM MANAJEMEN AKTOR DAN FILM" << endl;
    cout << "========================================" << endl;
    cout << "1.  Tambah Aktor" << endl;
    cout << "2.  Tambah Film" << endl;
    cout << "3.  Tambah Relasi Aktor-Film" << endl;
    cout << "4.  Tampilkan Semua Aktor" << endl;
    cout << "5.  Tampilkan Semua Film" << endl;
    cout << "6.  Cari Aktor" << endl;
    cout << "7.  Cari Film" << endl;
    cout << "8.  Tampilkan Film dari Aktor Tertentu" << endl;
    cout << "9.  Tampilkan Aktor dari Film Tertentu" << endl;
    cout << "10. Tampilkan Semua Relasi Aktor-Film" << endl;
    cout << "11. Tampilkan Semua Relasi Film-Aktor" << endl;
    cout << "12. Hitung Jumlah Film dari Aktor" << endl;
    cout << "13. Hitung Jumlah Aktor dari Film" << endl;
    cout << "14. Hitung Film Tanpa Aktor" << endl;
    cout << "15. Hitung Aktor Tanpa Film" << endl;
    cout << "16. Edit Relasi - Ganti Film dari Aktor" << endl;
    cout << "17. Edit Relasi - Ganti Aktor dari Film" << endl;
    cout << "18. Hapus Relasi" << endl;
    cout << "0.  Keluar" << endl;
    cout << "========================================" << endl;
    cout << "Pilih menu: ";
}

int main() {
    ListAktor LA;
    List_FILM LF;
    List_Relasi LR;

    createListAktor(LA);
    createList(LF);
    createList(LR);

    int pilihan;
    
    do {
        tampilkanMenu();
        cin >> pilihan;
        cin.ignore();

        switch(pilihan) {
            case 1: {
                // Tambah Aktor
                infotypeAktor dataAktor;
                cout << "\n--- Tambah Aktor ---" << endl;
                cout << "ID Aktor: ";
                getline(cin, dataAktor.idAktor);
                cout << "Nama Aktor: ";
                getline(cin, dataAktor.namaAktor);
                cout << "Negara Asal: ";
                getline(cin, dataAktor.negaraAsal);
                cout << "Tahun Lahir: ";
                cin >> dataAktor.tahunLahir;
                cin.ignore();

                adrAktor P = createElmAktor(dataAktor);
                insertLastAktor(LA, P);
                cout << "Aktor berhasil ditambahkan!" << endl;
                break;
            }

            case 2: {
                // Tambah Film
                infotypeFILM dataFilm;
                cout << "\n--- Tambah Film ---" << endl;
                cout << "ID Film: ";
                getline(cin, dataFilm.idFilm);
                cout << "Judul Film: ";
                getline(cin, dataFilm.judulFilm);
                cout << "Tahun Rilis: ";
                cin >> dataFilm.tahunRilis;
                cin.ignore();

                adrFILM P = alokasi(dataFilm);
                insertFirst(LF, P);
                cout << "Film berhasil ditambahkan!" << endl;
                break;
            }

            case 3: {
                // Tambah Relasi
                string idAktor, idFilm;
                cout << "\n--- Tambah Relasi Aktor-Film ---" << endl;
                cout << "ID Aktor: ";
                getline(cin, idAktor);
                cout << "ID Film: ";
                getline(cin, idFilm);

                adrAktor PA = findAktorByID(LA, idAktor);
                adrFILM PF = find_Id_Film(LF, idFilm);

                if (PA != NULL && PF != NULL) {
                    if (!Hubungan_Aktor_Film(LR, PA, PF)) {
                        adrRL PR = alokasi(PA, PF);
                        insertLastRelasi(LR, PR);
                        cout << "Relasi berhasil ditambahkan!" << endl;
                    } else {
                        cout << "Relasi sudah ada!" << endl;
                    }
                } else {
                    cout << "Aktor atau Film tidak ditemukan!" << endl;
                }
                break;
            }

            case 4: {
                // Tampilkan Semua Aktor
                cout << "\n--- Daftar Semua Aktor ---" << endl;
                if (LA.first == NULL) {
                    cout << "Belum ada data aktor." << endl;
                } else {
                    showAktor(LA);
                }
                break;
            }

            case 5: {
                // Tampilkan Semua Film
                cout << "\n--- Daftar Semua Film ---" << endl;
                showAllFilm(LF);
                break;
            }

            case 6: {
                // Cari Aktor
                int subPilihan;
                cout << "\n--- Cari Aktor ---" << endl;
                cout << "1. Cari berdasarkan ID" << endl;
                cout << "2. Cari berdasarkan Nama" << endl;
                cout << "3. Cari berdasarkan Negara" << endl;
                cout << "4. Cari berdasarkan Tahun Lahir" << endl;
                cout << "Pilih: ";
                cin >> subPilihan;
                cin.ignore();

                adrAktor hasil = NULL;
                if (subPilihan == 1) {
                    string id;
                    cout << "Masukkan ID Aktor: ";
                    getline(cin, id);
                    hasil = findAktorByID(LA, id);
                } else if (subPilihan == 2) {
                    string nama;
                    cout << "Masukkan Nama Aktor: ";
                    getline(cin, nama);
                    hasil = findAktorByNama(LA, nama);
                } else if (subPilihan == 3) {
                    string negara;
                    cout << "Masukkan Negara Asal: ";
                    getline(cin, negara);
                    hasil = findAktorByNegara(LA, negara);
                } else if (subPilihan == 4) {
                    int tahun;
                    cout << "Masukkan Tahun Lahir: ";
                    cin >> tahun;
                    hasil = findAktorByTahunLahir(LA, tahun);
                }

                if (hasil != NULL) {
                    cout << "\nAktor ditemukan:" << endl;
                    cout << "ID: " << hasil->info.idAktor << endl;
                    cout << "Nama: " << hasil->info.namaAktor << endl;
                    cout << "Negara: " << hasil->info.negaraAsal << endl;
                    cout << "Tahun Lahir: " << hasil->info.tahunLahir << endl;
                } else {
                    cout << "Aktor tidak ditemukan!" << endl;
                }
                break;
            }

            case 7: {
                // Cari Film
                int subPilihan;
                cout << "\n--- Cari Film ---" << endl;
                cout << "1. Cari berdasarkan ID" << endl;
                cout << "2. Cari berdasarkan Judul" << endl;
                cout << "3. Cari berdasarkan Tahun" << endl;
                cout << "Pilih: ";
                cin >> subPilihan;
                cin.ignore();

                adrFILM hasil = NULL;
                if (subPilihan == 1) {
                    string id;
                    cout << "Masukkan ID Film: ";
                    getline(cin, id);
                    hasil = find_Id_Film(LF, id);
                } else if (subPilihan == 2) {
                    string judul;
                    cout << "Masukkan Judul Film: ";
                    getline(cin, judul);
                    hasil = find_Judul_Film(LF, judul);
                } else if (subPilihan == 3) {
                    int tahun;
                    cout << "Masukkan Tahun Rilis: ";
                    cin >> tahun;
                    hasil = find_Tahun_Film(LF, tahun);
                }

                if (hasil != NULL) {
                    cout << "\nFilm ditemukan:" << endl;
                    cout << "ID: " << hasil->info.idFilm << endl;
                    cout << "Judul: " << hasil->info.judulFilm << endl;
                    cout << "Tahun: " << hasil->info.tahunRilis << endl;
                } else {
                    cout << "Film tidak ditemukan!" << endl;
                }
                break;
            }

            case 8: {
                // Tampilkan Film dari Aktor Tertentu
                string idAktor;
                cout << "\n--- Film dari Aktor Tertentu ---" << endl;
                cout << "Masukkan ID Aktor: ";
                getline(cin, idAktor);

                adrAktor PA = findAktorByID(LA, idAktor);
                if (PA != NULL) {
                    Show_Film_Dari_Aktor_tertentu(LR, PA);
                } else {
                    cout << "Aktor tidak ditemukan!" << endl;
                }
                break;
            }

            case 9: {
                // Tampilkan Aktor dari Film Tertentu
                string idFilm;
                cout << "\n--- Aktor dari Film Tertentu ---" << endl;
                cout << "Masukkan ID Film: ";
                getline(cin, idFilm);

                adrFILM PF = find_Id_Film(LF, idFilm);
                if (PF != NULL) {
                    Show_Aktor_Dari_Film_tertentu(LR, PF);
                } else {
                    cout << "Film tidak ditemukan!" << endl;
                }
                break;
            }

            case 10: {
                // Tampilkan Semua Relasi Aktor-Film
                cout << "\n--- Semua Relasi (Aktor -> Film) ---" << endl;
                Show_setiap_data_aktor_beserta_data_film_yang_berelasi_dengannya(LR, LA);
                break;
            }

            case 11: {
                // Tampilkan Semua Relasi Film-Aktor
                cout << "\n--- Semua Relasi (Film -> Aktor) ---" << endl;
                Show_setiap_data_film_beserta_data_aktor_yang_berelasi_dengannya(LR, LF);
                break;
            }

            case 12: {
                // Hitung Jumlah Film dari Aktor
                string idAktor;
                cout << "\n--- Hitung Film dari Aktor ---" << endl;
                cout << "Masukkan ID Aktor: ";
                getline(cin, idAktor);

                adrAktor PA = findAktorByID(LA, idAktor);
                if (PA != NULL) {
                    int jumlah = Count_jumlah_Film_dari_Aktor_tertentu(LR, PA);
                    cout << "Jumlah film dari aktor " << PA->info.namaAktor << ": " << jumlah << endl;
                } else {
                    cout << "Aktor tidak ditemukan!" << endl;
                }
                break;
            }

            case 13: {
                // Hitung Jumlah Aktor dari Film
                string judulFilm;
                cout << "\n--- Hitung Aktor dari Film ---" << endl;
                cout << "Masukkan Judul Film: ";
                getline(cin, judulFilm);

                adrFILM PF= find_Judul_Film(LF, judulFilm);
                int jumlah = Count_jumlah_Aktor_dari_Film_tertentu(LR, PF);
                cout << "Jumlah aktor dari film " << judulFilm << ": " << jumlah << endl;
                break;
            } 

            case 14: {
                // Hitung Film Tanpa Aktor
                cout << "\n--- Hitung Film Tanpa Aktor ---" << endl;
                int jumlah = Count_jumlah_Film_yang_tidak_ada_Aktor(LR, LF);
                cout << "Jumlah film yang tidak memiliki aktor: " << jumlah << endl;
                break;
            }

            case 15: {
                // Hitung Aktor Tanpa Film
                cout << "\n--- Hitung Aktor Tanpa Film ---" << endl;
                int jumlah = Count_jumlah_Aktor_yang_tidak_ada_Film(LR, LA);
                cout << "Jumlah aktor yang tidak memiliki film: " << jumlah << endl;
                break;
            }

            case 16: {
                // Edit - Ganti Film dari Aktor
                string idAktor, idFilmLama, idFilmBaru;
                cout << "\n--- Edit: Ganti Film dari Aktor ---" << endl;
                cout << "ID Aktor: ";
                getline(cin, idAktor);
                cout << "ID Film Lama: ";
                getline(cin, idFilmLama);
                cout << "ID Film Baru: ";
                getline(cin, idFilmBaru);

                adrAktor PA = findAktorByID(LA, idAktor);
                adrFILM oldFilm = find_Id_Film(LF, idFilmLama);
                adrFILM newFilm = find_Id_Film(LF, idFilmBaru);

                if (PA != NULL && oldFilm != NULL && newFilm != NULL) {
                    Edit_Mengganti_Film_Dari_Aktor_Tertentu(LR, PA, oldFilm, newFilm);
                    cout << "Relasi berhasil diupdate!" << endl;
                } else {
                    cout << "Aktor atau Film tidak ditemukan!" << endl;
                }
                break;
            }

            case 17: {
                // Edit - Ganti Aktor dari Film
                string idFilm, idAktorLama, idAktorBaru;
                cout << "\n--- Edit: Ganti Aktor dari Film ---" << endl;
                cout << "ID Film: ";
                getline(cin, idFilm);
                cout << "ID Aktor Lama: ";
                getline(cin, idAktorLama);
                cout << "ID Aktor Baru: ";
                getline(cin, idAktorBaru);

                adrFILM PF = find_Id_Film(LF, idFilm);
                adrAktor oldAktor = findAktorByID(LA, idAktorLama);
                adrAktor newAktor = findAktorByID(LA, idAktorBaru);

                if (PF != NULL && oldAktor != NULL && newAktor != NULL) {
                    Edit_Mengganti_Aktor_Dari_Film_Tertentu(LR, PF, oldAktor, newAktor);
                    cout << "Relasi berhasil diupdate!" << endl;
                } else {
                    cout << "Film atau Aktor tidak ditemukan!" << endl;
                }
                break;
            }

            case 18: {
                // Hapus Relasi
                string idAktor, idFilm;
                cout << "\n--- Hapus Relasi ---" << endl;
                cout << "ID Aktor: ";
                getline(cin, idAktor);
                cout << "ID Film: ";
                getline(cin, idFilm);

                adrAktor PA = findAktorByID(LA, idAktor);
                adrFILM PF = find_Id_Film(LF, idFilm);

                if (PA != NULL && PF != NULL) {
                    adrRL prec = NULL;
                    adrRL PR = LR.head;

                    // Cari relasi yang akan dihapus
                    while (PR != NULL && !(PR->aktor == PA && PR->film == PF)) {
                        prec = PR;
                        PR = PR->next;
                    }

                    if (PR != NULL) {
                        if (PR == LR.head) {
                            deleteFirstRelasi(LR);
                            cout << "Relasi berhasil dihapus!" << endl;
                        } else if (PR == LR.tail) {
                            deleteLastRelasi(LR);
                            cout << "Relasi berhasil dihapus!" << endl;
                        } else {
                            deleteAfterRelasi(LR, prec);
                            cout << "Relasi berhasil dihapus!" << endl;
                        }
                    } else {
                        cout << "Relasi tidak ditemukan!" << endl;
                    }
                } else {
                    cout << "Aktor atau Film tidak ditemukan!" << endl;
                }
                break;
            }

            case 0:
                cout << "\nTerima kasih telah menggunakan sistem ini!" << endl;
                break;

            default:
                cout << "\nPilihan tidak valid!" << endl;
                break;
        }

        if (pilihan != 0) {
            cout << "\nTekan Enter untuk melanjutkan...";
            cin.get();
        }

    } while (pilihan != 0);

    return 0;
}