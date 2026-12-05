# Panduan Pasang & Jalankan Project di Lokal (Semua IDE)

Panduan ini dibuat supaya semua anggota kelompok bisa langsung clone dan menjalankan program **Sistem Manajemen Rumah Sakit (Multi Linked List C++)** di laptop dan IDE masing-masing tanpa ribet.

---

## Langkah 1: Ambil Source Code dari GitHub

Pilih salah satu cara di bawah ini:

### Cara A — Menggunakan Git (Disarankan)
Buka Terminal / PowerShell / Git Bash di folder tujuan, lalu jalankan:

```bash
git clone https://github.com/SatriaBaktiWijaya/tubes-struktur-data-rumah-sakit.git
cd tubes-struktur-data-rumah-sakit
```

Kalau nanti ada update terbaru dari kelompok, cukup jalankan di dalam folder project:
```bash
git pull origin main
```

### Cara B — Download ZIP (Tanpa Git)
1. Buka halaman repositori GitHub di browser.
2. Klik tombol hijau **`<> Code`** -> pilih **`Download ZIP`**.
3. Ekstrak file ZIP ke folder mana saja (misal `D:\StrukturData\tubes-rumahsakit`).

---

## Langkah 2: Jalankan Sesuai IDE Masing-Masing

---

### 1. Code::Blocks (Paling Gampang — Tinggal Klik)

Project ini sudah menyertakan file `.cbp` resmi Code::Blocks.

1. Pastikan sudah install **Code::Blocks versi MinGW** (`codeblocks-xx.xxmingw-setup.exe`).
2. Masuk ke folder `Code/`.
3. Klik dua kali file **`Tubes_RumahSakit.cbp`** (atau buka Code::Blocks -> `File` -> `Open...` -> pilih `Code/Tubes_RumahSakit.cbp`).
4. Pastikan di panel kiri (**Management -> Projects**) muncul:
   * `Sources`: `main.cpp`, `mll.cpp`
   * `Headers`: `mll.h`
5. Tekan tombol **`F9`** (atau klik ikon **Build and Run** di toolbar atas).

> **Jika muncul error *"Can't find compiler executable"* di Code::Blocks:**
> Masuk ke `Settings` -> `Compiler...` -> tab `Toolchain executables` -> klik **`Auto-detect`** -> `OK`.

---

### 2. Visual Studio Code (VS Code)

#### Prasyarat: Pastikan `g++` sudah terpasang
Buka terminal di VS Code (`Ctrl + ~`), lalu cek:
```bash
g++ --version
```
* Jika keluar versi GCC/MinGW -> lanjut ke langkah di bawah.
* Jika belum ada di Windows:
  * **Jika sudah install Code::Blocks MinGW**: tambahkan `C:\Program Files\CodeBlocks\MinGW\bin` ke **Environment Variables -> Path**, lalu restart VS Code.
  * **Jika belum punya MinGW**: install lewat [WinLibs](https://winlibs.com/) atau `winget install -e --id BrechtSanders.WinLibs.POSIX.UCRT`, lalu restart VS Code.
* Di macOS: jalankan `xcode-select --install`.
* Di Ubuntu/Debian Linux: jalankan `sudo apt update && sudo apt install g++`.

#### Cara Menjalankan di VS Code
1. Buka VS Code -> `File` -> `Open Folder...` -> pilih folder root repo (`tubes-struktur-data-rumah-sakit`).
2. **Cara Cepat (Terminal VS Code)** — tekan `` Ctrl + ` `` lalu jalankan:
   * **Windows (PowerShell / CMD):**
     ```powershell
     g++ -Wall -std=c++11 -static -static-libgcc -static-libstdc++ Code/main.cpp Code/mll.cpp -o Code/run_rumahsakit.exe
     .\Code\run_rumahsakit.exe
     ```
   * **macOS / Linux:**
     ```bash
     g++ -Wall -std=c++11 Code/main.cpp Code/mll.cpp -o Code/run_rumahsakit
     ./Code/run_rumahsakit
     ```
3. **Cara Shortcut Build (Windows)**:
   * Repo ini sudah punya file `.vscode/tasks.json`.
   * Cukup tekan **`Ctrl + Shift + B`** untuk compile otomatis, lalu jalankan `.\Code\run_rumahsakit.exe` di terminal.

> **Penting:** Jangan klik tombol *Run Code* (Code Runner) di pojok kanan atas hanya pada `main.cpp`, karena itu hanya mengompilasi `main.cpp` tanpa `mll.cpp` dan akan memicu error `undefined reference`. Selalu kompilasi `main.cpp` dan `mll.cpp` bersamaan.

---

### 3. Dev-C++ (Embarcadero / Orwell)

1. Buka **Dev-C++**.
2. Klik `File` -> `New` -> `Project...` -> pilih **Console Application** -> pilih bahasa **C++** -> beri nama `Tubes_RumahSakit` -> simpan di dalam folder `Code/`.
3. Hapus file `main.cpp` bawaan kosong dari daftar project (klik kanan -> `Remove file`, jangan hapus file asli kita).
4. Klik kanan nama project di panel kiri -> **`Add to Project`** -> pilih ketiga file sekaligus:
   * `Code/main.cpp`
   * `Code/mll.cpp`
   * `Code/mll.h`
5. Pastikan standar C++11 aktif: `Project` -> `Project Options` -> tab `Compiler` -> `Code Generation` -> `Language standard (-std)` -> pilih **`ISO C++11`**.
6. Tekan **`F11`** (**Compile & Run**).

---

### 4. CLion / Terminal Murni (Windows, macOS, Linux)

Jika memakai terminal biasa tanpa IDE atau memakai terminal bawaan CLion:

```bash
# 1. Masuk ke folder Code
cd Code

# 2. Compile semua file .cpp
g++ -Wall -std=c++11 main.cpp mll.cpp -o run_rumahsakit

# 3. Jalankan
# Windows:
.\run_rumahsakit.exe
# macOS / Linux:
./run_rumahsakit
```

---

### 5. OnlineGDB (Alternatif Cepat Tanpa Install Compiler)

Kalau sedang pinjam laptop atau belum sempat install compiler:
1. Buka [https://www.onlinegdb.com/online_c++_compiler](https://www.onlinegdb.com/online_c++_compiler).
2. Hapus isi `main.cpp` bawaan, lalu copy-paste isi `Code/main.cpp`.
3. Klik ikon **`New File`** (kiri atas editor) -> buat file **`mll.h`**, paste isi `Code/mll.h`.
4. Klik **`New File`** lagi -> buat file **`mll.cpp`**, paste isi `Code/mll.cpp`.
5. Pastikan dropdown bahasa di kanan atas adalah **C++17** atau **C++11**, lalu klik **Run (`F9`)**.

---

## Troubleshooting (Jika Muncul Error)

| Error yang Muncul | Penyebab | Solusi |
| :--- | :--- | :--- |
| `undefined reference to 'createList(...)'` / `'insertParent(...)'` | Hanya compile `main.cpp`, lupa menyertakan `mll.cpp` | Pastikan kedua file dikompilasi bareng: `g++ -std=c++11 Code/main.cpp Code/mll.cpp -o run` |
| `'g++' is not recognized as an internal or external command` | Compiler MinGW belum terpasang atau belum masuk `PATH` | Install MinGW / Code::Blocks MinGW, lalu masukkan folder `bin` ke Environment Variables `PATH` |
| `The code execution cannot proceed because libstdc++-6.dll was not found` | Konflik versi MinGW DLL di Windows | Tambahkan flag `-static -static-libgcc -static-libstdc++` saat compile dengan `g++` |
| `'nullptr' was not declared in this scope` | Compiler memakai mode C++98 lama | Tambahkan flag `-std=c++11` (atau pilih ISO C++11 di pengaturan compiler IDE) |

---

## Skenario Singkat untuk Coba Saat Demo

Begitu program jalan, sudah langsung terisi **4 Dokter (`DR-01` s.d. `DR-04`)** dan **8 Pasien (`PS-01` s.d. `PS-08`)**. Kamu bisa langsung tes urutan ini:
1. Pilih **`1`** -> Lihat seluruh dokter dan pasien (`printAll`).
2. Pilih **`3`** -> Tambah dokter baru (misal `DR-05`).
3. Pilih **`6`** -> Tambah pasien baru ke `DR-01` dengan prioritas **`1` (Darurat)** -> cek menu **`5`** (`DR-01`) untuk melihat pasien darurat otomatis naik ke urutan paling depan.
4. Pilih **`9`** -> Rujuk pasien `PS-08` dari `DR-04` ke `DR-05`.
5. Pilih **`10`** & **`11`** -> Lihat filter pasien darurat & statistik beban rumah sakit.
6. Pilih **`4`** -> Hapus dokter `DR-04` (sisa pasien di bawahnya ikut terhapus aman).
