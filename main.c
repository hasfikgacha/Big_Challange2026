#include <stdio.h>
#include "kata.h"

int main(void)
{
    DataKata data;

    baca_file_input("uji.txt", &data);
    return 0;
}