#ifndef ROBOPARK_H
#define ROBOPARK_H

#define BARIS 4
#define KOLOM 5
#define JUMLAH_SLOT (BARIS * KOLOM)

typedef struct {
    char plat[20];
    int jenis;      // 1 = Motor, 2 = Mobil
    int jamMasuk;   // 0 - 23
    int noKarcis;
} Kendaraan;

typedef struct {
    int noKarcis;
    int masuk;
    int keluar;
    int pendapatan;
} Rekap;

// Modul denah (denah.c)
void siapkan_denah(char denah[BARIS][KOLOM]);
void tampilkan_denah(char denah[BARIS][KOLOM]);
int cari_slot_kosong(char denah[BARIS][KOLOM], int *baris, int *kolom);
int cari_kendaraan(char denah[BARIS][KOLOM], Kendaraan data[BARIS][KOLOM],
                   const char plat[], int *baris, int *kolom);

// Modul tarif (tarif.c)
const char *nama_jenis_kendaraan(int jenis);
int hitung_durasi(int jam_masuk, int jam_keluar);
int hitung_tarif_parkir(int jam_masuk, int jam_keluar, int jenis);

// Modul berkas .txt (berkas_txt.c)
void cetak_karcis(Kendaraan v, int baris, int kolom);
void cetak_struk(Kendaraan v, int baris, int kolom, int jam_keluar, int tarif, int uang);
void laporan_harian(char denah[BARIS][KOLOM], Rekap rekap);

// Modul operasi & antarmuka konsol (operasi.c)
void baca_plat(char hasil[], int ukuran);
int baca_angka(const char pesan[], int min, int max);
void kendaraan_masuk(char denah[BARIS][KOLOM], Kendaraan data[BARIS][KOLOM], Rekap *rekap);
void kendaraan_keluar(char denah[BARIS][KOLOM], Kendaraan data[BARIS][KOLOM], Rekap *rekap);
void lacak_kendaraan(char denah[BARIS][KOLOM], Kendaraan data[BARIS][KOLOM]);
void profil_pembuat(void);
void tampilkan_menu(void);

#endif