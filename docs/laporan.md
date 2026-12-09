# Laporan Tugas Akhir: Sistem Adaptasi Pengguna Terhadap Masalah Jaringan Wi-Fi Kosan

**Nama:** Muhammad Syahri Abdul Rouf  
**Kelas:** MKB 1B

---

## 1. Analisis Masalah & Bukti Empathize
Koneksi Wi-Fi bersama di lingkungan kos sering mengalami penurunan kualitas akibat pembagian *bandwidth* ke banyak perangkat, interferensi sinyal antar perangkat, serta jarak antar kamar terhadap modem utama. Berdasarkan pengamatan dan percakapan dengan penghuni kos, masalah paling sering terjadi pada jam sibuk malam hari (lonjakan *ping* > 130 ms), kamar yang bergantung pada *repeater* tetapi mengalami status *terhubung tanpa koneksi*, serta kamar bagian pojok yang berada di luar jangkauan sinyal.

Program ini dirancang untuk membantu penghuni atau pengelola kos mencatat hasil pengukuran tiap titik lokasi dan menentukan langkah adaptasi *repeater*/modem secara terukur.

## 2. Solusi dan Batasan
Program menerima data kondisi jaringan per titik lokasi (`jarak_cm`, `ping_ms`, `pengguna`, `pakai_repeater`, `status_koneksi`), menghitung **skor gangguan**, dan mengeluarkan **rekomendasi penyesuaian** (pemasangan *repeater* di titik tengah, pergantian *channel* Wi-Fi 1/6/11, *restart* modem/DHCP, atau aktivasi *QoS*). Batasan program adalah beroperasi secara lokal di terminal tanpa mengubah konfigurasi perangkat keras jaringan secara otomatis.

## 3. Rancangan Data dan Pembagian Fungsi
Data disimpan dalam array `TitikWifi daftarTitik[25]` dengan 5 data awal simulasi. Program dibagi menjadi 7 fungsi di luar `main()`: `muatDataContoh`, `analisisTitik`, `tambahData`, `tampilkanSemua`, `urutkanPrioritas`, `cariTitik`, dan `tampilkanRekap`.

## 4. Pemilihan Algoritma Sorting dan Searching
* **Selection Sort (`urutkanPrioritas`):** Dipilih untuk mengurutkan `skor_gangguan` dari nilai terbesar ke terkecil. Dengan kapasitas data maksimal 25 entri, *Selection Sort* efisien, mudah ditelusuri indeks nilai maksimumnya, serta meminimalkan operasi pertukaran (*swap*) antar elemen `struct`.
* **Linear Search (`cariTitik`):** Dipilih karena pencarian dilakukan berdasarkan kata kunci parsial (*substring*) pada atribut `lokasi` menggunakan `strstr()`, serta jumlah elemen data yang relatif kecil (maksimal 25 data) sehingga tidak memerlukan pengurutan alfabetis terlebih dahulu.

## 5. Ringkasan Pengujian & Keterbatasan
Seluruh skenario uji (alur normal, validasi input di luar rentang, pengurutan prioritas, pencarian ditemukan, pencarian tidak ditemukan, dan penanganan kapasitas) telah diuji pada terminal dengan hasil sesuai harapan. Keterbatasan saat ini adalah penyimpanan data bersifat sementara di memori (RAM) dan input nama lokasi tidak menggunakan spasi.
