# Usulan Masalah: Adaptasi Pengguna Terhadap Masalah Jaringan Wi-Fi Kosan

## 1. Konteks dan Pengguna
Masalah terjadi di lingkungan rumah kos yang menggunakan satu koneksi internet utama untuk bersama-sama, baik yang disebarkan langsung dari modem utama maupun melalui perangkat tambahan (*Wi-Fi repeater*). Calon pengguna program ini adalah **penghuni kos** dan **pengelola kos** yang mengalami kendala koneksi sehari-hari dan perlu mengatur ulang penempatan maupun konfigurasi *repeater*/modem secara mandiri.

## 2. Masalah dan Cara Penanganan Saat Ini
Penggunaan Wi-Fi secara bersamaan di kosan menimbulkan beberapa kendala utama:
1. Lonjakan latensi (*ping* tinggi) ketika banyak penghuni mengakses jaringan pada jam sibuk.
2. Status perangkat *terhubung tanpa koneksi internet* akibat *repeater* mengalami konflik IP atau kanal frekuensi (*channel*) dengan modem utama.
3. Kamar yang berjarak jauh atau terhalang tembok tidak masuk ke dalam radius sinyal yang memadai.

Selama ini, masalah tersebut ditangani secara acak tanpa pengukuran terstruktur—misalnya sekadar mematikan dan menyalakan ulang Wi-Fi di ponsel atau memindahkan *repeater* tanpa mempertimbangkan jarak efektif dari modem utama.

## 3. Bukti Tahap Empathize
Berdasarkan pengamatan langsung dan obrolan singkat dengan beberapa penghuni kos:
* Penghuni kamar bagian tengah dan lantai dua mengeluhkan sinyal Wi-Fi dari *repeater* sering tersambung penuh tetapi tidak bisa membuka halaman web (*connected, no internet*).
* Penghuni kamar pojok belakang sering kehilangan sinyal sama sekali karena jarak yang terlalu jauh dari modem utama dan belum terjangkau pancaran *repeater*.
* Saat malam hari ketika 6–8 perangkat aktif bersamaan, *ping* melonjak di atas 130 ms sehingga mengganggu kuliah daring dan pengerjaan tugas.

## 4. Solusi dan Manfaat
Program terminal berbahasa C ini membantu pengguna mencatat kondisi jaringan di tiap titik/kamar kos, menghitung **skor tingkat gangguan**, dan menghasilkan **rekomendasi tindakan adaptasi** yang konkret (seperti penempatan *repeater* di jarak tengah 500–700 cm, penggantian *channel* Wi-Fi 1/6/11, *restart* perangkat untuk pembaruan DHCP, atau pengaktifan fitur *QoS / Bandwidth Limiter*).

## 5. Batasan Proyek
* Program berjalan secara *offline* melalui terminal tanpa antarmuka grafis (GUI), koneksi internet langsung, maupun basis data eksternal.
* Program menghasilkan rekomendasi penyesuaian berdasarkan parameter input pengguna dan tidak melakukan perubahan konfigurasi perangkat keras *router/repeater* secara otomatis.

## 6. Rencana Data, Sorting, dan Searching
* **Data:** Array of struct `TitikWifi` berkapasitas 25 data dengan 5 data simulasi awal (`id`, `lokasi`, `jarak_cm`, `ping_ms`, `pengguna`, `pakai_repeater`, `status_koneksi`, `skor_gangguan`, `rekomendasi`).
* **Sorting:** Mengurutkan titik lokasi dari `skor_gangguan` tertinggi ke terendah (*Selection Sort*) untuk menentukan prioritas penanganan.
* **Searching:** Mencari titik lokasi berdasarkan kata kunci nama kamar/area (*Linear Search*).
