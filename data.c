#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "kata.h"

void init_data(DataKata *data)
{
    int i;

    if (data == NULL) {
        return;
    }

    for (i = 0; i < JUMLAH_ABJAD; i++) {
        data->rak[i].abjad = (char)('a' + i);
        data->rak[i].daftar = NULL;
        data->rak[i].jumlah = 0;
        data->rak[i].kapasitas = 0;
    }
    data->total_unik = 0;
}

void bebaskan_data(DataKata *data)
{
    int i;

    if (data == NULL) {
        return;
    }

    for (i = 0; i < JUMLAH_ABJAD; i++) {
        free(data->rak[i].daftar);
        data->rak[i].daftar = NULL;
        data->rak[i].jumlah = 0;
        data->rak[i].kapasitas = 0;
    }
    data->total_unik = 0;
}

int tambah_kata(DataKata *data, const char *kata_baru)
{
    int idx;
    int i;
    int kapasitas_baru;
    RakAbjad *rak;
    Kata *temp;
    Kata *entri_baru;

    if (data == NULL || kata_baru == NULL) {
        return 0;
    }

    /* Pastikan kata diawali huruf kecil a - z */
    if (kata_baru[0] < 'a' || kata_baru[0] > 'z') {
        return 0;
    }

    idx = kata_baru[0] - 'a';
    rak = &data->rak[idx];

    /* 1. Cek apakah kata sudah ada di rak abjad ini */
    for (i = 0; i < rak->jumlah; i++) {
        if (strcmp(rak->daftar[i].teks, kata_baru) == 0) {
            rak->daftar[i].frekuensi++;
            return 1;
        }
    }

    /* 2. Jika kapasitas rak penuh, perluas memori dengan realloc */
    if (rak->jumlah >= rak->kapasitas) {
        kapasitas_baru = (rak->kapasitas == 0) ? 16 : rak->kapasitas * 2;
        temp = (Kata *)realloc(rak->daftar, (size_t)kapasitas_baru * sizeof(Kata));
        if (temp == NULL) {
            fprintf(stderr, "Error: gagal mengalokasikan memori untuk rak '%c'.\n", rak->abjad);
            return 0;
        }
        rak->daftar = temp;
        rak->kapasitas = kapasitas_baru;
    }

    /* 3. Masukkan kata baru pada indeks terakhir */
    entri_baru = &rak->daftar[rak->jumlah];
    strncpy(entri_baru->teks, kata_baru, MAX_KATA - 1);
    entri_baru->teks[MAX_KATA - 1] = '\0';
    entri_baru->panjang = (int)strlen(entri_baru->teks);
    entri_baru->frekuensi = 1;

    rak->jumlah++;
    data->total_unik++;

    return 1;
}

int hitung_total_unik(const DataKata *data)
{
    int i;
    int total = 0;

    if (data == NULL) {
        return 0;
    }

    for (i = 0; i < JUMLAH_ABJAD; i++) {
        total += data->rak[i].jumlah;
    }

    return total;
}