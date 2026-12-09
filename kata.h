#ifndef KATA_H
#define KATA_H

#define MAX_BARIS    16384
#define MAX_KATA     64
#define JUMLAH_ABJAD 26
#define MAX_N        20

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

/* parser.c (Diah) */
void ambil_body(const char *baris, int *dalam_body, char *hasil, int ukuran);
void bersihkan_teks(char *teks);
int proses_baris(const char *baris, int *dalam_body, DataKata *data);

/* sorter.c (Diah) */
int bandingkan_kata(const Kata *a, const Kata *b);
void urutkan_rak(Rak *r);
void urutkan_semua(DataKata *data);

/* data.c (Hasan) */
void init_data(DataKata *data);
int tambah_kata(DataKata *data, const char *kata);
int hitung_total_unik(const DataKata *data);
void bebaskan_data(DataKata *data);

/* binari.c (Hasan) */
int tulis_binari(const char *nama_bin, const DataKata *data);
int baca_binari(const char *nama_bin, DataKata *data);

/* menu.c (Hasan) */
int minta_nilai_n(void);
void tampil_top_n(const char *nama_bin, int n);
void cari_kata(const char *nama_bin);

#endif