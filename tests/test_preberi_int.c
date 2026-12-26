#include <assert.h>

#include <stdio.h>

int preberi_int(FILE *datoteka);
#include "nevronska_mreza.h"

void test_preberi_int(void)
{
    // Priprava okolja 🗺️
    FILE *dat = fopen("test.txt", "w");

    if (dat == NULL)
        assert(0);

    fprintf(dat, "5\n");
    fprintf(dat, "6\n");
    fprintf(dat, "7\n");
    fprintf(dat, "8\n");
    fclose(dat);

    // Testiranje 🧻
    dat = fopen("test.txt", "r");
    assert(preberi_int(dat) == 5);
    assert(preberi_int(dat) == 6);
    assert(preberi_int(dat) == 7);
    assert(preberi_int(dat) == 8);
    fclose(dat);

    remove("test.txt");
}

int main(void)
{
    test_preberi_int();
}