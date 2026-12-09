#include <string.h>
#include "kata.h"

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