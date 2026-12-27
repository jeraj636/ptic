#include <assert.h>
#include <stdio.h>

#include "pomagac.h"

#include "zival_vrsta.h"

void test_vrsta()
{
    const char *ime_dat = "test.zival";
    // Ustvarjanje datoteke
    FILE *datoteka = fopen(ime_dat, "w");
    fprintf(datoteka, "%f\n", 5.0);
    fprintf(datoteka, "%f\n", 6.7);
    fprintf(datoteka, "%f\n", 100.0);
    fprintf(datoteka, "%f\n", 0.5);
    fprintf(datoteka, "%f\n", 90.0);
    fclose(datoteka);

    // Preberemo vrsto

    // Lažno branje
    Zival_vrsta *vrsta = zival_vrsta_inicializiraj("neki.ttttt");
    assert(NULL == vrsta);
    // Dejansko branje
    vrsta = zival_vrsta_inicializiraj(ime_dat);

    // Preverimo vrsto
    assert(float_cmp(vrsta->fizika.masa, 5.0));
    assert(float_cmp(vrsta->fizika.max_hitrost, 6.7));
    assert(float_cmp(vrsta->fizika.max_moc, 100));
    assert(!float_cmp(vrsta->vid.max_razdalja, 100));
    assert(float_cmp(vrsta->vid.max_razdalja, 0.5));
    assert(float_cmp(vrsta->vid.fow, 90));

    // Unicimo vrsto
    zival_vrsta_unici(vrsta);
    // Unicimo datoteko
    remove(ime_dat);
}

int main(void)
{
    test_vrsta();
}