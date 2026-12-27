#ifndef SCENA_H
#define SCENA_H

#include "zival.h"
#include "zemljevid.h"

/*
 * ============================================================
 * PRIMER(i) UPORABE 🗺️
 * ============================================================
 */
#if 0

const char *ime_dat = "test.zival";

// Branje iz datoteke
Scena *scena = scena_inicializiraj(50,10,1);

// Sproščanje pomnilnika
scena_unici(scena);

#endif
typedef struct Zival Zival;
typedef struct Scena
{
    Zemljevid *zemljevid;

    size_t max_st_kokosi;
    size_t max_st_lisic;
    Zival **kokosi;
    Zival **lisice;
    const Zival_vrsta *kokos;
    const Zival_vrsta *lisica;
} Scena;

/*
 * Ustvari, kokosi in lisice, glede na seme generira zamljevid + nevronske mreže
@param max_kokosi maksimalno število kokoši
@param st_kokosi število kokoši na začetku
@param max_lisic maksimalno število lisic
@param st_lisic število lisic na zacetku
@param semme število za srand
! vnre NULL, ko se kaj zatakne
*/
Scena *scena_inicializiraj(size_t max_kokosi, size_t st_kokosi, size_t max_lisic, size_t st_lisic, int seme, const Zival_vrsta *kokos, const Zival_vrsta *lisica, Zemljevid_opisovalec opisovalec);
/*
* 🆓 Sprosti pomnilnik živalske vrste
@param scena, kazalec, do strukture, ki je za sprostiti
! vrne -1, ko se nekaj zatakne
*/
int scena_unici(Scena *scena);

/*
 * 🏃 V sceni naredi korak simulacije
Pri vsaki živlai se požene:
zival_poglej
zival_pomisli
zival_naredi_akcijo
zival_ali_si_se_ziva
*/
void simuliraj(Scena *scena);

#endif