# Sistem Manajemen Rumah Sakit — Multi Linked List (1-to-N)

Tugas Besar (Project Based Learning) Mata Kuliah **Struktur Data** — Program Studi S1 Rekayasa Perangkat Lunak, Fakultas Informatika, Telkom University Purwokerto (Kelas **SE-09-01**).

Program ini mengimplementasikan struktur data **Multi Linked List (1-to-N)** dalam bahasa **C++** untuk mengelola relasi **Dokter (Parent)** dan **Pasien (Child)** di rumah sakit.

---

## Anggota Kelompok

| No | Nama Mahasiswa | NIM | Fokus Pengerjaan |
| :-: | :--- | :-: | :--- |
| 1 | Hafiz Alwan Susilo | `109092500004` | Desain ADT (`mll.h`) & Operasi Parent (Dokter) |
| 2 | M. Alghifari Agin Ramadhani | `109092500007` | Operasi Child (Pasien) & Traversal `printAll()` |
| 3 | Satria Bakti Wijaya | `109092500017` | Fitur Tambahan (Rujuk, Prioritas, Statistik, Cari Global) & `main.cpp` |
| 4 | Eko Rifki Setyawan | `109092500036` | Diagram Struktur MLL, Skenario Pengujian, & Penyusunan Laporan |

---

## Arsitektur Multi Linked List

![Diagram Struktur MLL Rumah Sakit](Diagram/diagram_mll_rumahsakit.png)

---

## Fitur Program

### Operasi Wajib
* **Parent (Dokter)**: `createParent()`, `insertParent()` (validasi ID unik), `deleteParent()` (otomatis dealokasi seluruh pasien miliknya), `findParent()`, `printParent()`.
* **Child (Pasien)**: `createChild()`, `insertChild()` (validasi kuota & prioritas), `deleteChild()`, `findChild()`, `printChild()`.
* **Traversal Lengkap**: `printAll()`.

### Fitur Tambahan (Nilai Kreatif)
* **Antrean Prioritas Darurat**: Pasien berstatus `Darurat` otomatis disisipkan di depan antrean dokter, sedangkan `Normal` di belakang.
* **Validasi Kuota Dokter**: Mencegah penambahan pasien jika kuota maksimal dokter sudah penuh.
* **Rujuk / Transfer Pasien antar Dokter** (`transferPasien`): Memindahkan pointer node pasien langsung dari satu dokter ke dokter lain tanpa alokasi ulang.
* **Pencarian Global Pasien** (`findPasienGlobal`): Mencari pasien lintas seluruh dokter sekaligus menampilkan dokter penanggung jawabnya.
* **Filter Pasien Darurat & Statistik Rumah Sakit**: Rekap jumlah dokter, total pasien, pasien darurat/normal, dokter tersibuk, dan dokter paling luang.
* **Data Preset Otomatis**: Saat dijalankan langsung memuat **4 Dokter & 8 Pasien** sebagai data awal.

### Lokasi Implementasi di Kode

| Bagian / Fitur | File & Baris | Keterangan |
| :--- | :--- | :--- |
| Definisi ADT & Prototipe | [`Code/mll.h`](Code/mll.h) | Struct `Dokter`, `Pasien`, `ElmDokter`, `ElmPasien`, `ListRumahSakit` |
| Operasi Parent (Dokter) | [`Code/mll.cpp` (L4–98)](Code/mll.cpp#L4-L98) | `createList`, `createParent`, `findParent`, `insertParent`, `deleteParent` (anti memory leak), `printParent` |
| Operasi Child (Pasien) | [`Code/mll.cpp` (L100–209)](Code/mll.cpp#L100-L209) | `createChild`, `findChild`, `countChild`, `insertChild` (prioritas & child last), `deleteChild`, `printChild` |
| Traversal Lengkap | [`Code/mll.cpp` (L211–227)](Code/mll.cpp#L211-L227) | `printAll()` menelusuri seluruh dokter & pasien |
| Pencarian Global & Transfer | [`Code/mll.cpp` (L229–275)](Code/mll.cpp#L229-L275) | `findPasienGlobal()` & `transferPasien()` (pindah pointer langsung) |
| Filter Darurat & Statistik | [`Code/mll.cpp` (L277–350)](Code/mll.cpp#L277-L350) | `filterPasienDarurat()` & `showStatistik()` |
| Data Preset (`seedData`) | [`Code/mll.cpp` (L352–379)](Code/mll.cpp#L352-L379) | 4 Dokter (`DR-01` s.d. `DR-04`) & 8 Pasien (`PS-01` s.d. `PS-08`) |
| Menu Interaktif (11 Fitur) | [`Code/main.cpp` (L13–251)](Code/main.cpp#L13-L251) | Pemanggilan `seedData` & switch menu `0`–`11` |

---

## Struktur Repositori

```text
.
├── Code/
│   ├── mll.h                    # Definisi struct & prototipe ADT MLL
│   ├── mll.cpp                  # Realisasi fungsi Parent, Child, & fitur tambahan
│   ├── main.cpp                 # Program utama & menu interaktif (11 fitur)
│   └── Tubes_RumahSakit.cbp     # File project siap buka untuk Code::Blocks
├── Diagram/
│   ├── diagram_mll_rumahsakit.png
│   └── diagram_mll_rumahsakit.svg
├── Laporan/
│   ├── TUBES_STRUKTUR-DATA_RUMAH-SAKIT_SE-09-01.docx
│   ├── TUBES_STRUKTUR-DATA_RUMAH-SAKIT_SE-09-01.pdf
│   └── screenshots/
├── Panduan/
│   └── Tugas Besar MK Struktur Data S1 RPL.docx
├── .vscode/tasks.json           # Konfigurasi build otomatis untuk VS Code
├── PANDUAN_INSTALL_LOKAL.md     # Tutorial lengkap run di berbagai IDE
└── README.md
```

---

## Cara Cepat Menjalankan (Quick Start)

```bash
git clone https://github.com/SatriaBaktiWijaya/tubes-struktur-data-rumah-sakit.git
cd tubes-struktur-data-rumah-sakit
g++ -Wall -std=c++11 Code/main.cpp Code/mll.cpp -o rumahsakit
```

* **Windows**: `.\rumahsakit.exe`
* **macOS / Linux**: `./rumahsakit`

> Untuk panduan lengkap cara memasang & menjalankan di **Code::Blocks**, **VS Code**, **Dev-C++**, **CLion**, atau **OnlineGDB**, baca file **[PANDUAN_INSTALL_LOKAL.md](PANDUAN_INSTALL_LOKAL.md)**.
