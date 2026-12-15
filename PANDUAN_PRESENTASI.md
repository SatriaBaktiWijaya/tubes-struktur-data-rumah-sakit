# Panduan Presentasi & Demo — Tubes Struktur Data (Sistem Manajemen Rumah Sakit)

Panduan ini disiapkan sebagai pegangan presentasi dan tanya-jawab demo untuk kelompok **SE-09-01**:
1. **Hafiz Alwan Susilo** (`109092500004`)
2. **M. Alghifari Agin Ramadhani** (`109092500007`)
3. **Satria Bakti Wijaya** (`109092500017`)
4. **Eko Rifki Setyawan** (`109092500036`)

---

## Alur Presentasi (4 Poin Utama)

### Bagian 1 — Perencanaan Diagram Skema & Arsitektur

**Poin yang dijelaskan:**
1. **Kenapa pakai relasi 1-to-N (Parent-Child)?**
   * Di rumah sakit, **1 Dokter** bisa menangani **banyak Pasien** dalam satu sesi praktik, sedangkan setiap pasien terdaftar di antrean dokter tertentu.
   * Karena jumlah dokter maupun pasien bisa bertambah dan berkurang secara dinamis saat program berjalan, kita pakai **Multi Linked List (1-to-N)** berbasis pointer, bukan array statis.
2. **Skema Node & Pointer (tunjukkan `Diagram/diagram_mll_rumahsakit.png`):**
   * **`ListRumahSakit`**: pintu masuk utama yang hanya menyimpan 1 pointer `first` (menunjuk ke dokter pertama).
   * **Parent (`ElmDokter`)**: menyimpan data `Dokter` (`idDokter`, `nama`, `spesialisasi`, `kuotaMaks`), pointer `next` (menghubungkan ke dokter berikutnya secara horizontal), dan pointer `firstPasien` (menunjuk ke pasien pertama milik dokter tersebut secara vertikal).
   * **Child (`ElmPasien`)**: menyimpan data `Pasien` (`idPasien`, `nama`, `umur`, `keluhan`, `prioritas`), dan pointer `next` (menunjuk ke pasien berikutnya di dokter yang sama).

   **Penjelasan Lengkap Membaca Diagram (`Diagram/diagram_mll_rumahsakit.png`):**
   * **1. Kotak Hitam Kiri (`ListRumahSakit.first`)**:
     * Ini adalah *head pointer* utama milik struct `ListRumahSakit`.
     * Panah biru dari `first` menunjuk langsung ke node dokter pertama (`DR-01`). Jika rumah sakit masih kosong, `first` bernilai `nullptr`.
   * **2. Baris Horizontal Biru (`PARENT LIST (DOKTER)`)**:
     * Terdiri dari 4 node `ElmDokter` (`DR-01` s.d. `DR-04`), masing-masing menampilkan ID dokter, nama, spesialisasi, dan `kuotaMaks`.
     * Bagian bawah tiap kotak dokter terbagi menjadi dua kolom pointer:
       * Kiri (`firstPasien ↓`): menunjuk ke antrean pasien pertama milik dokter tersebut.
       * Kanan (`next →`): menghubungkan ke node dokter berikutnya secara horizontal (`DR-01` -> `DR-02` -> `DR-03` -> `DR-04`).
     * Pada dokter paling akhir (`DR-04`), kolom `next` bernilai `nullptr` (menandakan akhir dari *Parent List*).
   * **3. Kolom Vertikal Hijau Tosca (`CHILD LIST (PASIEN / DOKTER)`)**:
     * Di bawah masing-masing dokter, panah hijau dari `firstPasien` mengarah ke node `ElmPasien` pertama miliknya.
     * Tiap kotak pasien memuat ID pasien, nama, umur, keluhan, serta **badge prioritas** di kanan atas:
       * **Badge Merah (`DARURAT`)**: pasien gawat darurat yang otomatis disisipkan di posisi paling depan (`firstPasien`), seperti `PS-01` di `DR-01`, `PS-03` di `DR-02`, dan `PS-05` di `DR-03`.
       * **Badge Biru (`NORMAL`)**: pasien reguler yang disisipkan di posisi belakang (*insert child last*), seperti `PS-02`, `PS-04`, `PS-06`, serta `PS-07` -> `PS-08` pada `DR-04`.
     * Di bagian bawah tiap node pasien terdapat pointer `next ↓` yang menyambung ke pasien berikutnya hingga pasien terakhir menunjuk `nullptr`.
   * **4. Cara Menjelaskan Diagram Langkah-demi-Langkah ke Dosen:**
     * *Mulai dari kiri atas*: *"Ini `ListRumahSakit.first` sebagai pintu masuk, menunjuk ke dokter pertama `DR-01`."*
     * *Geser ke kanan (horizontal)*: *"Dari `DR-01`, lewat pointer `next` kita bisa menelusuri semua dokter sampai `DR-04` yang `next`-nya `nullptr`."*
     * *Turun ke bawah (vertikal)*: *"Setiap dokter punya pointer `firstPasien` yang turun ke daftar pasiennya sendiri. Contohnya `DR-01` menunjuk ke `PS-01` yang berstatus Darurat, lalu `next`-nya menunjuk ke `PS-02` yang berstatus Normal, lalu berakhir di `nullptr`."*
     * *Tunjuk legenda bawah*: *"Warna biru menandakan Parent (`ElmDokter`), hijau tosca menandakan Child (`ElmPasien`), dan badge merah `DARURAT` menandakan pasien yang langsung disisipkan di depan antrean."*
3. **Arsitektur File Program (Modular ADT):**
   * `mll.h`: deklarasi seluruh `struct` dan prototipe fungsi/prosedur.
   * `mll.cpp`: realisasi algoritma seluruh operasi Parent, Child, traversal, dan fitur tambahan.
   * `main.cpp`: program utama berisi `seedData()` dan menu interaktif 1–11.

> **Contoh Kalimat Presentasi:**
> *"Untuk arsitekturnya, kami memodelkan sistem rumah sakit pakai Multi Linked List relasi satu-ke-banyak. List utamanya berisi node Dokter (`ElmDokter`) yang terhubung lewat pointer `next`, dan setiap node Dokter punya pointer `firstPasien` yang mengarah ke linked list pasiennya masing-masing (`ElmPasien`). Kodenya kami pisah secara modular menjadi `mll.h`, `mll.cpp`, dan `main.cpp` supaya rapi dan sesuai standar ADT."*

---

### Bagian 2 — Perencanaan Multi Linked List (Aturan & Fitur)

**Poin yang dijelaskan (beserta lokasi kodingan untuk ditunjukkan saat presentasi):**
1. **Ketentuan Data Minimal & Seed Data:**
   * Syarat panduan minimal **3 Parent & 5 Child**. Program kami langsung memuat **4 Dokter (`DR-01` s.d. `DR-04`) dan 8 Pasien (`PS-01` s.d. `PS-08`)** lewat fungsi `seedData(rs)` saat pertama dijalankan.
   * *Lokasi di kode*: [`Code/mll.cpp` baris 352–379](Code/mll.cpp#L352-L379) (dipanggil di [`Code/main.cpp` baris 16](Code/main.cpp#L16)).
2. **Operasi Wajib yang Direncanakan:**
   * **Parent (Dokter)**: `createParent()` ([`mll.cpp` L8–14](Code/mll.cpp#L8-L14)), `insertParent()` dengan validasi ID dokter unik ([`mll.cpp` L27–43](Code/mll.cpp#L27-L43)), `deleteParent()` ([`mll.cpp` L45–75](Code/mll.cpp#L45-L75)), `findParent()` ([`mll.cpp` L16–25](Code/mll.cpp#L16-L25)), `printParent()` ([`mll.cpp` L77–98](Code/mll.cpp#L77-L98)).
   * **Child (Pasien)**: `createChild()` ([`mll.cpp` L100–105](Code/mll.cpp#L100-L105)), `insertChild()` ([`mll.cpp` L132–151](Code/mll.cpp#L132-L151)), `deleteChild()` ([`mll.cpp` L153–178](Code/mll.cpp#L153-L178)), `findChild()` ([`mll.cpp` L107–118](Code/mll.cpp#L107-L118)), `printChild()` ([`mll.cpp` L180–209](Code/mll.cpp#L180-L209)).
   * **Traversal Lengkap**: `printAll()` untuk mencetak seluruh dokter beserta daftar pasiennya ([`mll.cpp` L211–227](Code/mll.cpp#L211-L227)).
3. **Proteksi Memori (Anti Memory Leak):**
   * Saat `deleteParent()` dijalankan untuk menghapus dokter, semua node child (`firstPasien`) di bawah dokter tersebut **dihapus dan di-`delete` satu per satu terlebih dahulu** sebelum node dokternya di-`delete`.
   * *Lokasi di kode*: [`Code/mll.cpp` baris 59–74](Code/mll.cpp#L59-L74) (loop `while (pChild != nullptr)` sebelum `delete curr;`).
4. **Fitur Tambahan (Nilai Kreatif):**
   * **Antrean Prioritas (`Darurat` vs `Normal`) & Batas Kuota Dokter (`kuotaMaks`)**: [`Code/mll.cpp` baris 132–151](Code/mll.cpp#L132-L151) (`insertChild` + `countChild`).
   * **Rujuk / Transfer Pasien (`transferPasien`)**: memindahkan pointer node pasien langsung dari dokter asal ke dokter tujuan tanpa bikin node baru ([`Code/mll.cpp` baris 243–275](Code/mll.cpp#L243-L275)).
   * **Pencarian Global (`findPasienGlobal`)**: [`Code/mll.cpp` baris 229–241](Code/mll.cpp#L229-L241).
   * **Filter Darurat (`filterPasienDarurat`)**: [`Code/mll.cpp` baris 277–299](Code/mll.cpp#L277-L299).
   * **Statistik Rumah Sakit (`showStatistik`)**: [`Code/mll.cpp` baris 301–350](Code/mll.cpp#L301-L350).

> **Contoh Kalimat Presentasi:**
> *"Dalam perencanaan Multi Linked List ini, kami memastikan semua operasi wajib Parent dan Child terpenuhi, plus kami jaga manajemen memorinya: kalau sebuah dokter dihapus lewat `deleteParent`, seluruh child pasiennya ikut didealokasi dulu supaya tidak terjadi memory leak. Selain itu kami tambah fitur kuota dokter, prioritas pasien darurat, rujuk antar dokter, pencarian global, dan statistik rumah sakit."*

---

### Bagian 3 — Operasi Child (Fokus: Insert Child Last / Antrean Belakang & Operasi Child Lainnya)

**Poin yang dijelaskan (tunjukkan fungsi `insertChild`, `deleteChild`, `findChild`, `printChild` di `mll.cpp`):**

1. **Alokasi Node Child (`createChild`)**:
   * Membuat node `ElmPasien` baru di heap dengan `new ElmPasien`, mengisi data pasien, dan mengatur `C->next = nullptr`.
2. **Validasi Sebelum Insert (`insertChild`)**:
   * Cek apakah `parent == nullptr` atau `C == nullptr`.
   * Cek duplikasi ID pasien di dokter tersebut lewat `findChild()`.
   * Cek apakah jumlah pasien saat ini (`countChild(parent)`) sudah mencapai `kuotaMaks`.
3. **Logika Insert Child Last (Pasien Normal) vs Insert First (Pasien Darurat)**:
   * **Operasi Child Last (default untuk pasien `Normal`)**:
     * Jika antrean masih kosong (`parent->firstPasien == nullptr`), node `C` menjadi elemen pertama.
     * Jika antrean sudah ada isinya dan status pasien `Normal`, pointer `curr` menelusuri child list dari `firstPasien` sampai elemen terakhir (`while (curr->next != nullptr) curr = curr->next;`), lalu menyambungkan `curr->next = C;`. Sehingga pasien baru masuk di **ujung belakang antrean (FIFO)**.
   * **Khusus Prioritas `Darurat` (Insert First)**:
     * Node `C` langsung disisipkan di depan (`C->next = parent->firstPasien; parent->firstPasien = C;`) agar pasien gawat darurat ditangani lebih dulu.
4. **Operasi Child Lainnya**:
   * **`deleteChild(parent, idPasien)`**: mencari target sambil melacak pointer `prev`. Jika target di awal list, `parent->firstPasien = curr->next`; jika di tengah/akhir, `prev->next = curr->next`; lalu `delete curr`.
   * **`findChild(parent, idPasien)`**: traversal linear dari `firstPasien` sampai ketemu ID yang cocok atau `nullptr`.
   * **`printChild(parent)`**: menampilkan header dokter, rasio kuota (`countChild/kuotaMaks`), dan tabel seluruh pasiennya.

> **Contoh Kalimat Presentasi:**
> *"Untuk operasi child di `insertChild`, pertama kami validasi dulu apakah dokter valid, ID pasien belum duplikat, dan kuota dokter masih cukup. Setelah itu, secara default untuk pasien Normal kami pakai konsep **insert last child**: pointer `curr` jalan dari `firstPasien` sampai node terakhir yang `next`-nya `nullptr`, lalu menyambungkan node baru di paling belakang. Khusus pasien berstatus `Darurat`, node langsung disisipkan di depan (`insert first`) supaya langsung diprioritaskan."*

---

### Bagian 4 — Contoh Pengujian (Live Demo & Verifikasi)

Saat program dijalankan (`.\Tubes\Code\run_rumahsakit.exe`), langsung muncul data awal **4 Dokter & 8 Pasien**. Urutan skenario demo yang paling rapi untuk ditunjukkan ke dosen:

| Urutan | Menu | Input Contoh | Hasil yang Ditunjukkan ke Dosen |
| :-: | :-: | :--- | :--- |
| 1 | **`1`** | *(langsung enter)* | Tampil struktur awal lengkap (`printAll`): 4 dokter (`DR-01` s.d. `DR-04`) beserta 8 pasiennya. |
| 2 | **`3`** | `DR-05`, `dr. Agus Pratama, Sp.PD`, `Penyakit Dalam`, kuota `4` | Menunjukkan `insertParent()` berhasil menambah dokter baru di akhir parent list. |
| 3 | **`6`** | Tujuan `DR-01`, ID `PS-09`, `Rizal Hakim`, `63`, `Sesak napas berat`, Prioritas `1` (Darurat) | Menunjukkan `insertChild()` prioritas darurat masuk paling depan di `DR-01` (cek lewat menu **`5`** input `DR-01`, kuota jadi `3/4`). |
| 4 | **`6`** | Tujuan `DR-04`, ID `PS-10`, `Bima`, `25`, `Demam`, Prioritas `2` (Normal) | Menunjukkan **operasi child last**: `PS-10` masuk di baris paling akhir antrean `DR-04` (setelah `PS-07` dan `PS-08`). |
| 5 | **`8`** | `PS-05` | Menunjukkan `findPasienGlobal()` menemukan Joko Susilo beserta dokternya (`DR-03`). |
| 6 | **`9`** | Asal `DR-04`, Tujuan `DR-05`, Pasien `PS-08` | Menunjukkan `transferPasien()` memindahkan node `PS-08` dari `DR-04` ke `DR-05` tanpa buat node baru. |
| 7 | **`10`** & **`11`** | *(langsung enter)* | Menampilkan daftar pasien darurat & statistik rumah sakit (total dokter, total pasien, dokter tersibuk/terluang). |
| 8 | **`7`** | Dokter `DR-01`, Pasien `PS-02` | Menunjukkan `deleteChild()` menghapus `PS-02` dari antrean `DR-01`. |
| 9 | **`4`** | `DR-04` | Menunjukkan `deleteParent()` menghapus `DR-04` beserta sisa pasiennya dengan aman, lalu verifikasi ulang lewat menu **`1`**. |

*(Tips: Karena ada prompt `Kembali ke menu utama? (y/n):`, jawab `y` untuk lanjut ke skenario berikutnya, atau `n` jika ingin langsung keluar.)*

---

## Pembagian Bicara Kelompok (Opsional)
* **Anggota 1 (Hafiz)**: Jelaskan **Bagian 1** (Diagram Skema, Arsitektur Struct `ElmDokter` & `ElmPasien`, serta struktur file modular).
* **Anggota 2 (Alghifari)**: Jelaskan **Bagian 2** (Perencanaan MLL, operasi wajib Parent & Child, serta aturan kuota & dealokasi memori).
* **Anggota 3 (Satria)**: Jelaskan **Bagian 3** (Detail kode `insertChild` — insert last untuk Normal vs insert first untuk Darurat, `deleteChild`, dan `transferPasien`).
* **Anggota 4 (Eko)**: Jalankan **Bagian 4** (Live demo skenario pengujian dari menu 1 sampai selesai sambil membacakan hasilnya).

---

## Antisipasi Pertanyaan Dosen

1. ***"Kenapa `transferPasien` tidak pakai `createChild` + `deleteChild` saja?"***
   * Karena dengan memutus pointer dari child list dokter asal lalu menyambungkannya ke dokter tujuan, kita memindahkan node yang sama di memori secara langsung tanpa overhead alokasi/dealokasi ulang.
2. ***"Apa yang terjadi kalau dokter yang masih punya pasien dihapus?"***
   * Di `deleteParent()`, sebelum node dokter di-`delete`, program menjalankan loop `while (pChild != nullptr)` untuk menghapus seluruh node pasien milik dokter tersebut lebih dulu sehingga tidak terjadi *memory leak*.
3. ***"Bagaimana cara memastikan pasien darurat selalu di depan, tapi pasien normal tetap di belakang (child last)?"***
   * Di `insertChild()`, jika `prioritas == "Darurat"` atau list kosong, node masuk lewat depan (`firstPasien`). Jika `Normal`, pointer `curr` menelusuri child list hingga `curr->next == nullptr` lalu menyambungkan node baru di ujung belakang.
