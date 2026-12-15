#include <iostream>
#include <limits>
#include <string>
#include "mll.h"

using namespace std;

void clearBuffer() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int main() {
    ListRumahSakit rs;
    createList(rs);
    seedData(rs);

    int pilihan = -1;

    cout << "=====================================================================\n";
    cout << "        SISTEM MANAJEMEN RUMAH SAKIT (MULTI LINKED LIST 1-N)         \n";
    cout << "        Kelompok: Hafiz (004), Alghifari (007),                      \n";
    cout << "                  Satria (017), Eko Rifki (036)                      \n";
    cout << "=====================================================================\n";
    cout << "[Info] Data awal dimuat: 4 Dokter dan 8 Pasien.\n";

    do {
        cout << "\n======================= MENU UTAMA =======================\n";
        cout << "1.  Tampilkan Semua Dokter & Pasien (printAll)\n";
        cout << "2.  Tampilkan Daftar Dokter (printParent)\n";
        cout << "3.  Tambah Dokter Baru (insertParent)\n";
        cout << "4.  Hapus Dokter (deleteParent)\n";
        cout << "5.  Cari Dokter & Lihat Pasiennya (findParent/printChild)\n";
        cout << "6.  Tambah Pasien ke Dokter (insertChild)\n";
        cout << "7.  Hapus Pasien / Selesai Berobat (deleteChild)\n";
        cout << "8.  Cari Pasien Global (findPasienGlobal)\n";
        cout << "9.  Rujuk / Transfer Pasien antar Dokter (transferPasien)\n";
        cout << "10. Filter Pasien Prioritas Darurat\n";
        cout << "11. Lihat Statistik Rumah Sakit\n";
        cout << "0.  Keluar\n";
        cout << "----------------------------------------------------------\n";
        cout << "Pilih menu [0-11]: ";

        if (!(cin >> pilihan)) {
            cout << "[Error] Input harus berupa angka.\n";
            clearBuffer();
            pilihan = -1;
            continue;
        }
        clearBuffer();

        switch (pilihan) {
            case 1:
                printAll(rs);
                break;

            case 2:
                printParent(rs);
                break;

            case 3: {
                Dokter d;
                cout << "\n--- TAMBAH DOKTER BARU ---\n";
                cout << "ID Dokter (misal DR-05) : ";
                getline(cin, d.idDokter);
                cout << "Nama Dokter             : ";
                getline(cin, d.nama);
                cout << "Spesialisasi            : ";
                getline(cin, d.spesialisasi);
                cout << "Kuota Maksimal Pasien   : ";
                cin >> d.kuotaMaks;
                clearBuffer();

                adrDokter P = createParent(d);
                if (insertParent(rs, P)) {
                    cout << "[Sukses] Dokter " << d.nama << " berhasil ditambahkan.\n";
                } else {
                    cout << "[Gagal] ID Dokter " << d.idDokter << " sudah terdaftar.\n";
                    delete P;
                }
                break;
            }

            case 4: {
                string idDokter;
                cout << "\n--- HAPUS DOKTER ---\n";
                cout << "Masukkan ID Dokter yang dihapus: ";
                getline(cin, idDokter);

                if (deleteParent(rs, idDokter)) {
                    cout << "[Sukses] Dokter " << idDokter << " beserta data antreannya telah dihapus.\n";
                } else {
                    cout << "[Gagal] Dokter dengan ID " << idDokter << " tidak ditemukan.\n";
                }
                break;
            }

            case 5: {
                string idDokter;
                cout << "\n--- CARI DOKTER & PASIENNYA ---\n";
                cout << "Masukkan ID Dokter: ";
                getline(cin, idDokter);

                adrDokter found = findParent(rs, idDokter);
                if (found != nullptr) {
                    printChild(found);
                } else {
                    cout << "[Info] Dokter dengan ID " << idDokter << " tidak ditemukan.\n";
                }
                break;
            }

            case 6: {
                string idDokter;
                cout << "\n--- TAMBAH PASIEN KE DOKTER ---\n";
                cout << "ID Dokter Tujuan: ";
                getline(cin, idDokter);

                adrDokter d = findParent(rs, idDokter);
                if (d == nullptr) {
                    cout << "[Gagal] Dokter tidak ditemukan.\n";
                    break;
                }

                Pasien p;
                cout << "ID Pasien (misal PS-09) : ";
                getline(cin, p.idPasien);

                adrDokter dummy = nullptr;
                if (findPasienGlobal(rs, p.idPasien, dummy) != nullptr) {
                    cout << "[Gagal] ID Pasien " << p.idPasien << " sudah terdaftar.\n";
                    break;
                }

                cout << "Nama Pasien             : ";
                getline(cin, p.nama);
                cout << "Umur                    : ";
                cin >> p.umur;
                clearBuffer();
                cout << "Keluhan                 : ";
                getline(cin, p.keluhan);

                int pilihPrio;
                cout << "Prioritas (1. Darurat / 2. Normal): ";
                cin >> pilihPrio;
                clearBuffer();
                p.prioritas = (pilihPrio == 1) ? "Darurat" : "Normal";

                adrPasien C = createChild(p);
                if (insertChild(d, C)) {
                    cout << "[Sukses] Pasien " << p.nama << " (" << p.prioritas
                         << ") berhasil ditambahkan ke " << d->info.nama << ".\n";
                } else {
                    cout << "[Gagal] Kuota dokter " << d->info.nama << " sudah penuh.\n";
                    delete C;
                }
                break;
            }

            case 7: {
                string idDokter, idPasien;
                cout << "\n--- HAPUS PASIEN DARI DOKTER ---\n";
                cout << "ID Dokter : ";
                getline(cin, idDokter);
                cout << "ID Pasien : ";
                getline(cin, idPasien);

                adrDokter d = findParent(rs, idDokter);
                if (d == nullptr) {
                    cout << "[Gagal] Dokter tidak ditemukan.\n";
                } else if (deleteChild(d, idPasien)) {
                    cout << "[Sukses] Pasien " << idPasien << " berhasil dihapus dari " << d->info.nama << ".\n";
                } else {
                    cout << "[Gagal] Pasien " << idPasien << " tidak ada di dokter tersebut.\n";
                }
                break;
            }

            case 8: {
                string idPasien;
                cout << "\n--- PENCARIAN GLOBAL PASIEN ---\n";
                cout << "Masukkan ID Pasien: ";
                getline(cin, idPasien);

                adrDokter penanggung = nullptr;
                adrPasien p = findPasienGlobal(rs, idPasien, penanggung);
                if (p != nullptr && penanggung != nullptr) {
                    cout << "[Ditemukan]\n";
                    cout << "  Pasien   : " << p->info.nama << " (" << p->info.idPasien
                         << ", " << p->info.umur << " th)\n";
                    cout << "  Keluhan  : " << p->info.keluhan << "\n";
                    cout << "  Status   : " << p->info.prioritas << "\n";
                    cout << "  Dokter   : " << penanggung->info.nama
                         << " (" << penanggung->info.idDokter << " - "
                         << penanggung->info.spesialisasi << ")\n";
                } else {
                    cout << "[Info] Pasien " << idPasien << " tidak ditemukan di seluruh rumah sakit.\n";
                }
                break;
            }

            case 9: {
                string asal, tujuan, idPasien;
                cout << "\n--- RUJUK / TRANSFER PASIEN ANTAR DOKTER ---\n";
                cout << "ID Dokter Asal   : ";
                getline(cin, asal);
                cout << "ID Dokter Tujuan : ";
                getline(cin, tujuan);
                cout << "ID Pasien        : ";
                getline(cin, idPasien);

                if (transferPasien(rs, asal, tujuan, idPasien)) {
                    cout << "[Sukses] Pasien " << idPasien << " berhasil dirujuk dari "
                         << asal << " ke " << tujuan << ".\n";
                } else {
                    cout << "[Gagal] Transfer gagal (cek ID dokter/pasien atau kuota dokter tujuan).\n";
                }
                break;
            }

            case 10:
                filterPasienDarurat(rs);
                break;

            case 11:
                showStatistik(rs);
                break;

            case 0:
                cout << "\nTerima kasih, program selesai.\n";
                break;

            default:
                cout << "[Peringatan] Pilihan menu tidak valid.\n";
                break;
        }

        if (pilihan != 0) {
            char lanjut;
            cout << "\nKembali ke menu utama? (y/n): ";
            cin >> lanjut;
            clearBuffer();
            if (lanjut == 'n' || lanjut == 'N') {
                cout << "\nTerima kasih, program selesai.\n";
                break;
            }
        }
    } while (pilihan != 0);

    return 0;
}
