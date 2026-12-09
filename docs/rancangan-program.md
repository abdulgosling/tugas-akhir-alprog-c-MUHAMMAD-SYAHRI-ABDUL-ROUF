# Rancangan Program

## 1. Struktur Data (`struct`)
Program menggunakan `typedef struct TitikWifi` untuk merepresentasikan kondisi jaringan pada satu titik/kamar kos:

```c
typedef struct {
    int id;                 // Nomor urut data titik
    char lokasi[40];        // Nama kamar atau area kos (tanpa spasi)
    int jarak_cm;           // Jarak titik ke modem utama dalam sentimeter
    int ping_ms;            // Nilai latensi jaringan dalam milidetik
    int pengguna;           // Jumlah perangkat aktif bersamaan
    int pakai_repeater;     // 1 = Menggunakan repeater, 0 = Langsung modem utama
    int status_koneksi;     // 1 = Normal, 2 = Tanpa Koneksi, 3 = Luar Radius
    int skor_gangguan;      // Hasil kalkulasi bobot tingkat keparahan gangguan
    char rekomendasi[110];  // Tindakan penyesuaian repeater/modem yang disarankan
} TitikWifi;
