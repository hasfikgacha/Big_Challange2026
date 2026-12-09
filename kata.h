#ifndef KATA_H
#define KATA_H

#define MAX_BARIS    8192
#define MAX_KATA     100
#define JUMLAH_ABJAD 26

typedef struct {
    char teks[MAX_KATA];
    int panjang;
    int frekuensi;
} Kata;

typedef struct {
    char abjad;
    Kata *daftar;
    int jumlah;
    int kapasitas;
} RakAbjad;

typedef struct {
    RakAbjad rak[JUMLAH_ABJAD];
    int total_unik;
} DataKata;

int baca_file_input(const char *nama_file);

/* data.c */
void init_data(DataKata *data);
void bebaskan_data(DataKata *data);
int tambah_kata(DataKata *data, const char *kata_baru);
int hitung_total_unik(const DataKata *data);

/* binari.c */
int tulis_binari(const char *nama_file, const DataKata *data);
int baca_binari(const char *nama_file, DataKata *data);

#endif