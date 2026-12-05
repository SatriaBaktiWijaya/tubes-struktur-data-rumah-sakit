#include "mll.h"
#include <iomanip>

void createList(ListRumahSakit &L) {
    L.first = nullptr;
}

adrDokter createParent(Dokter data) {
    adrDokter P = new ElmDokter;
    P->info = data;
    P->next = nullptr;
    P->firstPasien = nullptr;
    return P;
}

adrDokter findParent(ListRumahSakit L, string idDokter) {
    adrDokter curr = L.first;
    while (curr != nullptr) {
        if (curr->info.idDokter == idDokter) {
            return curr;
        }
        curr = curr->next;
    }
    return nullptr;
}

bool insertParent(ListRumahSakit &L, adrDokter P) {
    if (P == nullptr) return false;
    if (findParent(L, P->info.idDokter) != nullptr) {
        return false;
    }

    if (L.first == nullptr) {
        L.first = P;
    } else {
        adrDokter curr = L.first;
        while (curr->next != nullptr) {
            curr = curr->next;
        }
        curr->next = P;
    }
    return true;
}

bool deleteParent(ListRumahSakit &L, string idDokter) {
    adrDokter curr = L.first;
    adrDokter prev = nullptr;

    while (curr != nullptr && curr->info.idDokter != idDokter) {
        prev = curr;
        curr = curr->next;
    }

    if (curr == nullptr) {
        return false;
    }

    // Bebaskan seluruh node child milik dokter sebelum menghapus parent
    adrPasien pChild = curr->firstPasien;
    while (pChild != nullptr) {
        adrPasien temp = pChild;
        pChild = pChild->next;
        delete temp;
    }
    curr->firstPasien = nullptr;

    if (prev == nullptr) {
        L.first = curr->next;
    } else {
        prev->next = curr->next;
    }

    delete curr;
    return true;
}

void printParent(ListRumahSakit L) {
    if (L.first == nullptr) {
        cout << "Belum ada data dokter terdaftar.\n";
        return;
    }

    cout << "================================================================================\n";
    cout << "| ID     | Nama Dokter                  | Spesialisasi        | Pasien / Kuota |\n";
    cout << "================================================================================\n";

    adrDokter curr = L.first;
    while (curr != nullptr) {
        int jml = countChild(curr);
        string rasio = to_string(jml) + " / " + to_string(curr->info.kuotaMaks);
        cout << "| " << left << setw(6) << curr->info.idDokter << " | "
             << left << setw(28) << curr->info.nama << " | "
             << left << setw(19) << curr->info.spesialisasi << " | "
             << right << setw(14) << rasio << " |\n";
        curr = curr->next;
    }
    cout << "================================================================================\n";
}

adrPasien createChild(Pasien data) {
    adrPasien C = new ElmPasien;
    C->info = data;
    C->next = nullptr;
    return C;
}

adrPasien findChild(adrDokter parent, string idPasien) {
    if (parent == nullptr) return nullptr;

    adrPasien curr = parent->firstPasien;
    while (curr != nullptr) {
        if (curr->info.idPasien == idPasien) {
            return curr;
        }
        curr = curr->next;
    }
    return nullptr;
}

int countChild(adrDokter parent) {
    if (parent == nullptr) return 0;

    int total = 0;
    adrPasien curr = parent->firstPasien;
    while (curr != nullptr) {
        total++;
        curr = curr->next;
    }
    return total;
}

bool insertChild(adrDokter parent, adrPasien C) {
    if (parent == nullptr || C == nullptr) return false;
    if (findChild(parent, C->info.idPasien) != nullptr) return false;
    if (countChild(parent) >= parent->info.kuotaMaks) return false;

    C->next = nullptr;

    // Pasien darurat masuk antrean depan, pasien normal masuk belakang
    if (parent->firstPasien == nullptr || C->info.prioritas == "Darurat") {
        C->next = parent->firstPasien;
        parent->firstPasien = C;
    } else {
        adrPasien curr = parent->firstPasien;
        while (curr->next != nullptr) {
            curr = curr->next;
        }
        curr->next = C;
    }
    return true;
}

bool deleteChild(adrDokter parent, string idPasien) {
    if (parent == nullptr || parent->firstPasien == nullptr) {
        return false;
    }

    adrPasien curr = parent->firstPasien;
    adrPasien prev = nullptr;

    while (curr != nullptr && curr->info.idPasien != idPasien) {
        prev = curr;
        curr = curr->next;
    }

    if (curr == nullptr) {
        return false;
    }

    if (prev == nullptr) {
        parent->firstPasien = curr->next;
    } else {
        prev->next = curr->next;
    }

    delete curr;
    return true;
}

void printChild(adrDokter parent) {
    if (parent == nullptr) {
        cout << "Dokter tidak ditemukan.\n";
        return;
    }

    cout << "Dokter: " << parent->info.nama << " (" << parent->info.idDokter
         << " - " << parent->info.spesialisasi << ") | Kuota: "
         << countChild(parent) << "/" << parent->info.kuotaMaks << "\n";

    if (parent->firstPasien == nullptr) {
        cout << "  -> Belum ada pasien di antrean.\n";
        return;
    }

    cout << "  +--------+----------------------+------+--------------------------+----------+\n";
    cout << "  | ID     | Nama Pasien          | Umur | Keluhan                  | Status   |\n";
    cout << "  +--------+----------------------+------+--------------------------+----------+\n";

    adrPasien curr = parent->firstPasien;
    while (curr != nullptr) {
        cout << "  | " << left << setw(6) << curr->info.idPasien << " | "
             << left << setw(20) << curr->info.nama << " | "
             << right << setw(4) << curr->info.umur << " | "
             << left << setw(24) << curr->info.keluhan << " | "
             << left << setw(8) << curr->info.prioritas << " |\n";
        curr = curr->next;
    }
    cout << "  +--------+----------------------+------+--------------------------+----------+\n";
}

void printAll(ListRumahSakit L) {
    if (L.first == nullptr) {
        cout << "Data rumah sakit masih kosong.\n";
        return;
    }

    cout << "\n================ STRUKTUR DATA DOKTER & PASIEN RUMAH SAKIT ================\n";
    adrDokter curr = L.first;
    int idx = 1;
    while (curr != nullptr) {
        cout << "\n[" << idx << "] ";
        printChild(curr);
        curr = curr->next;
        idx++;
    }
    cout << "\n===========================================================================\n";
}

adrPasien findPasienGlobal(ListRumahSakit L, string idPasien, adrDokter &dokterPenanggung) {
    dokterPenanggung = nullptr;
    adrDokter d = L.first;
    while (d != nullptr) {
        adrPasien p = findChild(d, idPasien);
        if (p != nullptr) {
            dokterPenanggung = d;
            return p;
        }
        d = d->next;
    }
    return nullptr;
}

bool transferPasien(ListRumahSakit &L, string idDokterAsal, string idDokterTujuan, string idPasien) {
    adrDokter asal = findParent(L, idDokterAsal);
    adrDokter tujuan = findParent(L, idDokterTujuan);

    if (asal == nullptr || tujuan == nullptr || asal == tujuan) {
        return false;
    }

    if (countChild(tujuan) >= tujuan->info.kuotaMaks) {
        return false;
    }

    adrPasien curr = asal->firstPasien;
    adrPasien prev = nullptr;
    while (curr != nullptr && curr->info.idPasien != idPasien) {
        prev = curr;
        curr = curr->next;
    }

    if (curr == nullptr) {
        return false;
    }

    // Lepas node dari dokter asal lalu pindahkan pointer ke dokter tujuan
    if (prev == nullptr) {
        asal->firstPasien = curr->next;
    } else {
        prev->next = curr->next;
    }
    curr->next = nullptr;

    return insertChild(tujuan, curr);
}

void filterPasienDarurat(ListRumahSakit L) {
    cout << "\n================ DAFTAR PASIEN PRIORITAS DARURAT ================\n";
    bool ada = false;
    adrDokter d = L.first;
    while (d != nullptr) {
        adrPasien p = d->firstPasien;
        while (p != nullptr) {
            if (p->info.prioritas == "Darurat") {
                cout << "- [" << p->info.idPasien << "] " << p->info.nama
                     << " (" << p->info.umur << " th) | Keluhan: " << p->info.keluhan
                     << " | Dokter: " << d->info.nama << "\n";
                ada = true;
            }
            p = p->next;
        }
        d = d->next;
    }

    if (!ada) {
        cout << "Tidak ada pasien dengan status Darurat saat ini.\n";
    }
    cout << "=================================================================\n";
}

void showStatistik(ListRumahSakit L) {
    int totalDokter = 0;
    int totalPasien = 0;
    int totalDarurat = 0;

    adrDokter tersibuk = nullptr;
    adrDokter tersenggang = nullptr;
    int maxPasien = -1;
    int minPasien = 999999;

    adrDokter d = L.first;
    while (d != nullptr) {
        totalDokter++;
        int jml = 0;
        adrPasien p = d->firstPasien;
        while (p != nullptr) {
            jml++;
            totalPasien++;
            if (p->info.prioritas == "Darurat") {
                totalDarurat++;
            }
            p = p->next;
        }

        if (jml > maxPasien) {
            maxPasien = jml;
            tersibuk = d;
        }
        if (jml < minPasien) {
            minPasien = jml;
            tersenggang = d;
        }
        d = d->next;
    }

    cout << "\n=================== STATISTIK RUMAH SAKIT ===================\n";
    cout << "Total Dokter Aktif   : " << totalDokter << " dokter\n";
    cout << "Total Pasien Dirawat : " << totalPasien << " pasien\n";
    cout << "Pasien Darurat       : " << totalDarurat << " pasien\n";
    cout << "Pasien Normal        : " << (totalPasien - totalDarurat) << " pasien\n";
    if (tersibuk != nullptr) {
        cout << "Dokter Tersibuk      : " << tersibuk->info.nama
             << " (" << maxPasien << " pasien)\n";
    }
    if (tersenggang != nullptr) {
        cout << "Dokter Paling Luang  : " << tersenggang->info.nama
             << " (" << minPasien << " pasien)\n";
    }
    cout << "=============================================================\n";
}

void seedData(ListRumahSakit &L) {
    Dokter d1 = {"DR-01", "dr. Budi Santoso, Sp.JP", "Jantung", 4};
    Dokter d2 = {"DR-02", "dr. Siti Rahmawati, Sp.A", "Anak", 4};
    Dokter d3 = {"DR-03", "dr. Hendra Wijaya, Sp.B", "Bedah Umum", 3};
    Dokter d4 = {"DR-04", "dr. Rina Kartika", "Poli Umum", 5};

    insertParent(L, createParent(d1));
    insertParent(L, createParent(d2));
    insertParent(L, createParent(d3));
    insertParent(L, createParent(d4));

    adrDokter p1 = findParent(L, "DR-01");
    adrDokter p2 = findParent(L, "DR-02");
    adrDokter p3 = findParent(L, "DR-03");
    adrDokter p4 = findParent(L, "DR-04");

    insertChild(p1, createChild({"PS-01", "Ahmad Fauzi", 58, "Nyeri dada kiri", "Darurat"}));
    insertChild(p1, createChild({"PS-02", "Dewi Lestari", 49, "Kontrol hipertensi", "Normal"}));

    insertChild(p2, createChild({"PS-03", "Rafi Pratama", 7, "Demam tinggi 3 hari", "Darurat"}));
    insertChild(p2, createChild({"PS-04", "Nayla Putri", 5, "Batuk pilek ringan", "Normal"}));

    insertChild(p3, createChild({"PS-05", "Joko Susilo", 34, "Patah tulang lengan", "Darurat"}));
    insertChild(p3, createChild({"PS-06", "Bambang Hermawan", 41, "Kontrol pasca operasi", "Normal"}));

    insertChild(p4, createChild({"PS-07", "Indah Permata", 23, "Migrain berkepanjangan", "Normal"}));
    insertChild(p4, createChild({"PS-08", "Dodi Kurniawan", 29, "Alergi kulit akut", "Normal"}));
}
