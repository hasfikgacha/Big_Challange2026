#include <stdlib.h>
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