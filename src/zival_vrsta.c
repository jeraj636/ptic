#include "zival_vrsta.h"

#include <stdio.h>

#include "datoteka.h"

Zival_vrsta *zival_vrsta_inicializiraj(const char *pot_do_datoteke)
{
    // Odpiranje datoteke
    // 👀 preverjanje koncnice
    if (0 != preveri_koncnico_datoteke(pot_do_datoteke, ".zival"))
        return NULL;

    FILE *datoteka_vrste = fopen(pot_do_datoteke, "r");

    // Razervacija pomnilnika za vrsto
    Zival_vrsta *nova_vrsta = (Zival_vrsta *)malloc(sizeof(Zival_vrsta));
    if (nova_vrsta == NULL)
    {
        fclose(datoteka_vrste);
        return NULL;
    }
    // Branje podatkov o vrsti
    nova_vrsta->fizika.masa = preberi_float(datoteka_vrste);
    nova_vrsta->fizika.max_hitrost = preberi_float(datoteka_vrste);
    nova_vrsta->fizika.max_moc = preberi_float(datoteka_vrste);
    nova_vrsta->vid.max_razdalja = preberi_float(datoteka_vrste);
    nova_vrsta->vid.fow = preberi_float(datoteka_vrste);

    fclose(datoteka_vrste);
    return nova_vrsta;
}
int zival_vrsta_unici(Zival_vrsta *zival_vrsta)
{
    free(zival_vrsta);
    return 0;
}