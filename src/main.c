#include <stdio.h>
#include <string.h>

#define MAX_DATA 25
#define BATAS_PRIORITAS 40   // skor minimal dianggap prioritas tinggi

typedef struct {
    int id;
    char lokasi[40];
    int jarak_cm;
    int ping_ms;
    int pengguna;
    int pakai_repeater;   // 1 = Ya, 0 = Tidak
    int status_koneksi;   // 1 = Normal, 2 = Tanpa Koneksi, 3 = Luar Radius
    int skor_gangguan;
    char rekomendasi[110];
} TitikWifi;

void bersihkanBuffer();
void analisisTitik(TitikWifi *t);
void muatDataContoh(TitikWifi data[], int *jumlah);
void tambahData(TitikWifi data[], int *jumlah);
void tampilkanSemua(TitikWifi data[], int jumlah);
void urutkanPrioritas(TitikWifi data[], int jumlah);
void cariTitik(TitikWifi data[], int jumlah);
void tampilkanRekap(TitikWifi data[], int jumlah);

int main() {
    TitikWifi daftarTitik[MAX_DATA];
    int jumlahData = 0;
    int pilihan = -1;

    muatDataContoh(daftarTitik, &jumlahData);

    do {
        printf("\n=== ADAPTASI PENGGUNA TERHADAP MASALAH WI-FI KOSAN ===\n");
        printf("1. Tambah Data Titik / Kamar Kos\n");
        printf("2. Tampilkan Semua Data & Saran Penyesuaian Repeater/Modem\n");
        printf("3. Urutkan Berdasarkan Prioritas Gangguan (Selection Sort)\n");
        printf("4. Cari Lokasi / Titik Jaringan (Linear Search)\n");
        printf("5. Rekapitulasi & Statistik Jaringan Kos\n");
        printf("0. Keluar\n");
        printf("Pilih menu (0-5): ");

        // cek input harus angka
        if (scanf("%d", &pilihan) != 1) {
            bersihkanBuffer();
            printf("[!] Input harus berupa angka (0-5).\n");
            pilihan = -1;
            continue;
        }
        bersihkanBuffer();

        switch (pilihan) {
            case 1:
                tambahData(daftarTitik, &jumlahData);
                break;
            case 2:
                tampilkanSemua(daftarTitik, jumlahData);
                break;
            case 3:
                urutkanPrioritas(daftarTitik, jumlahData);
                break;
            case 4:
                cariTitik(daftarTitik, jumlahData);
                break;
            case 5:
                tampilkanRekap(daftarTitik, jumlahData);
                break;
            case 0:
                printf("Keluar dari program. Sampai jumpa!\n");
                break;
            default:
                printf("[!] Pilihan menu tidak valid. Masukkan angka 0 sampai 5.\n");
        }
    } while (pilihan != 0);

    return 0;
}

// membuang sisa input (enter) di buffer
void bersihkanBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// menghitung skor gangguan dan menentukan rekomendasi
void analisisTitik(TitikWifi *t) {
    int skor = 0;

    // nilai dari status koneksi
    if (t->status_koneksi == 3) {
        skor += 50;
    } else if (t->status_koneksi == 2) {
        skor += 40;
    }

    // nilai dari ping
    if (t->ping_ms > 150) {
        skor += 30;
    } else if (t->ping_ms > 80) {
        skor += 15;
    }

    // nilai dari jarak ke modem
    if (t->jarak_cm > 1000) {
        skor += 20;
    } else if (t->jarak_cm > 600) {
        skor += 10;
    }

    // nilai dari jumlah pengguna
    if (t->pengguna >= 6) {
        skor += 15;
    }

    t->skor_gangguan = skor;

    // menentukan rekomendasi
    if (t->status_koneksi == 3 || (t->jarak_cm > 900 && t->pakai_repeater == 0)) {
        strcpy(t->rekomendasi, "Pasang repeater di titik tengah (500-700 cm dari modem utama)");
    } else if (t->status_koneksi == 2 && t->pakai_repeater == 1) {
        strcpy(t->rekomendasi, "Restart repeater & ganti channel (1/6/11) agar tidak bentrok");
    } else if (t->status_koneksi == 2 && t->pakai_repeater == 0) {
        strcpy(t->rekomendasi, "Restart modem utama & periksa IP/DHCP koneksi");
    } else if (t->ping_ms > 100 && t->pengguna >= 5) {
        strcpy(t->rekomendasi, "Aktifkan Bandwidth Limit / QoS pada modem atau repeater");
    } else if (t->ping_ms > 100) {
        strcpy(t->rekomendasi, "Geser repeater lebih dekat ke modem utama agar sinyal input kuat");
    } else {
        strcpy(t->rekomendasi, "Posisi dan pengaturan repeater/modem sudah cukup optimal");
    }
}

// data awal supaya program tidak kosong saat pertama dijalankan
void muatDataContoh(TitikWifi data[], int *jumlah) {
    TitikWifi awal[5] = {
        {1, "Kamar_01_Depan",   300,  28, 3, 0, 1, 0, ""},
        {2, "Kamar_04_Tengah",  750, 135, 6, 1, 1, 0, ""},
        {3, "Kamar_07_Pojok",  1300, 250, 4, 0, 3, 0, ""},
        {4, "Lorong_Lantai_2",  850, 190, 7, 1, 2, 0, ""},
        {5, "Ruang_Bersama",    500, 115, 8, 0, 1, 0, ""}
    };

    for (int i = 0; i < 5; i++) {
        analisisTitik(&awal[i]);
        data[i] = awal[i];
    }
    *jumlah = 5;
}

void tambahData(TitikWifi data[], int *jumlah) {
    if (*jumlah >= MAX_DATA) {
        printf("[!] Kapasitas penuh! Maksimal %d data.\n", MAX_DATA);
        return;
    }

    TitikWifi baru;
    baru.id = *jumlah + 1;

    printf("Nama lokasi/kamar (tanpa spasi, maks 39 karakter): ");
    scanf("%39s", baru.lokasi);
    bersihkanBuffer();

    // input jarak
    do {
        printf("Jarak dari modem utama (cm, 1 - 10000): ");
        if (scanf("%d", &baru.jarak_cm) != 1) {
            bersihkanBuffer();
            baru.jarak_cm = -1;
        }
        if (baru.jarak_cm < 1 || baru.jarak_cm > 10000) {
            printf("[!] Jarak harus antara 1 sampai 10000 cm.\n");
        }
    } while (baru.jarak_cm < 1 || baru.jarak_cm > 10000);

    // input ping
    do {
        printf("Ping saat ini (ms, 1 - 5000): ");
        if (scanf("%d", &baru.ping_ms) != 1) {
            bersihkanBuffer();
            baru.ping_ms = -1;
        }
        if (baru.ping_ms < 1 || baru.ping_ms > 5000) {
            printf("[!] Ping harus antara 1 sampai 5000 ms.\n");
        }
    } while (baru.ping_ms < 1 || baru.ping_ms > 5000);

    // input jumlah pengguna
    do {
        printf("Jumlah pengguna bersamaan (1 - 100): ");
        if (scanf("%d", &baru.pengguna) != 1) {
            bersihkanBuffer();
            baru.pengguna = -1;
        }
        if (baru.pengguna < 1 || baru.pengguna > 100) {
            printf("[!] Jumlah pengguna harus antara 1 sampai 100.\n");
        }
    } while (baru.pengguna < 1 || baru.pengguna > 100);

    // input pemakaian repeater
    do {
        printf("Pakai repeater? (1 = Ya, 0 = Tidak): ");
        if (scanf("%d", &baru.pakai_repeater) != 1) {
            bersihkanBuffer();
            baru.pakai_repeater = -1;
        }
        if (baru.pakai_repeater != 0 && baru.pakai_repeater != 1) {
            printf("[!] Masukkan hanya 1 (Ya) atau 0 (Tidak).\n");
        }
    } while (baru.pakai_repeater != 0 && baru.pakai_repeater != 1);

    // input status koneksi
    do {
        printf("Status koneksi (1 = Normal, 2 = Tanpa Koneksi, 3 = Luar Radius): ");
        if (scanf("%d", &baru.status_koneksi) != 1) {
            bersihkanBuffer();
            baru.status_koneksi = -1;
        }
        if (baru.status_koneksi < 1 || baru.status_koneksi > 3) {
            printf("[!] Status koneksi harus 1, 2, atau 3.\n");
        }
    } while (baru.status_koneksi < 1 || baru.status_koneksi > 3);

    bersihkanBuffer();

    analisisTitik(&baru);
    data[*jumlah] = baru;
    (*jumlah)++;

    printf("[OK] Data berhasil disimpan!\n");
    printf("     Skor Gangguan : %d\n", baru.skor_gangguan);
    printf("     Rekomendasi   : %s\n", baru.rekomendasi);
}

void tampilkanSemua(TitikWifi data[], int jumlah) {
    if (jumlah == 0) {
        printf("[!] Belum ada data yang tersimpan.\n");
        return;
    }

    printf("\n%-3s | %-20s | %-6s | %-5s | %-4s | %-3s | %-4s | %s\n",
           "ID", "Lokasi", "Jarak", "Ping", "User", "Rep", "Skor", "Rekomendasi Penyesuaian");
    printf("------------------------------------------------------------------------------------------------------------\n");

    for (int i = 0; i < jumlah; i++) {
        printf("%-3d | %-20s | %-6d | %-5d | %-4d | %-3s | %-4d | %s\n",
               data[i].id,
               data[i].lokasi,
               data[i].jarak_cm,
               data[i].ping_ms,
               data[i].pengguna,
               data[i].pakai_repeater ? "Ya" : "Tdk",
               data[i].skor_gangguan,
               data[i].rekomendasi);
    }
}

// Selection Sort: skor gangguan dari yang terbesar ke terkecil
void urutkanPrioritas(TitikWifi data[], int jumlah) {
    if (jumlah == 0) {
        printf("[!] Data kosong, tidak dapat melakukan pengurutan.\n");
        return;
    }

    for (int i = 0; i < jumlah - 1; i++) {
        int idxTerbesar = i;

        for (int j = i + 1; j < jumlah; j++) {
            if (data[j].skor_gangguan > data[idxTerbesar].skor_gangguan) {
                idxTerbesar = j;
            }
        }

        // tukar posisi kalau ketemu yang lebih besar
        if (idxTerbesar != i) {
            TitikWifi sementara = data[i];
            data[i] = data[idxTerbesar];
            data[idxTerbesar] = sementara;
        }
    }

    printf("[OK] Data diurutkan dari skor gangguan tertinggi ke terendah.\n");
    tampilkanSemua(data, jumlah);
}

// Linear Search: cari berdasarkan potongan nama lokasi
void cariTitik(TitikWifi data[], int jumlah) {
    if (jumlah == 0) {
        printf("[!] Data kosong, pencarian tidak dapat dilakukan.\n");
        return;
    }

    char kataKunci[40];
    int ketemu = 0;

    printf("Masukkan kata kunci lokasi (misal: Kamar_07 atau Lorong): ");
    scanf("%39s", kataKunci);
    bersihkanBuffer();

    printf("\nHasil pencarian untuk '%s':\n", kataKunci);
    for (int i = 0; i < jumlah; i++) {
        if (strstr(data[i].lokasi, kataKunci) != NULL) {
            printf("- [%s] Jarak: %d cm | Ping: %d ms | User: %d | Skor: %d\n",
                   data[i].lokasi, data[i].jarak_cm, data[i].ping_ms,
                   data[i].pengguna, data[i].skor_gangguan);
            printf("  Rekomendasi: %s\n", data[i].rekomendasi);
            ketemu++;
        }
    }

    if (ketemu == 0) {
        printf("[!] Tidak ada lokasi yang cocok dengan '%s'.\n", kataKunci);
    }
}

void tampilkanRekap(TitikWifi data[], int jumlah) {
    if (jumlah == 0) {
        printf("[!] Data kosong, rekapitulasi belum tersedia.\n");
        return;
    }

    int totalPing = 0;
    int prioritasTinggi = 0;
    int tanpaKoneksi = 0;
    int luarRadius = 0;

    for (int i = 0; i < jumlah; i++) {
        totalPing += data[i].ping_ms;

        if (data[i].skor_gangguan >= BATAS_PRIORITAS) {
            prioritasTinggi++;
        }
        if (data[i].status_koneksi == 2) {
            tanpaKoneksi++;
        }
        if (data[i].status_koneksi == 3) {
            luarRadius++;
        }
    }

    printf("\n=== REKAPITULASI JARINGAN WI-FI KOSAN ===\n");
    printf("Jumlah titik terdata           : %d\n", jumlah);
    printf("Rata-rata ping                 : %.2f ms\n", (float)totalPing / jumlah);
    printf("Titik prioritas tinggi (>=%d)  : %d\n", BATAS_PRIORITAS, prioritasTinggi);
    printf("Titik tanpa koneksi            : %d\n", tanpaKoneksi);
    printf("Titik di luar radius jaringan  : %d\n", luarRadius);
}
