# Catatan Proses Pengembangan

## Entri 1 — Tahap 1: Analisis Masalah & Perancangan Data
* **Tanggal:** 1 Desember 2026
* **Pekerjaan yang Dilakukan:** Merumuskan masalah jaringan Wi-Fi kosan (lonjakan *ping*, terhubung tanpa koneksi, luar radius sinyal) menjadi entitas `struct TitikWifi` dan menentukan aturan pembobotan skor gangguan serta saran penyesuaian *repeater*/modem.
* **Keputusan:** Memfokuskan output program pada tindakan konkret yang bisa dilakukan pengguna pada *repeater*/modem (geser posisi, ganti *channel*, *restart* DHCP, atau aktifkan *QoS*).

## Entri 2 — Tahap 2: Implementasi Kode & Perbaikan Kendala Input Buffer
* **Tanggal:** 8 Desember 2026
* **Pekerjaan yang Dilakukan:** Mengimplementasikan seluruh fungsi utama (`analisisTitik`, `tambahData`, `urutkanPrioritas`, `cariTitik`, `tampilkanRekap`) pada `src/main.c`.
* **Kendala & Perbaikan:** Saat pengujian awal input angka pada menu dan form tambah data, memasukkan karakter huruf menyebabkan `scanf("%d", ...)` gagal membaca dan memicu perulangan tak terbatas (*infinite loop*). Perbaikan dilakukan dengan mengecek nilai kembalian `scanf("%d", ...) != 1` dan menambahkan `while (getchar() != '\n');` untuk membersihkan sisa buffer.

## Entri 3 — Tahap 3: Pengujian Skenario & Penyusunan Dokumentasi Repositori
* **Tanggal:** 9 Desember 2026
* **Pekerjaan yang Dilakukan:** Menjalankan 7 skenario pengujian pada terminal, merapikan struktur repositori GitHub (`src/` dan `docs/`), serta menyiapkan materi video presentasi.
* **Perubahan yang Dibuat:** Menambahkan pengecekan kondisi data kosong (`jumlah == 0`) pada seluruh fungsi tampilan, pengurutan, pencarian, dan rekapitulasi agar program tetap aman dalam berbagai kondisi data.
