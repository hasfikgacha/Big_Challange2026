#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "kata.h"

int minta_nilai_n(void)
{
    char baris[128];
    int n;
    char ekstra;

    while (1) {
        printf("Masukkan nilai n (1 - %d): ", MAX_N);
        if (fgets(baris, sizeof(baris), stdin) == NULL) {
            return 0;
        }
        /*
         * Validasi input bilangan bulat aman dengan fgets + sscanf ("%d %c").
         * Referensi sscanf: https://www.w3schools.com/c/ref_stdio_sscanf.php
         */
        if (sscanf(baris, "%d %c", &n, &ekstra) == 1 && n > 0 && n <= MAX_N) {
            return n;
        }
        printf("Input tidak valid. Masukkan bilangan bulat dengan 0 < n <= %d.\n", MAX_N);
    }
}

void tampil_top_n(const char *nama_file_binari, int n)
{
    DataKata data;
    int i;
    int j;
    int batas;

    if (nama_file_binari == NULL || n <= 0 || n > MAX_N) {
        return;
    }

    if (!baca_binari(nama_file_binari, &data)) {
        printf("Gagal membaca data dari file binari '%s'.\n", nama_file_binari);
        return;
    }

    printf("\n");
    for (i = 0; i < JUMLAH_ABJAD; i++) {
        printf("%c\n{", (char)('a' + i));
        batas = (data.rak[i].jumlah < n) ? data.rak[i].jumlah : n;
        for (j = 0; j < batas; j++) {
            if (j > 0) {
                printf(", ");
            }
            printf("%s (%d)", data.rak[i].daftar[j].kata, data.rak[i].daftar[j].frekuensi);
        }
        printf("}\n");
    }
    printf("Total kata unik: %d\n", data.total_unik);

    bebaskan_data(&data);
}

void cari_kata(const char *nama_file_binari)
{
    DataKata data;
    char input[256];
    char target[MAX_KATA];
    int i;
    int k = 0;
    int idx;
    int ditemukan = 0;

    if (nama_file_binari == NULL) {
        return;
    }

    printf("Masukkan kata yang ingin dicari: ");
    if (fgets(input, sizeof(input), stdin) == NULL) {
        return;
    }

    /*
     * Bersihkan spasi/newline dan ubah semua karakter ke huruf kecil.
     * Referensi isspace: https://www.geeksforgeeks.org/c/isspace-in-c/
     * Referensi tolower: https://www.geeksforgeeks.org/c/tolower-function-in-c/
     */
    for (i = 0; input[i] != '\0' && k < MAX_KATA - 1; i++) {
        unsigned char c = (unsigned char)input[i];
        if (c == '\n' || c == '\r') {
            break;
        }
        if (!isspace(c)) {
            target[k++] = (char)tolower(c);
        }
    }
    target[k] = '\0';

    /* Cegah akses indeks di luar rak a-z jika input kosong atau bukan huruf */
    if (k == 0 || target[0] < 'a' || target[0] > 'z') {
        printf("Kata \"%s\" tidak ditemukan.\n", target);
        return;
    }

    if (!baca_binari(nama_file_binari, &data)) {
        printf("Gagal membaca data dari file binari '%s'.\n", nama_file_binari);
        return;
    }

    idx = target[0] - 'a';
    for (i = 0; i < data.rak[idx].jumlah; i++) {
        if (strcmp(data.rak[idx].daftar[i].kata, target) == 0) {
            printf("%s: abjad %c, frekuensi %d, peringkat ke-%d\n",
                   data.rak[idx].daftar[i].kata,
                   (char)('a' + idx),
                   data.rak[idx].daftar[i].frekuensi,
                   i + 1);
            ditemukan = 1;
            break;
        }
    }

    if (!ditemukan) {
        printf("Kata \"%s\" tidak ditemukan.\n", target);
    }

    bebaskan_data(&data);
}