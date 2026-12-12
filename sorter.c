#include <string.h>
#include "kata.h"

/*
 * Fungsi pembanding multi-kriteria (frekuensi menurun, lalu alfabetis menaik).
 * Referensi pola fungsi komparator:
 * https://www.geeksforgeeks.org/c/comparator-function-of-qsort-in-c/
 */
int bandingkan_kata(const Kata *a, const Kata *b)
{
    if (a->frekuensi > b->frekuensi) {
        return -1;
    }
    if (a->frekuensi < b->frekuensi) {
        return 1;
    }
    return strcmp(a->kata, b->kata);
}

/*
 * Algoritma Insertion Sort untuk mengurutkan elemen pada satu rak abjad.
 * Referensi Insertion Sort:
 * https://www.geeksforgeeks.org/c/c-program-for-insertion-sort/
 */
void urutkan_rak(Rak *r)
{
    int i;
    int j;
    Kata temp;

    for (i = 1; i < r->jumlah; i++) {
        temp = r->daftar[i];
        j = i - 1;
        while (j >= 0 && bandingkan_kata(&r->daftar[j], &temp) > 0) {
            r->daftar[j + 1] = r->daftar[j];
            j--;
        }
        r->daftar[j + 1] = temp;
    }
}

void urutkan_semua(DataKata *data)
{
    int i;

    for (i = 0; i < JUMLAH_ABJAD; i++) {
        urutkan_rak(&data->rak[i]);
    }
}