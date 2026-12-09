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

void bersihkan_teks(char *teks)
{
    int i;
    unsigned char c;

    for (i = 0; teks[i] != '\0'; i++) {
        c = (unsigned char)teks[i];
        if (c >= 'A' && c <= 'Z') {
            teks[i] = (char)(c - 'A' + 'a');
        } else if (c >= 'a' && c <= 'z') {
            teks[i] = (char)c;
        } else {
            teks[i] = ' ';
        }
    }
}

int proses_baris(const char *baris, int *dalam_body, DataKata *data)
{
    char body[MAX_BARIS];
    char *token;
    int jumlah;

    (void)data;
    jumlah = 0;

    ambil_body(baris, dalam_body, body, MAX_BARIS);
    bersihkan_teks(body);

    token = strtok(body, " \t\r\n");
     while (token != NULL) {
        if (strlen(token) >= 4) {
            printf("TOKEN: %s\n", token);
            jumlah++;
        }
        token = strtok(NULL, " \t\r\n");
    }
    return jumlah;
}

int baca_file_input(const char *nama_file, DataKata *data)
{
    FILE *fp;
    char baris[MAX_BARIS];
    int dalam_body;

    fp = fopen(nama_file, "r");
    if (fp == NULL) {
        printf("File %s tidak ditemukan.\n", nama_file);
        return 0;
    }

    dalam_body = 0;
    while (fgets(baris, MAX_BARIS, fp) != NULL) {
        proses_baris(baris, &dalam_body, data);
    }

    fclose(fp);
    return 1;
}