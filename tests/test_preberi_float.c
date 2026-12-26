#include <assert.h>

#include <stdio.h>
#include <math.h>

float preberi_float(FILE *datoteka);
#include "nevronska_mreza.h"

#define EPS 1e-5f

void test_preberi_float(void)
{
    // Priprava okolja 🗺️
    FILE *dat = fopen("aaa.txt", "w");

    if (dat == NULL)
        assert(0);

    fprintf(dat, "5.0\n");
    fprintf(dat, "6.7\n");
    fprintf(dat, "7.6\n");
    fprintf(dat, "8.67\n");
    fclose(dat);

    // Testiranje 🧻
    dat = fopen("aaa.txt", "r");

    assert(fabs(preberi_float(dat) - 5.0) < EPS);
    assert(fabs(preberi_float(dat) - 6.7) < EPS);
    assert(fabs(preberi_float(dat) - 7.6) < EPS);
    assert(fabs(preberi_float(dat) - 8.67) < EPS);

    fclose(dat);

    remove("aaa.txt");
}

int main(void)
{
    test_preberi_float();
}