#ifndef MLL_H_INCLUDED
#define MLL_H_INCLUDED

#include <iostream>
#include <string>

using namespace std;

struct Dokter {
    string idDokter;
    string nama;
    string spesialisasi;
    int kuotaMaks;
};

struct Pasien {
    string idPasien;
    string nama;
    int umur;
    string keluhan;
    string prioritas; // "Darurat" atau "Normal"
};

typedef struct ElmDokter *adrDokter;
typedef struct ElmPasien *adrPasien;

struct ElmPasien {
    Pasien info;
    adrPasien next;
};

struct ElmDokter {
    Dokter info;
    adrDokter next;
    adrPasien firstPasien;
};

struct ListRumahSakit {
    adrDokter first;
};

// Inisialisasi List
void createList(ListRumahSakit &L);

// Operasi Parent (Dokter)
adrDokter createParent(Dokter data);
bool insertParent(ListRumahSakit &L, adrDokter P);
bool deleteParent(ListRumahSakit &L, string idDokter);
adrDokter findParent(ListRumahSakit L, string idDokter);
void printParent(ListRumahSakit L);

// Operasi Child (Pasien)
adrPasien createChild(Pasien data);
bool insertChild(adrDokter parent, adrPasien C);
bool deleteChild(adrDokter parent, string idPasien);
adrPasien findChild(adrDokter parent, string idPasien);
void printChild(adrDokter parent);

// Traversal & Tampilan Lengkap
void printAll(ListRumahSakit L);

// Fitur Tambahan Sistem Rumah Sakit
int countChild(adrDokter parent);
adrPasien findPasienGlobal(ListRumahSakit L, string idPasien, adrDokter &dokterPenanggung);
bool transferPasien(ListRumahSakit &L, string idDokterAsal, string idDokterTujuan, string idPasien);
void filterPasienDarurat(ListRumahSakit L);
void showStatistik(ListRumahSakit L);
void seedData(ListRumahSakit &L);

#endif // MLL_H_INCLUDED
