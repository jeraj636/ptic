#ifndef DATOTEKA_H
#define DATOTEKA_H
#include <stdlib.h>
#include <stdio.h>

int preveri_koncnico_datoteke(const char *dototeka_pot, const char *koncnica);

int preberi_int(FILE *datoteka);

float preberi_float(FILE *datoteka);
#endif