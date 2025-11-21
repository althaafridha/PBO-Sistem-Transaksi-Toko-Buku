# PBO-Sistem-Perpustakaan
**Studi Kasus 1:** Sistem Perpustakaan Multi-Tipe dengan Pembelian & Peminjaman  
**Mata Kuliah:** SIR201 – Pemrograman Berorientasi Objek (PBO)  
**Program Studi:** Teknik Robotika & Kecerdasan Buatan – Universitas Airlangga  

---

## Video Penjelasan Project  
Video penjelasan terkait alur program, desain kelas, exception handling, RAII Logger, dan cara kerja sistem:  
https://drive.google.com/file/d/17VT5JJUKo3xwqbBv0dgfO1iKz5hA8BBW/view?usp=sharing

---

## Repository Project  
https://github.com/althaafridha/PBO-Sistem-Transaksi-Toko-Buku/

---

# Cara Compile & Menjalankan Program

## Windows
```sh
g++ study_case_1.cpp -o perpustakaan.exe
perpustakaan.exe
```

## Linux / macOS
```sh
sudo apt install g++
g++ study_case_1.cpp -o perpustakaan
./perpustakaan
```

---

# Dependensi
Program hanya memakai standard library C++:

| Library           | Fungsi Teknis di Program  |
| ----------------- | ---------------------------------------------------------------------------------------------------------------------------------- |
| **`<iostream>`**  | Digunakan untuk operasi input/output ke console, seperti `cout`, `cin`, dan `getline()` pada CLI.                                                  |
| **`<vector>`**    | Menyimpan kumpulan data **catalogue** (list Item) dan **members** dalam bentuk struktur dinamis yang bisa bertambah/kekurangan elemen.             |
| **`<memory>`**    | Memungkinkan penggunaan `std::unique_ptr<Item>` untuk menangani **polymorphism** dan **automatic memory management** secara aman tanpa `delete`.   |
| **`<fstream>`**   | Digunakan untuk operasi file: membuka, menulis, dan membaca file **CSV** (`catalogue.csv`) serta file **log** (`log.txt`) dalam RAII Logger.       |
| **`<sstream>`**   | Memungkinkan parsing teks menggunakan `std::stringstream`, khususnya memisahkan data CSV berdasarkan delimiter koma.                               |
| **`<exception>`** | Dipakai sebagai dasar pembuatan **custom exception** (`StoreException`, `OutOfStock`, dsb.), dan menyediakan interface `what()` untuk pesan error. |
| **`<limits>`**    | Digunakan untuk `numeric_limits<streamsize>::max()` agar membersihkan buffer input (`cin.ignore()`) dan mencegah infinite-loop saat input invalid. |


---


# Pembagian Peran Anggota

| Anggota | NIM | Peran | Tugas |
|--------|-----|--------|--------|
| Aulia Rizky Arief Wicaksono | 163241025 | Arsitek dan Item classes | Mendesain hierarki Item → Book/EBook/AudioBook, menentukan atribut & fungsi, serta implementasi polymorphism. |
| Muhammad Iqbal Alfaqih | 163241051 | Member dan transaksi logic | Mengembangkan custom exception, membuat aturan pembelian/peminjaman, serta implementasi error handling. |
| Khanza Audriec Alva Javier | 163241053 | Catalog manager dan persistence | Mengimplementasikan Save/Load CSV, parsing data, serta manajemen vector catalogue & member. |
| Althaaf Ridha M. Zaydaan Batubara | 163241054 | CLI, exception handling, Testing dan dokumentasi | Membuat menu CLI, input judul dengan spasi, RAII Logger, integrasi semua modul, dan menyusun README. |

---
