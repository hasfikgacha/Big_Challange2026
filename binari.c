#include <stdio.h>
#include <stdlib.h>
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
        /* Referensi stderr: https://en.cppreference.com/c/io/std_streams */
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
        char abjad = (char)('a' + i);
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
            const char *teks = data->rak[i].daftar[j].kata;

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

int baca_binari(const char *nama_file, DataKata *data)
{
    FILE *fp;
    int i;
    int j;
    int total_unik;

    if (nama_file == NULL || data == NULL) {
        return 0;
    }

    init_data(data);

    fp = fopen(nama_file, "rb");
    if (fp == NULL) {
        fprintf(stderr, "Error: gagal membuka file binari '%s' untuk dibaca.\n", nama_file);
        return 0;
    }

    /* 1. Baca header [total_kata_unik] */
    if (fread(&total_unik, sizeof(int), 1, fp) != 1 || total_unik < 0) {
        fclose(fp);
        return 0;
    }
    data->total_unik = total_unik;

    /* 2. Baca setiap blok abjad 'a' sampai 'z' */
    for (i = 0; i < JUMLAH_ABJAD; i++) {
        char abjad;
        int jumlah;
        Rak *rak;

        if (fread(&abjad, sizeof(char), 1, fp) != 1 ||
            fread(&jumlah, sizeof(int), 1, fp) != 1) {
            fclose(fp);
            bebaskan_data(data);
            return 0;
        }

        if (abjad != (char)('a' + i) || jumlah < 0) {
            fclose(fp);
            bebaskan_data(data);
            return 0;
        }

        rak = &data->rak[i];
        rak->jumlah = 0;
        rak->kapasitas = jumlah;

        if (jumlah > 0) {
            /*
             * Alokasi memori dinamis sesuai jumlah kata pada rak abjad.
             * Referensi malloc (Dynamic Memory Allocation):
             * https://www.geeksforgeeks.org/c/dynamic-memory-allocation-in-c-using-malloc-calloc-free-and-realloc/
             */
            rak->daftar = (Kata *)malloc((size_t)jumlah * sizeof(Kata));
            if (rak->daftar == NULL) {
                fprintf(stderr, "Error: gagal mengalokasikan memori saat membaca rak '%c'.\n", abjad);
                fclose(fp);
                bebaskan_data(data);
                return 0;
            }
        }

        /* 3. Baca tiap entri kata: [panjang_kata][kata][frekuensi] */
        for (j = 0; j < jumlah; j++) {
            int panjang;
            int frekuensi;
            Kata *entri = &rak->daftar[j];

            if (fread(&panjang, sizeof(int), 1, fp) != 1 ||
                panjang < 0 || panjang >= MAX_KATA) {
                fclose(fp);
                bebaskan_data(data);
                return 0;
            }

            if (panjang > 0) {
                if (fread(entri->kata, sizeof(char), (size_t)panjang, fp) != (size_t)panjang) {
                    fclose(fp);
                    bebaskan_data(data);
                    return 0;
                }
            }
            entri->kata[panjang] = '\0';

            if (fread(&frekuensi, sizeof(int), 1, fp) != 1 || frekuensi < 0) {
                fclose(fp);
                bebaskan_data(data);
                return 0;
            }

            entri->panjang = panjang;
            entri->frekuensi = frekuensi;
            rak->jumlah++;
        }
    }

    fclose(fp);
    return 1;
}