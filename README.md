# tugas-akhir-alprog-c-MUHAMMAD-SYAHRI-ABDUL-ROUF
# Adaptasi Pengguna Terhadap Masalah Jaringan Wi-Fi Kosan

* **Nama:** Muhammad Syahri Abdul Rouf  
* **Kelas:** MKB 1B
* **Mata Kuliah:** Algoritma dan Pemrograman

## Ringkasan Masalah, Pengguna, Solusi, dan Batasan
* **Masalah:** Jaringan Wi-Fi kosan digunakan secara bersamaan oleh banyak penghuni. Baik menggunakan *repeater* maupun langsung terhubung ke modem utama, sering muncul gangguan seperti lonjakan *ping*, status *terhubung tanpa koneksi internet*, hingga area kamar yang berada di luar jangkauan sinyal.
* **Calon Pengguna:** Penghuni kos dan pengelola kos yang ingin mengevaluasi kondisi sinyal di tiap ruangan serta menyesuaikan posisi atau pengaturan *repeater*/modem secara mandiri.
* **Solusi:** Program berbasis terminal dalam bahasa C yang mencatat parameter pengukuran jaringan di setiap titik lokasi (jarak dari modem, nilai *ping*, jumlah pengguna bersamaan, penggunaan *repeater*, dan status koneksi), menghitung **skor prioritas gangguan**, mengurutkan titik paling kritis, mencari lokasi tertentu, serta memberikan **rekomendasi penyesuaian repeater/modem** secara spesifik.
* **Batasan:** Program bekerja secara *offline* melalui terminal menggunakan data simulasi/input manual pengguna. Program memberikan panduan tindakan penyesuaian perangkat keras (posisi, *channel*, *restart*, atau *QoS*), bukan mengubah konfigurasi *router/repeater* secara otomatis melalui jaringan.

## Daftar Fitur & Pemetaan Konsep Pemrograman C

| Fitur / Konsep | Implementasi | Lokasi di Kode (`src/main.c`) |
| :--- | :--- | :--- |
| **Struktur Data (`struct` & `array`)** | `typedef struct TitikWifi` dengan array `daftarTitik[MAX_DATA]` (kapasitas 25 data, 5 data contoh awal) | Baris 6–16 & `main()` |
| **Fungsi Modular** | 7 fungsi buatan sendiri di luar `main()` dengan pembagian tanggung jawab terpisah | `analisisTitik`, `muatDataContoh`, `tambahData`, `tampilkanSemua`, `urutkanPrioritas`, `cariTitik`, `tampilkanRekap` |
| **Pengolahan Data Bermakna** | Perhitungan `skor_gangguan` berdasarkan bobot status, *ping*, jarak, dan beban pengguna, disertai penentuan `rekomendasi` serta rekap statistik | `analisisTitik()` & `tampilkanRekap()` |
| **Sorting (Algoritma Sendiri)** | **Selection Sort** (Descending) mengurutkan titik lokasi dari `skor_gangguan` tertinggi ke terendah | `urutkanPrioritas()` |
| **Searching (Algoritma Sendiri)** | **Linear Search** mencari nama lokasi menggunakan pencocokan substring (`strstr`) | `cariTitik()` |
| **Validasi Input** | Penanganan menu salah, input non-angka, data kosong, kapasitas penuh, dan batas rentang nilai | `main()` & `tambahData()` |

---

## Lingkungan Kompilasi & Cara Menjalankan

* **Compiler:** GCC (GNU Compiler Collection)
* **Perintah Kompilasi:**
  ```bash
  gcc src/main.c -o wifi_kos
* **Cara Menjalankan:**
 ./wifi_kos.exe
