#include <stdio.h>
#include <string.h>
#include "kata.h"

int main(void)
{
    DataKata data;

    memset(&data, 0, sizeof(data));
    baca_file_input("uji.txt", &data);
    urutkan_semua(&data);
    return 0;
}