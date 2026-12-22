# ROBOPARK: Simulator Mesin Parkir Otomatis & Pemetaan Slot

Proyek UAS Dasar Pemrograman, Program Studi Teknik Robotika dan Kecerdasan Buatan, Institut Teknologi B.J. Habibie.

Simulator mesin parkir berbasis terminal yang ditulis menggunakan bahasa C dengan pendekatan pemrograman modular. Denah parkir berukuran 4 x 5 (20 slot) direpresentasikan menggunakan array 2 dimensi (char denah[4][5]). Saat kendaraan masuk, program memindai dan memilih slot kosong terdekat dari pintu masuk berdasarkan jarak koordinat (b + k), mencatat plat nomor, serta mencetak karcis. Saat kendaraan keluar, program menghitung tarif berdasarkan durasi parkir dan batas harian, memproses pembayaran tunai serta kembalian, lalu mencetak struk. Karcis, struk, dan laporan harian otomatis tersimpan dalam format .txt ke dalam folder output/.

## Fitur Utama

- Kendaraan Masuk & Cetak Karcis: Mencari slot kosong terdekat otomatis, memvalidasi input plat nomor dan angka, mencegah plat ganda, serta menyimpan file ke output/karcis/.
- Kendaraan Keluar & Cetak Struk: Menghitung biaya parkir berdasarkan durasi, memvalidasi uang pembayaran, menghitung kembalian, mengosongkan kembali slot denah, dan menyimpan struk ke output/struk/.
- Denah Parkir (Array 2D): Menampilkan grid 4 x 5 secara real-time di terminal ([X] menandakan slot terisi, [ ] menandakan slot kosong).
- Cari Kendaraan: Melacak posisi slot, jenis kendaraan, dan jam masuk berdasarkan plat nomor.
- Laporan Harian: Merekap kendaraan masuk, kendaraan keluar, jumlah yang masih parkir, tingkat hunian, dan total pendapatan ke output/laporan/laporan_harian.txt.
- Profil Pembuat: Menampilkan identitas tim pengembang proyek.
- Tampilan Bersih: Layar dibersihkan otomatis sebelum menu muncul dan program menunggu Enter setelah setiap aksi, sehingga hasil tidak menumpuk.

## Struktur Folder Proyek

- ProyekUAS/
  - RoboPark.h: Header file (konstanta, struct Kendaraan & Rekap, deklarasi fungsi)
  - main.c: Program utama (menu interaktif do-while & switch-case), pembersih layar, & jeda Enter
  - denah.c: Inisialisasi denah, tampilan grid 4x5, & pencarian slot/kendaraan
  - operasi.c: Validasi input, transaksi masuk/keluar, lacak kendaraan, & profil
  - tarif.c: Perhitungan durasi dan tarif parkir beserta batas maksimum harian
  - berkas_txt.c: Pencetakan karcis, struk, dan laporan harian ke folder output/
  - output/: Folder penyimpanan hasil cetakan .txt (karcis, struk, laporan)

## Aturan Tarif Parkir

| Jenis Kendaraan | Jam ke-1 | Jam ke-2 & ke-3 | Jam ke-4 dst. | Maksimum per Hari |
| :--- | :--- | :--- | :--- | :--- |
| Motor | Rp 1.000 | Rp 1.500 / jam | Rp 2.000 / jam | Rp 10.000 |
| Mobil | Rp 3.000 | Rp 4.000 / jam | Rp 5.000 / jam | Rp 30.000 |

## Contoh Output

### Karcis Masuk
    =====================================
            KARCIS PARKIR ROBOPARK
    =====================================
    No. Karcis : 001
    Plat Nomor : DD1234AB
    Kendaraan  : Mobil
    Slot       : A1
    Jam Masuk  : 08:00
    =====================================

### Struk Keluar
    =====================================
             STRUK PARKIR ROBOPARK
    =====================================
    No. Karcis : 001
    Plat Nomor : DD1234AB
    Kendaraan  : Mobil
    Slot       : A1
    Jam Masuk  : 08:00
    Jam Keluar : 13:00
    Durasi     : 5 jam
    -------------------------------------
    Tarif Parkir : Rp 21000
    Tunai        : Rp 50000
    Kembali      : Rp 29000
    =====================================

### Laporan Harian
    =====================================
           LAPORAN HARIAN ROBOPARK
    =====================================
    Kendaraan masuk  : 2
    Kendaraan keluar : 1
    Masih parkir     : 1
    Tingkat hunian   : 5%
    Total pendapatan : Rp 21000
    =====================================

## Cara Kompilasi dan Menjalankan
Buka terminal di dalam folder ProyekUAS (program harus dijalankan dari folder ini agar folder output/ ditemukan), lalu jalankan:
    gcc main.c denah.c operasi.c tarif.c berkas_txt.c -o robopark

Kemudian jalankan program:
- Windows: .\robopark.exe
- Linux / macOS: ./robopark

## Pembuat
- Fachjri Gibran (261131005)
- Muhammad Ricwan (261131011)
