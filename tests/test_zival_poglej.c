#include <assert.h>
#include <stdio.h>

#include "pomagac.h"

#include "zival_vrsta.h"
#include "scena.h"

void test_poglej()
{
    const char *ime_dat = "test.zival";
    // Ustvarjanje datoteke
    FILE *datoteka = fopen(ime_dat, "w");
    fprintf(datoteka, "%f\n", 0.0);
    fprintf(datoteka, "%f\n", 0.0);
    fprintf(datoteka, "%f\n", 0.0);
    fprintf(datoteka, "%f\n", 10.0); // max razdalja
    fprintf(datoteka, "%f\n", 1.0);  // fow v radianih
    fclose(datoteka);

    // Preberemo vrsto
    Zival_vrsta *vrsta_kokos = zival_vrsta_inicializiraj(ime_dat);

    Zemljevid_opisovalec opisovalec = {
        .intervali = {
            {0.0f, 0.25f},  // 💧
            {0.25f, 0.65f}, // ⏳
            {0.65f, 0.84f}, // 🌿
            {0.84f, 0.9f},  // 🏠
            {0.9f, 1.0f},   // 🚫
        }};

    // Naredimo neki kao sceno
    Scena *sc = scena_inicializiraj(5, 1, 5, 1, 100, vrsta_kokos, vrsta_kokos, opisovalec);
    Zival *lisica = sc->lisice[0];
    Zival *kokos = sc->kokosi[0];

    assert(NULL != lisica);
    assert(NULL != kokos);

    // Nastavljanje pozicije
    lisica->fizika.pozicija = vec2_inicializiraj(10, 5);
    kokos->fizika.pozicija = vec2_inicializiraj(10, 0);

    kokos->smer = vec2_inicializiraj(0, 1);
    lisica->smer = vec2_inicializiraj(0, 1);

    // Kokos bo pogledala
    zival_poglej(kokos, sc);

    // Morala bi videti lisico
    int ali_vidim_lisico = 0;
    for (size_t i = 0; i < 16; i++)
    {
        if (kokos->vid.zaznave[i].razdalja[ZIVAL_OBJEKT_LISICA] >= 0)
            ali_vidim_lisico = 1;
    }
    assert(ali_vidim_lisico);

    // Zdaj lisico pomeknemo ven iz vidnega polja
    lisica->fizika.pozicija = vec2_inicializiraj(10, 11);
    zival_poglej(kokos, sc);
    ali_vidim_lisico = 0;
    for (size_t i = 0; i < 16; i++)
    {
        if (kokos->vid.zaznave[i].razdalja[ZIVAL_OBJEKT_LISICA] >= 0)
            ali_vidim_lisico = 1;
    }
    assert(!ali_vidim_lisico);

    zival_poglej(lisica, sc);
    int ali_vidim_kokos = 0;
    for (size_t i = 0; i < 16; i++)
    {
        if (lisica->vid.zaznave[i].razdalja[ZIVAL_OBJEKT_KOKOS] >= 0)
            ali_vidim_kokos = 1;
    }
    assert(!ali_vidim_kokos);

    // Lisica se obrne in pomakne navzgor, morala bi videti kokoš
    lisica->smer = vec2_inicializiraj(0, -1.0);
    lisica->fizika.pozicija = vec2_inicializiraj(10, 5);
    zival_poglej(lisica, sc);
    zival_vrsta_unici(vrsta_kokos);

    ali_vidim_kokos = 0;
    for (size_t i = 0; i < 16; i++)
    {
        if (lisica->vid.zaznave[i].razdalja[ZIVAL_OBJEKT_KOKOS] >= 0)
            ali_vidim_kokos = 1;
    }
    assert(ali_vidim_kokos);
    // Unicimo datoteko
    remove(ime_dat);
}

int main(void)
{
    test_poglej();
}