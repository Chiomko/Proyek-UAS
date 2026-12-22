#include "RoboPark.h"

static const char *NAMA_JENIS[2] = {"Motor", "Mobil"};
// Tarif per jam: [0] jam ke-1, [1] jam ke-2 s.d. 3, [2] jam ke-4 dst.
static const int TARIF[2][3] = {
    {1000, 1500, 2000}, // Motor
    {3000, 4000, 5000}  // Mobil
};
static const int MAKS_HARIAN[2] = {10000, 30000};

const char *nama_jenis_kendaraan(int jenis) {
    if (jenis == 2) return NAMA_JENIS[1];
    return NAMA_JENIS[0];
}

int hitung_durasi(int jam_masuk, int jam_keluar) {
    int durasi = jam_keluar - jam_masuk;
    if (durasi < 1) durasi = 1;
    return durasi;
}

int hitung_tarif_parkir(int jam_masuk, int jam_keluar, int jenis) {
    int idx = jenis - 1;
    int durasi = hitung_durasi(jam_masuk, jam_keluar);
    int total = 0;

    for (int jam = 1; jam <= durasi; jam++) {
        if (jam == 1) total += TARIF[idx][0];
        else if (jam <= 3) total += TARIF[idx][1];
        else total += TARIF[idx][2];
    }

    if (total > MAKS_HARIAN[idx]) {
        total = MAKS_HARIAN[idx];
    }
    return total;
}