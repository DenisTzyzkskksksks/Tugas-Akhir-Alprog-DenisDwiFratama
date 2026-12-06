# Sistem Pelacak Stok Obat Pribadi dan Status Kedaluwarsa Berbasis Terminal

**Tugas Akhir Individu — Mata Kuliah Algoritma dan Pemrograman C**  
* **Nama:** Denis Dwi Fratama  
* **Program Studi:** Mekatronika dan Kecerdasan Buatan  
* **Institusi:** Universitas Pendidikan Indonesia (UPI) Kampus Purwakarta  

---

## Deskripsi Program

Program ini merupakan aplikasi antarmuka baris perintah (*Command-Line Interface* / CLI) yang ditulis dalam bahasa C untuk membantu mahasiswa kos mengelola persediaan obat pribadi di kotak penyimpanan. Pengguna dapat memantau jumlah stok, memeriksa sisa masa simpan berdasarkan tanggal pemeriksaan, mengurutkan obat dari tanggal kedaluwarsa terdekat, serta mencari ketersediaan obat tertentu berdasarkan nama.

### Fitur Utama
1. **Tampilan Daftar & Rekap Status Kedaluwarsa:** Menghitung selisih hari antara tanggal kedaluwarsa obat dengan tanggal pemeriksaan, lalu mengelompokkannya menjadi tiga status:
   * **Aman:** Sisa masa simpan $\ge 30$ hari.
   * **Hampir Kedaluwarsa:** Sisa masa simpan $1\text{–}29$ hari.
   * **Kedaluwarsa:** Sisa masa simpan $\le 0$ hari.
2. **Tambah Data Obat Baru:** Menambahkan catatan obat baru (maksimal 20 item) lengkap dengan pilihan kategori (*Tablet*, *Sirup*, atau *Salep*), jumlah stok, dan validasi tanggal.
3. **Pengurutan Kedaluwarsa Terdekat (*Selection Sort*):** Mengurutkan seluruh daftar obat secara manual dari tanggal kedaluwarsa yang paling dekat menuju paling jauh.
4. **Pencarian Nama Obat (*Sequential Search*):** Menelusuri larik data secara berurutan berdasarkan nama obat untuk menampilkan rincian stok dan status kedaluwarsanya.

---

## Struktur Folder Repositori

```text
.
├── README.md
├── src/
│   └── main.c
└── docs/
    ├── usulan-masalah.pdf
    ├── rancangan.pdf
    ├── pengujian.pdf
    ├── catatan-proses.pdf
    ├── penggunaan-ai.pdf
    └── laporan.pdf
```

---

## Pemetaan Lokasi Fungsi dan Algoritma (`src/main.c`)

Seluruh kode sumber program berada pada berkas `src/main.c` tanpa menggunakan makro `#define`, dengan pembagian blok kode sebagai berikut:

| Komponen / Fungsi | Lokasi Baris (`src/main.c`) | Keterangan |
| :--- | :---: | :--- |
| `struct Obat` | Baris 4 – 11 | Struktur data untuk menyimpan nama, kategori, stok, dan tanggal kedaluwarsa obat. |
| `main()` | Baris 22 – 82 | Alur menu utama berbasis perulangan `while` dan validasi tanggal pemeriksaan. |
| `isiDataContoh()` | Baris 85 – 110 | Mengisi 5 data obat simulasi awal ke dalam array `daftarObat[20]`. |
| `hitungTotalHari()` | Baris 113 – 115 | Konversi tanggal, bulan, dan tahun menjadi perkiraan total hari. |
| `validasiTanggal()` | Baris 118 – 135 | Validasi kewajaran angka tanggal, bulan, dan tahun. |
| `tampilkanObat()` | Baris 138 – 178 | Menampilkan tabel seluruh obat, sisa hari, status, dan rekapitulasi jumlah per status. |
| `tambahObat()` | Baris 181 – 252 | Menambah data obat baru beserta validasi kapasitas, kategori, stok, dan tanggal. |
| `urutkanObat()` | Baris 255 – 285 | Implementasi algoritma **Selection Sort** berdasarkan tanggal kedaluwarsa terdekat. |
| `cariObat()` | Baris 288 – 335 | Implementasi algoritma **Sequential Search** berdasarkan nama obat menggunakan `strcmp`. |

---

## Cara Kompilasi dan Menjalankan Program

Pastikan *compiler* bahasa C (seperti **GCC / MinGW**) sudah terpasang pada perangkat Anda.

1. **Buka terminal** dan arahkan ke direktori utama repositori ini.
2. **Kompilasi kode sumber** dengan perintah berikut:
   ```bash
   gcc src/main.c -o pelacak_obat
   ```
3. **Jalankan program** hasil kompilasi:
   * **Windows (Command Prompt / PowerShell):**
     ```powershell
     .\pelacak_obat.exe
     ```
   * **Linux / macOS:**
     ```bash
     ./pelacak_obat
     ```
4. Masukkan tanggal pemeriksaan saat ini dengan format tiga angka dipisahkan spasi (contoh: `27 11 2026`), lalu pilih menu `1` hingga `5`.

---

## Video Presentasi

* **Tautan Video Presentasi (Maksimal 3 Menit):** `https://www.instagram.com/reel/DgnEL2Ux10G/?utm_source=ig_web_copy_link&hvrq=MzRlODBiNWFlZA==&avpt=MzRlODBiNWFlZA==`
