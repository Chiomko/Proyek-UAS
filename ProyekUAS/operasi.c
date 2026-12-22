#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "RoboPark.h"

static const char *NAMA1 = "Fachjri Gibran";
static const char *NIM1  = "261131005";
static const char *NAMA2 = "Muhammad Ricwan";
static const char *NIM2  = "261131011";

void baca_plat(char hasil[], int ukuran) {
    char temp[100];
    while (1) {
        printf("Plat nomor (contoh DD1234AB, 0 = batal): ");
        if (fgets(temp, sizeof(temp), stdin) == NULL) {
            hasil[0] = '\0';
            return;
        }
        temp[strcspn(temp, "\n")] = '\0';

        if (strcmp(temp, "0") == 0) {
            hasil[0] = '\0';
            return;
        }

        int idx = 0;
        for (int i = 0; temp[i] != '\0' && idx < ukuran - 1; i++) {
            if (!isspace((unsigned char)temp[i])) {
                hasil[idx++] = (char)toupper((unsigned char)temp[i]);
            }
        }
        hasil[idx] = '\0';

        if (strlen(hasil) >= 2) {
            return;
        }
        printf("  [!] Plat terlalu pendek. Coba lagi.\n");
    }
}

int baca_angka(const char pesan[], int min, int max) {
    int nilai;
    while (1) {
        printf("%s", pesan);
        if (scanf("%d", &nilai) == 1 && nilai >= min && nilai <= max) {
            while (getchar() != '\n');
            return nilai;
        }
        printf("  [!] Masukkan angka %d - %d.\n", min, max);
        while (getchar() != '\n');
    }
}

void kendaraan_masuk(char denah[BARIS][KOLOM], Kendaraan data[BARIS][KOLOM], Rekap *rekap) {
    int b, k;
    if (!cari_slot_kosong(denah, &b, &k)) {
        printf("  [!] Parkiran penuh.\n");
        return;
    }

    char plat[20];
    baca_plat(plat, sizeof(plat));
    if (plat[0] == '\0') {
        printf("  Dibatalkan.\n");
        return;
    }

    int b_ada, k_ada;
    if (cari_kendaraan(denah, data, plat, &b_ada, &k_ada)) {
        printf("  [!] Kendaraan %s sudah ada di slot %c%d.\n", plat, 'A' + b_ada, k_ada + 1);
        return;
    }

    int jenis = baca_angka("Jenis kendaraan (1 = Motor, 2 = Mobil): ", 1, 2);
    int jam = baca_angka("Jam masuk (0-23): ", 0, 23);

    rekap->noKarcis++;
    rekap->masuk++;

    strcpy(data[b][k].plat, plat);
    data[b][k].jenis = jenis;
    data[b][k].jamMasuk = jam;
    data[b][k].noKarcis = rekap->noKarcis;
    denah[b][k] = 'X';

    cetak_karcis(data[b][k], b, k);
    printf(">> Silakan parkir di slot %c%d.\n", 'A' + b, k + 1);
    tampilkan_denah(denah);
}

void kendaraan_keluar(char denah[BARIS][KOLOM], Kendaraan data[BARIS][KOLOM], Rekap *rekap) {
    char plat[20];
    baca_plat(plat, sizeof(plat));
    if (plat[0] == '\0') {
        printf("  Dibatalkan.\n");
        return;
    }

    int b, k;
    if (!cari_kendaraan(denah, data, plat, &b, &k)) {
        printf("  [!] Kendaraan %s tidak ditemukan.\n", plat);
        return;
    }

    Kendaraan v = data[b][k];
    int jam_keluar = baca_angka("Jam keluar (0-23): ", v.jamMasuk, 23);
    int tarif = hitung_tarif_parkir(v.jamMasuk, jam_keluar, v.jenis);
    printf("Tarif parkir: Rp %d\n", tarif);

    int uang;
    do {
        uang = baca_angka("Uang dibayar (Rp): ", 0, 1000000);
        if (uang < tarif) {
            printf("  [!] Uang kurang Rp %d.\n", tarif - uang);
        }
    } while (uang < tarif);

    cetak_struk(v, b, k, jam_keluar, tarif, uang);

    denah[b][k] = ' ';
    strcpy(data[b][k].plat, "");
    rekap->keluar++;
    rekap->pendapatan += tarif;

    tampilkan_denah(denah);
}

void lacak_kendaraan(char denah[BARIS][KOLOM], Kendaraan data[BARIS][KOLOM]) {
    char plat[20];
    baca_plat(plat, sizeof(plat));
    if (plat[0] == '\0') return;

    int b, k;
    if (cari_kendaraan(denah, data, plat, &b, &k)) {
        printf("  Kendaraan %s ada di slot %c%d (%s, masuk %02d:00).\n",
               plat, 'A' + b, k + 1, nama_jenis_kendaraan(data[b][k].jenis), data[b][k].jamMasuk);
    } else {
        printf("  [!] Kendaraan %s tidak ditemukan.\n", plat);
    }
}

void profil_pembuat(void) {
    printf("\n=============== PROFIL PEMBUAT ===============\n");
    printf("1. %s - %s\n", NAMA1, NIM1);
    printf("2. %s - %s\n", NAMA2, NIM2);
    printf("Prodi  : Teknik Robotika dan Kecerdasan Buatan\n");
    printf("Kampus : Institut Teknologi B.J. Habibie\n");
    printf("Matkul : Dasar Pemrograman\n");
    printf("==============================================\n");
}

void tampilkan_menu(void) {
    printf("\n===== ROBOPARK: MESIN PARKIR OTOMATIS =====\n");
    printf("1. Kendaraan Masuk\n");
    printf("2. Kendaraan Keluar\n");
    printf("3. Lihat Denah Parkir\n");
    printf("4. Cari Kendaraan\n");
    printf("5. Laporan Harian\n");
    printf("6. Profil Pembuat\n");
    printf("0. Keluar\n");
}