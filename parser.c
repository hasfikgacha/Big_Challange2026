#include <stdio.h>
#include "kata.h"

int baca_file_input(const char *nama_file)
{
    FILE *fp;
    char baris[MAX_BARIS];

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