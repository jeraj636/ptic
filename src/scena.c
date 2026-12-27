#include <math.h>

#include "scena.h"

Scena *scena_inicializiraj(size_t max_kokosi, size_t st_kokosi, size_t max_lisic, size_t st_lisic, int seme, const Zival_vrsta *kokos, const Zival_vrsta *lisica, Zemljevid_opisovalec opisovalec)
{
    srand(seme);
    if (max_kokosi < st_kokosi || max_lisic < st_lisic || kokos == NULL || lisica == NULL)
        return NULL;

    // Ustvarimo polje
    Scena *nova_scena = (Scena *)malloc(sizeof(Scena));
    if (nova_scena == NULL)
        return NULL;
    // Nastavljanje vrednosti
    nova_scena->max_st_kokosi = max_kokosi;
    nova_scena->max_st_lisic = max_lisic;

    nova_scena->kokos = kokos;
    nova_scena->lisica = lisica;

    // Ustvarimo tabeli kazalcev (lisica & kokosi) velikosti max_st??
    nova_scena->kokosi = (Zival **)malloc(sizeof(Zival *) * nova_scena->max_st_kokosi);
    nova_scena->lisice = (Zival **)malloc(sizeof(Zival *) * nova_scena->max_st_lisic);

    if (nova_scena->kokosi == NULL || nova_scena->lisice == NULL) // Nekaj se je zalomilo
    {
        free(nova_scena->kokosi);
        free(nova_scena->lisice);
        free(nova_scena);
        return NULL;
    }

    // Nastavljanje vrednosti polja
    for (size_t i = 0; i < nova_scena->max_st_kokosi; i++)
    {
        nova_scena->kokosi[i] = NULL;
    }
    for (size_t i = 0; i < nova_scena->max_st_lisic; i++)
    {
        nova_scena->lisice[i] = NULL;
    }

    for (size_t i = 0; i < st_kokosi; i++)
    {
        nova_scena->kokosi[i] = zival_inicializiraj_nakljucno(nova_scena->kokos, vec2_inicializiraj(cos(rand()), sin(rand())));
        nova_scena->kokosi[i]->smer = vec2_inicializiraj(cos(rand()), sin(rand()));
    }

    for (size_t i = 0; i < st_lisic; i++)
    {
        nova_scena->lisice[i] = zival_inicializiraj_nakljucno(nova_scena->lisica, vec2_inicializiraj(cos(rand()), sin(rand())));
        nova_scena->lisice[i]->smer = vec2_inicializiraj(cos(rand()), sin(rand()));
    }
    nova_scena->zemljevid = zemljevid_inicializiraj(100, 100, 1000, 1000);

    if (nova_scena->zemljevid == NULL)
    {
        free(nova_scena->kokosi);
        free(nova_scena->lisice);
        free(nova_scena);
        return NULL;
    }

    zemljevid_generiraj(nova_scena->zemljevid, seme, opisovalec);

    // Vrnemo strukturo
    return nova_scena;
}

int scena_unici(Scena *scena)
{
    if (scena == NULL)
        return -1;

    free(scena->kokosi);
    free(scena->lisice);
    free(scena);
    return 0;
}
void simuliraj_na_seznamu(Zival **zivalce, size_t n, Scena *scena)
{
    for (size_t i = 0; i < n; i++)
    {
        Zival *zival = zivalce[i];
        if (zival == NULL)
            continue;

        Zival_mozne_akcije mozne_akcije;
        zival_poglej(zival, scena);
        // zival_pomisli(&mozne_akcije, zival);
        // zival_naredi_akcijo(zival, &mozne_akcije, scena);
        /*
        if (0 != zival_ali_si_se_ziva(zival))
        {
            zival_unici(zival);
            scena->kokosi[i] == NULL;
        }
        */
    }
}
void simuliraj(Scena *scena)
{
    // Za vsako kokos 🐔
    simuliraj_na_seznamu(scena->kokosi, scena->max_st_kokosi, scena);
    simuliraj_na_seznamu(scena->lisice, scena->max_st_lisic, scena);
}