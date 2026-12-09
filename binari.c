#include <stdio.h>
#include "kata.h"

int tulis_binari(const char *nama_file, const DataKata *data)
{
    FILE *fp;
    int i;
    int j;
    int total_unik;

    if (nama_file == NULL || data == NULL) {
        return 0;
    }

    fp = fopen(nama_file, "wb");
    if (fp == NULL) {
        fprintf(stderr, "Error: gagal membuka file binari '%s' untuk ditulis.\n", nama_file);
        return 0;
    }

    /* 1. Tulis header [total_kata_unik] satu kali di awal file */
    total_unik = hitung_total_unik(data);
    if (fwrite(&total_unik, sizeof(int), 1, fp) != 1) {
        fclose(fp);
        return 0;
    }

    /* 2. Tulis setiap blok abjad 'a' sampai 'z' */
    for (i = 0; i < JUMLAH_ABJAD; i++) {
        char abjad = data->rak[i].abjad;
        int jumlah = data->rak[i].jumlah;

        if (fwrite(&abjad, sizeof(char), 1, fp) != 1) {
            fclose(fp);
            return 0;
        }
        if (fwrite(&jumlah, sizeof(int), 1, fp) != 1) {
            fclose(fp);
            return 0;
        }

        /* 3. Tulis tiap entri kata: [panjang_kata][kata][frekuensi] */
        for (j = 0; j < jumlah; j++) {
            int panjang = data->rak[i].daftar[j].panjang;
            int frekuensi = data->rak[i].daftar[j].frekuensi;
            const char *teks = data->rak[i].daftar[j].teks;

            if (fwrite(&panjang, sizeof(int), 1, fp) != 1) {
                fclose(fp);
                return 0;
            }
            if (panjang > 0) {
                if (fwrite(teks, sizeof(char), (size_t)panjang, fp) != (size_t)panjang) {
                    fclose(fp);
                    return 0;
                }
            }
            if (fwrite(&frekuensi, sizeof(int), 1, fp) != 1) {
                fclose(fp);
                return 0;
            }
        }
    }

    fclose(fp);
    return 1;
}