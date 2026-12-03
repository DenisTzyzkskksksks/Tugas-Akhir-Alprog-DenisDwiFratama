#include <stdio.h>
#include <string.h>

struct Obat {
    char nama[50];
    char kategori[15];
    int stok;
    int tglExp;
    int blnExp;
    int thnExp;
};

void isiDataContoh(struct Obat data[], int *jumlah);
int hitungTotalHari(int tgl, int bln, int thn);
int validasiTanggal(int tgl, int bln, int thn);
void tampilkanObat(struct Obat data[], int jumlah, int tglSkrg, int blnSkrg, int thnSkrg);
void tambahObat(struct Obat data[], int *jumlah);
void urutkanObat(struct Obat data[], int jumlah);
void cariObat(struct Obat data[], int jumlah, int tglSkrg, int blnSkrg, int thnSkrg);

int main() {
    struct Obat daftarObat[20];
    int jumlahData = 0;
    int tglHariIni = 0, blnHariIni = 0, thnHariIni = 0;
    int pilihan = 0;
    int tanggalValid = 0;

    isiDataContoh(daftarObat, &jumlahData);

    printf("==================================================\n");
    printf("   PELACAK STOK OBAT & KEDALUWARSA ANAK KOS\n");
    printf("==================================================\n");

    
    while (tanggalValid == 0) {
        printf("Masukkan tanggal hari ini (DD MM YYYY): ");
        if (scanf("%d %d %d", &tglHariIni, &blnHariIni, &thnHariIni) != 3) {
            printf("[!] Format harus angka (contoh: 27 11 2026).\n");
            while (getchar() != '\n');
        } else if (validasiTanggal(tglHariIni, blnHariIni, thnHariIni) == 0) {
            printf("[!] Tanggal tidak valid. Periksa hari (1-31), bulan (1-12), dan tahun.\n");
            while (getchar() != '\n');
        } else {
            while (getchar() != '\n');
            tanggalValid = 1;
        }
    }

    while (pilihan != 5) {
        printf("\n--- MENU UTAMA ---\n");
        printf("1. Tampilkan Semua Obat & Rekap Status\n");
        printf("2. Tambah Data Obat Baru\n");
        printf("3. Urutkan Obat (Kedaluwarsa Terdekat)\n");
        printf("4. Cari Obat Berdasarkan Nama\n");
        printf("5. Keluar Program\n");
        printf("Pilih menu (1-5): ");

        if (scanf("%d", &pilihan) != 1) {
            printf("[!] Input harus berupa angka 1 sampai 5.\n");
            while (getchar() != '\n');
            pilihan = 0;
            continue;
        }
        while (getchar() != '\n');

        if (pilihan == 1) {
            tampilkanObat(daftarObat, jumlahData, tglHariIni, blnHariIni, thnHariIni);
        } else if (pilihan == 2) {
            tambahObat(daftarObat, &jumlahData);
        } else if (pilihan == 3) {
            urutkanObat(daftarObat, jumlahData);
        } else if (pilihan == 4) {
            cariObat(daftarObat, jumlahData, tglHariIni, blnHariIni, thnHariIni);
        } else if (pilihan == 5) {
            printf("Program selesai. Jaga kesehatan!\n");
        } else {
            printf("[!] Pilihan tidak valid. Silakan pilih angka 1 sampai 5.\n");
        }
    }

    return 0;
}


void isiDataContoh(struct Obat data[], int *jumlah) {
    strcpy(data[0].nama, "Paracetamol");
    strcpy(data[0].kategori, "Tablet");
    data[0].stok = 10;
    data[0].tglExp = 15; data[0].blnExp = 5; data[0].thnExp = 2027;

    strcpy(data[1].nama, "OBH_Combi");
    strcpy(data[1].kategori, "Sirup");
    data[1].stok = 1;
    data[1].tglExp = 10; data[1].blnExp = 12; data[1].thnExp = 2026;

    strcpy(data[2].nama, "Betadine_Salep");
    strcpy(data[2].kategori, "Salep");
    data[2].stok = 2;
    data[2].tglExp = 1; data[2].blnExp = 11; data[2].thnExp = 2026;

    strcpy(data[3].nama, "Promag");
    strcpy(data[3].kategori, "Tablet");
    data[3].stok = 8;
    data[3].tglExp = 20; data[3].blnExp = 12; data[3].thnExp = 2026;

    strcpy(data[4].nama, "Vitamin_C");
    strcpy(data[4].kategori, "Tablet");
    data[4].stok = 15;
    data[4].tglExp = 30; data[4].blnExp = 8; data[4].thnExp = 2027;

    *jumlah = 5;
}

int hitungTotalHari(int tgl, int bln, int thn) {
    return (thn * 365) + (bln * 30) + tgl;
}

int validasiTanggal(int tgl, int bln, int thn) {
    if (thn < 2000 || thn > 2100) {
        return 0;
    }
    if (bln < 1 || bln > 12) {
        return 0;
    }
    if (tgl < 1 || tgl > 31) {
        return 0;
    }
    if (bln == 2 && tgl > 29) {
        return 0;
    }
    if ((bln == 4 || bln == 6 || bln == 9 || bln == 11) && tgl > 30) {
        return 0;
    }
    return 1;
}

void tampilkanObat(struct Obat data[], int jumlah, int tglSkrg, int blnSkrg, int thnSkrg) {
    int i = 0;
    int hariSkrg = hitungTotalHari(tglSkrg, blnSkrg, thnSkrg);
    int aman = 0, hampir = 0, exp = 0;

    if (jumlah == 0) {
        printf("\n[!] Data obat masih kosong.\n");
        return;
    }

    printf("\n--------------------------------------------------------------------------------\n");
    printf("No | Nama Obat         | Kategori | Stok | Tgl Exp    | Sisa Hari | Status\n");
    printf("--------------------------------------------------------------------------------\n");

    while (i < jumlah) {
        int hariExp = hitungTotalHari(data[i].tglExp, data[i].blnExp, data[i].thnExp);
        int sisa = hariExp - hariSkrg;
        char status[25];

        if (sisa <= 0) {
            strcpy(status, "Kedaluwarsa");
            exp++;
        } else if (sisa <= 29) {
            strcpy(status, "Hampir Kedaluwarsa");
            hampir++;
        } else {
            strcpy(status, "Aman");
            aman++;
        }

        printf("%-2d | %-17s | %-8s | %-4d | %02d-%02d-%04d | %-9d | %s\n",
               i + 1, data[i].nama, data[i].kategori, data[i].stok,
               data[i].tglExp, data[i].blnExp, data[i].thnExp, sisa, status);
        i++;
    }

    printf("--------------------------------------------------------------------------------\n");
    printf("Rekap Status -> Aman: %d | Hampir Kedaluwarsa: %d | Kedaluwarsa: %d\n", aman, hampir, exp);
}

void tambahObat(struct Obat data[], int *jumlah) {
    int pilihKat = 0;
    int stokInput = -1;
    int tgl = 0, bln = 0, thn = 0;

    if (*jumlah >= 20) {
        printf("\n[!] Kapasitas kotak obat penuh (maksimal 20 data).\n");
        return;
    }

    printf("\n--- TAMBAH DATA OBAT ---\n");
    printf("Nama obat (gunakan _ untuk spasi): ");
    scanf("%49s", data[*jumlah].nama);
    while (getchar() != '\n');

    while (pilihKat < 1 || pilihKat > 3) {
        printf("Pilih kategori (1. Tablet | 2. Sirup | 3. Salep): ");
        if (scanf("%d", &pilihKat) != 1) {
            printf("[!] Masukkan angka 1, 2, atau 3.\n");
            while (getchar() != '\n');
            pilihKat = 0;
        } else if (pilihKat == 1) {
            strcpy(data[*jumlah].kategori, "Tablet");
            while (getchar() != '\n');
        } else if (pilihKat == 2) {
            strcpy(data[*jumlah].kategori, "Sirup");
            while (getchar() != '\n');
        } else if (pilihKat == 3) {
            strcpy(data[*jumlah].kategori, "Salep");
            while (getchar() != '\n');
        } else {
            printf("[!] Pilihan kategori tidak valid.\n");
            while (getchar() != '\n');
        }
    }

    while (stokInput < 0) {
        printf("Jumlah stok (>= 0): ");
        if (scanf("%d", &stokInput) != 1) {
            printf("[!] Stok harus berupa angka.\n");
            while (getchar() != '\n');
            stokInput = -1;
        } else if (stokInput < 0) {
            printf("[!] Stok tidak boleh negatif.\n");
            while (getchar() != '\n');
        } else {
            while (getchar() != '\n');
        }
    }
    data[*jumlah].stok = stokInput;

    while (validasiTanggal(tgl, bln, thn) == 0) {
        printf("Tanggal kedaluwarsa (DD MM YYYY): ");
        if (scanf("%d %d %d", &tgl, &bln, &thn) != 3) {
            printf("[!] Format tanggal harus angka (contoh: 15 08 2027).\n");
            while (getchar() != '\n');
            tgl = 0; bln = 0; thn = 0;
        } else if (validasiTanggal(tgl, bln, thn) == 0) {
            printf("[!] Tanggal kedaluwarsa tidak valid.\n");
            while (getchar() != '\n');
        } else {
            while (getchar() != '\n');
        }
    }
    data[*jumlah].tglExp = tgl;
    data[*jumlah].blnExp = bln;
    data[*jumlah].thnExp = thn;

    (*jumlah)++;
    printf("[v] Data obat berhasil ditambahkan!\n");
}

void urutkanObat(struct Obat data[], int jumlah) {
    int i = 0;
    int j, indeksMin;
    struct Obat temp;

    if (jumlah < 2) {
        printf("\n[!] Data terlalu sedikit untuk diurutkan.\n");
        return;
    }

    while (i < jumlah - 1) {
        indeksMin = i;
        j = i + 1;
        while (j < jumlah) {
            int hariJ = hitungTotalHari(data[j].tglExp, data[j].blnExp, data[j].thnExp);
            int hariMin = hitungTotalHari(data[indeksMin].tglExp, data[indeksMin].blnExp, data[indeksMin].thnExp);
            if (hariJ < hariMin) {
                indeksMin = j;
            }
            j++;
        }

        if (indeksMin != i) {
            temp = data[i];
            data[i] = data[indeksMin];
            data[indeksMin] = temp;
        }
        i++;
    }

    printf("\n[v] Daftar obat berhasil diurutkan dari kedaluwarsa paling dekat!\n");
    printf("    Silakan pilih Menu 1 untuk melihat urutan terbaru.\n");
}

void cariObat(struct Obat data[], int jumlah, int tglSkrg, int blnSkrg, int thnSkrg) {
    char cariNama[50];
    int i = 0;
    int ditemukan = 0;
    int hariSkrg = hitungTotalHari(tglSkrg, blnSkrg, thnSkrg);

    if (jumlah == 0) {
        printf("\n[!] Data obat masih kosong.\n");
        return;
    }

    printf("\n--- CARI DATA OBAT ---\n");
    printf("Masukkan nama obat yang dicari: ");
    scanf("%49s", cariNama);
    while (getchar() != '\n');

    while (i < jumlah) {
        if (strcmp(data[i].nama, cariNama) == 0) {
            int hariExp = hitungTotalHari(data[i].tglExp, data[i].blnExp, data[i].thnExp);
            int sisa = hariExp - hariSkrg;
            char status[25];

            if (sisa <= 0) {
                strcpy(status, "Kedaluwarsa");
            } else if (sisa <= 29) {
                strcpy(status, "Hampir Kedaluwarsa");
            } else {
                strcpy(status, "Aman");
            }

            printf("\n[v] Obat Ditemukan:\n");
            printf("    Nama     : %s\n", data[i].nama);
            printf("    Kategori : %s\n", data[i].kategori);
            printf("    Stok     : %d\n", data[i].stok);
            printf("    Tgl Exp  : %02d-%02d-%04d\n", data[i].tglExp, data[i].blnExp, data[i].thnExp);
            printf("    Status   : %s (sisa %d hari)\n", status, sisa);
            ditemukan = 1;
        }
        i++;
    }

    if (ditemukan == 0) {
        printf("\n[!] Obat dengan nama '%s' tidak ditemukan di dalam kotak obat.\n", cariNama);
    }
}