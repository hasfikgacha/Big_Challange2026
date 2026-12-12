#include <stdio.h>
#include <string.h>
#include "kata.h"

#define MAX_NAMA_FILE    256
#define FILE_BIN_DEFAULT "hasil.bin"

void tampilkan_menu(void);
int baca_pilihan(void);

void tampilkan_menu(void)
{
    printf("\nPilihan:\n");
    printf("1) Simpan luaran dalam file binari.\n");
    printf("2) Tampilkan maksimum n kata per abjad dari file binari.\n");
    printf("3) Cari kata (frekuensi dan peringkat).\n");
    printf("4) Selesai.\n");
    printf("Pilihan anda: ");
}

int baca_pilihan(void)
{
    char baris[64];
    int pilihan;
    char ekstra;

    if (fgets(baris, sizeof(baris), stdin) == NULL) {
        return 4;
    }
    /*
     * Validasi input bilangan bulat aman dengan fgets + sscanf ("%d %c").
     * Referensi sscanf: https://www.w3schools.com/c/ref_stdio_sscanf.php
     */
    if (sscanf(baris, "%d %c", &pilihan, &ekstra) != 1) {
        return -1;
    }
    return pilihan;
}

int main(int argc, char *argv[])
{
    DataKata data;
    char nama_file[MAX_NAMA_FILE];
    const char *nama_bin;
    size_t len;
    int binari_ada;
    int pilihan;
    int n;

    nama_bin = (argc >= 2 && argv[1][0] != '\0') ? argv[1] : FILE_BIN_DEFAULT;
    binari_ada = 0;

    printf("Masukkan nama file input (txt): ");
    if (fgets(nama_file, sizeof(nama_file), stdin) == NULL) {
        return 1;
    }

    len = strlen(nama_file);
    while (len > 0 && (nama_file[len - 1] == '\n' || nama_file[len - 1] == '\r')) {
        nama_file[--len] = '\0';
    }

    if (len == 0) {
        printf("Nama file tidak boleh kosong.\n");
        return 1;
    }

    init_data(&data);

    printf("Membaca dan memproses '%s'...\n", nama_file);
    if (!baca_file_input(nama_file, &data)) {
        bebaskan_data(&data);
        return 1;
    }

    urutkan_semua(&data);
    printf("Selesai memproses. Total kata unik: %d\n", hitung_total_unik(&data));

    do {
        tampilkan_menu();
        pilihan = baca_pilihan();

        switch (pilihan) {
            case 1:
                if (tulis_binari(nama_bin, &data)) {
                    binari_ada = 1;
                    printf("Data berhasil disimpan ke file binari '%s'.\n", nama_bin);
                }
                break;

            case 2:
                if (!binari_ada) {
                    printf("File binari belum ada. Menyimpan otomatis ke '%s'...\n", nama_bin);
                    if (!tulis_binari(nama_bin, &data)) {
                        break;
                    }
                    binari_ada = 1;
                }
                n = minta_nilai_n();
                if (n > 0) {
                    tampil_top_n(nama_bin, n);
                }
                break;

            case 3:
                if (!binari_ada) {
                    printf("File binari belum ada. Menyimpan otomatis ke '%s'...\n", nama_bin);
                    if (!tulis_binari(nama_bin, &data)) {
                        break;
                    }
                    binari_ada = 1;
                }
                cari_kata(nama_bin);
                break;

            case 4:
                printf("Program selesai.\n");
                break;

            default:
                printf("Pilihan tidak valid. Masukkan angka 1 sampai 4.\n");
                break;
        }
    } while (pilihan != 4);

    bebaskan_data(&data);
    return 0;
}