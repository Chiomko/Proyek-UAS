#include <stdio.h>
#include "RoboPark.h"

void cetak_karcis(Kendaraan v, int baris, int kolom) {
    char nama_file[140];
    snprintf(nama_file, sizeof(nama_file), "output/karcis/karcis_%03d_%s.txt", v.noKarcis, v.plat);

    printf("\n=====================================\n");
    printf("        KARCIS PARKIR ROBOPARK\n");
    printf("=====================================\n");
    printf("No. Karcis : %03d\n", v.noKarcis);
    printf("Plat Nomor : %s\n", v.plat);
    printf("Kendaraan  : %s\n", nama_jenis_kendaraan(v.jenis));
    printf("Slot       : %c%d\n", 'A' + baris, kolom + 1);
    printf("Jam Masuk  : %02d:00\n", v.jamMasuk);
    printf("=====================================\n");

    FILE *fp = fopen(nama_file, "w");
    if (fp != NULL) {
        fprintf(fp, "=====================================\n");
        fprintf(fp, "        KARCIS PARKIR ROBOPARK\n");
        fprintf(fp, "=====================================\n");
        fprintf(fp, "No. Karcis : %03d\n", v.noKarcis);
        fprintf(fp, "Plat Nomor : %s\n", v.plat);
        fprintf(fp, "Kendaraan  : %s\n", nama_jenis_kendaraan(v.jenis));
        fprintf(fp, "Slot       : %c%d\n", 'A' + baris, kolom + 1);
        fprintf(fp, "Jam Masuk  : %02d:00\n", v.jamMasuk);
        fprintf(fp, "=====================================\n");
        fclose(fp);
        printf("(Tersimpan ke: %s)\n", nama_file);
    } else {
        printf("  [!] Gagal membuka %s. Pastikan folder 'output/karcis' ada.\n", nama_file);
    }
}

void cetak_struk(Kendaraan v, int baris, int kolom, int jam_keluar, int tarif, int uang) {
    char nama_file[140];
    int durasi = hitung_durasi(v.jamMasuk, jam_keluar);
    int kembali = uang - tarif;

    snprintf(nama_file, sizeof(nama_file), "output/struk/struk_%03d_%s.txt", v.noKarcis, v.plat);

    printf("\n=====================================\n");
    printf("         STRUK PARKIR ROBOPARK\n");
    printf("=====================================\n");
    printf("No. Karcis : %03d\n", v.noKarcis);
    printf("Plat Nomor : %s\n", v.plat);
    printf("Kendaraan  : %s\n", nama_jenis_kendaraan(v.jenis));
    printf("Slot       : %c%d\n", 'A' + baris, kolom + 1);
    printf("Jam Masuk  : %02d:00\n", v.jamMasuk);
    printf("Jam Keluar : %02d:00\n", jam_keluar);
    printf("Durasi     : %d jam\n", durasi);
    printf("-------------------------------------\n");
    printf("Tarif Parkir : Rp %d\n", tarif);
    printf("Tunai        : Rp %d\n", uang);
    printf("Kembali      : Rp %d\n", kembali);
    printf("=====================================\n");

    FILE *fp = fopen(nama_file, "w");
    if (fp != NULL) {
        fprintf(fp, "=====================================\n");
        fprintf(fp, "         STRUK PARKIR ROBOPARK\n");
        fprintf(fp, "=====================================\n");
        fprintf(fp, "No. Karcis : %03d\n", v.noKarcis);
        fprintf(fp, "Plat Nomor : %s\n", v.plat);
        fprintf(fp, "Kendaraan  : %s\n", nama_jenis_kendaraan(v.jenis));
        fprintf(fp, "Slot       : %c%d\n", 'A' + baris, kolom + 1);
        fprintf(fp, "Jam Masuk  : %02d:00\n", v.jamMasuk);
        fprintf(fp, "Jam Keluar : %02d:00\n", jam_keluar);
        fprintf(fp, "Durasi     : %d jam\n", durasi);
        fprintf(fp, "-------------------------------------\n");
        fprintf(fp, "Tarif Parkir : Rp %d\n", tarif);
        fprintf(fp, "Tunai        : Rp %d\n", uang);
        fprintf(fp, "Kembali      : Rp %d\n", kembali);
        fprintf(fp, "=====================================\n");
        fclose(fp);
        printf("(Tersimpan ke: %s)\n", nama_file);
    } else {
        printf("  [!] Gagal membuka %s. Pastikan folder 'output/struk' ada.\n", nama_file);
    }
}

void laporan_harian(char denah[BARIS][KOLOM], Rekap rekap) {
    int terisi = 0;
    for (int b = 0; b < BARIS; b++) {
        for (int k = 0; k < KOLOM; k++) {
            if (denah[b][k] == 'X') terisi++;
        }
    }

    printf("\n=====================================\n");
    printf("       LAPORAN HARIAN ROBOPARK\n");
    printf("=====================================\n");
    printf("Kendaraan masuk  : %d\n", rekap.masuk);
    printf("Kendaraan keluar : %d\n", rekap.keluar);
    printf("Masih parkir     : %d\n", terisi);
    printf("Tingkat hunian   : %d%%\n", (terisi * 100) / JUMLAH_SLOT);
    printf("Total pendapatan : Rp %d\n", rekap.pendapatan);
    printf("=====================================\n");

    FILE *fp = fopen("output/laporan/laporan_harian.txt", "w");
    if (fp != NULL) {
        fprintf(fp, "=====================================\n");
        fprintf(fp, "       LAPORAN HARIAN ROBOPARK\n");
        fprintf(fp, "=====================================\n");
        fprintf(fp, "Kendaraan masuk  : %d\n", rekap.masuk);
        fprintf(fp, "Kendaraan keluar : %d\n", rekap.keluar);
        fprintf(fp, "Masih parkir     : %d\n", terisi);
        fprintf(fp, "Tingkat hunian   : %d%%\n", (terisi * 100) / JUMLAH_SLOT);
        fprintf(fp, "Total pendapatan : Rp %d\n", rekap.pendapatan);
        fprintf(fp, "=====================================\n");
        fclose(fp);
        printf("(Tersimpan ke: output/laporan/laporan_harian.txt)\n");
    } else {
        printf("  [!] Gagal membuka output/laporan/laporan_harian.txt. Pastikan folder 'output/laporan' ada.\n");
    }
}