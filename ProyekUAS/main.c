#include <stdio.h>
#include <stdlib.h>
#include "RoboPark.h"

// Membersihkan layar terminal (cls di Windows, clear di Linux/macOS)
static void bersihkan_layar(void) {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

// Menunggu pengguna menekan Enter agar hasil di layar sempat dibaca
static void tekan_enter(void) {
    int c;
    printf("\nTekan Enter untuk kembali ke menu...");
    while ((c = getchar()) != '\n' && c != EOF);
}

int main(void) {
    char denah[BARIS][KOLOM];
    Kendaraan data[BARIS][KOLOM];
    Rekap rekap = {0, 0, 0, 0};
    int pilihan;

    siapkan_denah(denah);

    do {
        bersihkan_layar();
        tampilkan_menu();
        pilihan = baca_angka("Pilih menu: ", 0, 6);

        switch (pilihan) {
            case 1: kendaraan_masuk(denah, data, &rekap); break;
            case 2: kendaraan_keluar(denah, data, &rekap); break;
            case 3: tampilkan_denah(denah); break;
            case 4: lacak_kendaraan(denah, data); break;
            case 5: laporan_harian(denah, rekap); break;
            case 6: profil_pembuat(); break;
            case 0: printf("Mesin parkir dimatikan. Terima kasih!\n"); break;
        }

        if (pilihan != 0) tekan_enter();
    } while (pilihan != 0);

    return 0;
}