#include <stdio.h>
#include <string.h>
#include "RoboPark.h"

void siapkan_denah(char denah[BARIS][KOLOM]) {
    for (int b = 0; b < BARIS; b++) {
        for (int k = 0; k < KOLOM; k++) {
            denah[b][k] = ' ';
        }
    }
}

void tampilkan_denah(char denah[BARIS][KOLOM]) {
    int terisi = 0;

    printf("\n============ DENAH PARKIR ============\n");
    printf("        ");
    for (int k = 0; k < KOLOM; k++) {
        printf(" %d  ", k + 1);
    }
    printf("\n");

    for (int b = 0; b < BARIS; b++) {
        printf("%s %c  ", (b == 0 ? " >> " : "    "), 'A' + b);
        for (int k = 0; k < KOLOM; k++) {
            printf("[%c] ", denah[b][k]);
            if (denah[b][k] == 'X') terisi++;
        }
        printf("\n");
    }
    printf("--------------------------------------\n");
    printf(">> pintu masuk  [X] terisi  [ ] kosong\n");
    printf("Terisi: %d dari %d slot\n", terisi, JUMLAH_SLOT);
}

int cari_slot_kosong(char denah[BARIS][KOLOM], int *baris, int *kolom) {
    int jarak_terkecil = 999;
    int ketemu = 0;

    for (int b = 0; b < BARIS; b++) {
        for (int k = 0; k < KOLOM; k++) {
            int jarak = b + k;
            if (denah[b][k] == ' ' && jarak < jarak_terkecil) {
                jarak_terkecil = jarak;
                *baris = b;
                *kolom = k;
                ketemu = 1;
            }
        }
    }
    return ketemu;
}

int cari_kendaraan(char denah[BARIS][KOLOM], Kendaraan data[BARIS][KOLOM],
                   const char plat[], int *baris, int *kolom) {
    for (int b = 0; b < BARIS; b++) {
        for (int k = 0; k < KOLOM; k++) {
            if (denah[b][k] == 'X' && strcmp(data[b][k].plat, plat) == 0) {
                *baris = b;
                *kolom = k;
                return 1;
            }
        }
    }
    return 0;
}