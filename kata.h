#ifndef KATA_H
#define KATA_H

#define MAX_BARIS 16384
#define MAX_KATA 64
#define JUMLAH_ABJAD 26

typedef struct {
    char kata[MAX_KATA];
    int panjang;
    int frekuensi;
} Kata;

typedef struct {
    Kata *daftar;
    int jumlah;
    int kapasitas;
} Rak;

typedef struct {
    Rak rak[JUMLAH_ABJAD];
    int total_unik;
} DataKata;

int baca_file_input(const char *nama_file, DataKata *data);

#endif