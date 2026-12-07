#include <stdio.h>
#include <string.h>
#include "kata.h"

static void tambah_teks(char *hasil, int ukuran, const char *src, int len)
{
    int sekarang;

    sekarang = (int)strlen(hasil);
    if (sekarang + len + 2 > ukuran) {
        return;
    }
    memcpy(hasil + sekarang, src, len);
    hasil[sekarang + len] = ' ';
    hasil[sekarang + len + 1] = '\0';
}

void ambil_body(const char *baris, int *dalam_body, char *hasil, int ukuran)
{
    const char *pos;
    const char *p;

    hasil[0] = '\0';
    pos = baris;

    while (*pos != '\0') {
        if (*dalam_body == 0) {
            p = strstr(pos, "<body>");
            if (p == NULL) {
                break;
            }
            pos = p + 6;
            *dalam_body = 1;
        } else {
            p = strstr(pos, "</body>");
            if (p == NULL) {
                tambah_teks(hasil, ukuran, pos, (int)strlen(pos));
                break;
            }
            tambah_teks(hasil, ukuran, pos, (int)(p - pos));
            pos = p + 7;
            *dalam_body = 0;
        }
    }
}

int baca_file_input(const char *nama_file, DataKata *data)
{
    FILE *fp;
    char baris[MAX_BARIS];

    (void)data;

    fp = fopen(nama_file, "r");
    if (fp == NULL) {
        printf("File %s tidak ditemukan.\n", nama_file);
        return 0;
    }

    while (fgets(baris, MAX_BARIS, fp) != NULL) {
        printf("%s", baris);
    }

    fclose(fp);
    return 1;
}