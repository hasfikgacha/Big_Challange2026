#include <stdio.h>
#include <string.h>
#include "kata.h"

static void tambah_teks(char *hasil, int ukuran, const char *src, int len)
{
    int sekarang;
    int sisa;

    if (hasil == NULL || src == NULL || ukuran <= 1 || len <= 0) {
        return;
    }

    sekarang = (int)strlen(hasil);
    sisa = ukuran - sekarang - 2; /* sisakan 1 byte spasi + 1 byte '\0' */
    if (sisa <= 0) {
        return;
    }
    if (len > sisa) {
        len = sisa;
    }

    /* Referensi memcpy: https://en.cppreference.com/c/string/byte/memcpy */
    memcpy(hasil + sekarang, src, (size_t)len);
    hasil[sekarang + len] = ' ';
    hasil[sekarang + len + 1] = '\0';
}

void ambil_body(const char *baris, int *dalam_body, char *hasil, int ukuran)
{
    const char *pos;
    const char *p;

    if (baris == NULL || dalam_body == NULL || hasil == NULL || ukuran <= 0) {
        return;
    }

    hasil[0] = '\0';
    pos = baris;

    while (*pos != '\0') {
        if (*dalam_body == 0) {
            /*
             * Referensi strstr:
             * https://en.cppreference.com/c/string/byte/strstr
             * https://www.geeksforgeeks.org/cpp/strstr-in-ccpp/
             */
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
    int r;
    int w;
    unsigned char c;

    if (teks == NULL) {
        return;
    }

    /*
     * Teknik penghapusan karakter in-place menggunakan two-pointer (indeks r & w).
     * Referensi two-pointer:
     * https://www.geeksforgeeks.org/c/c-program-for-two-pointers-technique/
     */
    w = 0;
    for (r = 0; teks[r] != '\0'; r++) {
        c = (unsigned char)teks[r];

        if (c == '\'') {
            /* Hapus apostrof ASCII agar "Jum'at" -> "jumat" */
            continue;
        }
        if (c == 0xE2 &&
            (unsigned char)teks[r + 1] == 0x80 &&
            (unsigned char)teks[r + 2] == 0x99) {
            /* Hapus apostrof UTF-8 (’) agar "Jum’at" -> "jumat" */
            r += 2;
            continue;
        }

        if (c >= 'A' && c <= 'Z') {
            teks[w++] = (char)(c - 'A' + 'a');
        } else if (c >= 'a' && c <= 'z') {
            teks[w++] = (char)c;
        } else {
            teks[w++] = ' ';
        }
    }
    teks[w] = '\0';
}

int proses_baris(const char *baris, int *dalam_body, DataKata *data)
{
    char body[MAX_BARIS + 2];
    char *token;
    int jumlah;

    if (baris == NULL || dalam_body == NULL || data == NULL) {
        return 0;
    }

    jumlah = 0;

    ambil_body(baris, dalam_body, body, (int)sizeof(body));
    bersihkan_teks(body);

    /*
     * Referensi strtok:
     * https://en.cppreference.com/c/string/byte/strtok
     * https://www.geeksforgeeks.org/cpp/strtok-strtok_r-functions-c-examples/
     */
    token = strtok(body, " \t\r\n");
    while (token != NULL) {
        if (strlen(token) >= 4) {
            tambah_kata(data, token);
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

    if (nama_file == NULL || data == NULL) {
        return 0;
    }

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