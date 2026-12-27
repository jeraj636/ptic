#include "datoteka.h"

#include <string.h>

int preveri_koncnico_datoteke(const char *dototeka_pot, const char *koncnica)
{
    const char *koncnica_dat = strrchr(dototeka_pot, '.');
    return strcmp(koncnica, koncnica_dat);
}

int preberi_int(FILE *datoteka)
{
    char vrstica[50];
    if (fgets(vrstica, 50, datoteka))
    {
        // Trim
        while (vrstica[strlen(vrstica) - 1] == '\n')
            vrstica[strlen(vrstica) - 1] = '\0';

        return atoi(vrstica);
    }
    return 0;
}

float preberi_float(FILE *datoteka)
{
    char vrstica[50];
    if (fgets(vrstica, 50, datoteka))
    {
        // Trim
        while (vrstica[strlen(vrstica) - 1] == '\n')
            vrstica[strlen(vrstica) - 1] = '\0';

        return atof(vrstica);
    }
    return 0;
}