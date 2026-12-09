# Dokumentasi Pengujian Program

Pengujian dilakukan setelah kompilasi menggunakan `gcc src/main.c -o wifi_kos`.

| No. | Skenario / Input | Hasil Diharapkan | Hasil Aktual | Status | Catatan |
| :---: | :--- | :--- | :--- | :---: | :--- |
| 1 | **Alur normal (Menu 2 & Menu 5):** Menampilkan 5 data awal dan rekapitulasi statistik | Tabel 5 lokasi beserta skor gangguan, rekomendasi penyesuaian, dan rata-rata ping tampil rapi | Tabel dan rekap statistik tampil sesuai perhitungan bobot | Berhasil | Data awal teranalisis otomatis |
| 2 | **Tambah data valid (Menu 1):** Lokasi `Kamar_08`, jarak `950`, ping `145`, user `6`, repeater `0`, status `1` | Data tersimpan sebagai ID 6, skor gangguan `40`, rekomendasi pasang repeater di titik tengah | Data tersimpan dan menampilkan skor `40` serta rekomendasi yang sesuai | Berhasil | Kapasitas bertambah menjadi 6 |
| 3 | **Validasi input di luar rentang & non-angka:** Memilih menu `9` atau huruf `a`; input jarak `-50` | Program menolak input dengan pesan peringatan dan meminta input ulang tanpa *crash* | Pesan peringatan muncul dan program kembali meminta input valid | Berhasil | Buffer input terbersihkan aman |
| 4 | **Pengurutan prioritas (Menu 3):** Mengurutkan data dari urutan awal yang acak (`skor`: 0, 25, 100, 85, 30) | Data terurut menurun dari skor tertinggi (`100` - `Kamar_07_Pojok`) ke terendah (`0` - `Kamar_01_Depan`) | Urutan data berubah sesuai prioritas skor gangguan tertinggi | Berhasil | Selection Sort berjalan akurat |
| 5 | **Pencarian data ditemukan (Menu 4):** Kata kunci `Kamar_07` | Menampilkan detail `Kamar_07_Pojok` beserta skor dan rekomendasi pemasangan repeater | Data `Kamar_07_Pojok` ditemukan dan ditampilkan lengkap | Berhasil | Mendukung pencocokan substring |
| 6 | **Pencarian data tidak ditemukan (Menu 4):** Kata kunci `Gudang_Belakang` | Menampilkan pesan bahwa lokasi tidak ditemukan | Muncul pesan `[!] Tidak ada lokasi yang cocok dengan 'Gudang_Belakang'.` | Berhasil | Penanganan pencarian kosong valid |
| 7 | **Kondisi belum ada data:** Pengujian fungsi `tampilkanSemua`, `urutkanPrioritas`, dan `cariTitik` saat `jumlahData == 0` | Menampilkan pesan pemberitahuan bahwa data masih kosong tanpa menjalankan proses | Pesan `[!] Belum ada data / Data kosong` tampil dengan aman | Berhasil | Guard `jumlah == 0` berfungsi |
