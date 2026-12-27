#ifndef MREZA_H
#define MREZA_H

#include <stddef.h>

/*
 * ============================================================
 * PRIMER(i) UPORABE 🗺️
 * ============================================================
 */

// * Osnovna uporaba + treniranje
#if 0
#include <stdio.h>
#include <stdlib.h>

//* Ustvari, trenira in uporabi nevronosko mrežo logični NOT
/*
1 ->> 0
in
0 ->> 1
*/

// Ustvarjanje opisovalca nevronske mreže
unsigned int opisovalec_nm[] = {1, 3, 3, 1};

// 🤓 Nastavljanje parametrov nm
float eta = 0.3;
float alfa = 0.5;

// Inicializacija nevronske mreže
Nevronska_mreza *nevronska_mreza = nevronska_mreza_inicializiraj(opisovalec_nm, 4, eta, alfa);

if (nevronska_mreza == NULL) // Preverjanje inicializacije
{
    printf("Inicializacija nevronske mreže ni uspela\n");
    return 0;
}

// Inicializacija izhodov
Nevronska_mreza_izhod izhod = nevronska_mreza_izhod_inicializiraj(nevronska_mreza);
Nevronska_mreza_izhod privakovan_izhod = nevronska_mreza_izhod_inicializiraj(nevronska_mreza); /* Izhod uporabljen za treniranje*/

// Treniranje nevronske mreze
srand(67);
for (size_t i = 0; i < 1000; i++)
{
    // Vhod nevronske mreže ⬅️
    float v = (float)((int)(2 * rand() / ((float)RAND_MAX + 1.0f))); // vrne  0 ali 1

    // Pričakovan izhod ➡️
    float r = fabs(v - 1);
    float vhodi[1] = {v};

    // Nastavljanje pričakovanega izhoda
    privakovan_izhod.izhodi[0] = r;

    nevronska_mreza_pozeni(vhodi, 1, nevronska_mreza, &izhod);
    nevronska_mreza_vzvratna_propaganda(nevronska_mreza, privakovan_izhod); // 🤓 učni korak al neki
}

// Uporaba nevronske mreže
srand(100);
for (int i = 0; i < 1000; i++)
{
    float v = (float)((int)(2 * rand() / ((float)RAND_MAX + 1.0f))); // vrne  0 ali 1
    float r = fabs(v - 1);

    float vhodi[1] = {v};

    nevronska_mreza_pozeni(vhodi, 1, nevronska_mreza, &izhod);
    assert(roundf(izhod.izhodi[0]) == r); // Preverjanje ali se je naučila
}

// 🆓 Sprostitev virov
nevronska_mreza_izhod_unici(&privakovan_izhod);
nevronska_mreza_izhod_unici(&izhod);
nevronska_mreza_unici(nevronska_mreza);
#endif

// * Shranjevanje nevronske mreže v datoteko
#if 0
#include <stdio.h>
#include <stdlib.h>

// Ustvarjanje opisovalca nevronske mreže
unsigned int opisovalec_nm[] = {1, 3, 3, 1};

// 🤓 Nastavljanje parametrov nm
float eta = 0.3;
float alfa = 0.5;

// Inicializacija nevronske mreže
Nevronska_mreza *nevronska_mreza = nevronska_mreza_inicializiraj(opisovalec_nm, 4, eta, alfa);

if (nevronska_mreza == NULL) // Preverjanje inicializacije
{
    printf("Inicializacija nevronske mreže ni uspela\n");
    return 0;
}
// Operacije z nevronsko mrezo

// * 📁 Shranjevanje v datoteko
const char *pot_do_datoteke = "nevronska_mreza.nm";
if (0 == nevronska_mreza_shrani_v_datoteko(nevronska_mreza, pot_do_datoteke))
{
    // Shranjevanje je uspeno
}

// 🆓 Sprostitev virov
nevronska_mreza_unici(nevronska_mreza);
#endif

// * Nalaganje nevronske mreža 🧠 id datoteke 📁
#if 0
#include <stdio.h>
#include <stdlib.h>

const char *pot_do_datoteke = "nevronska_mreza.nm";

// Inicializacija nevronske mreže
Nevronska_mreza *nevronska_mreza = nevronska_mreza_inicializiraj_iz_datoteke(pot_do_datoteke);

if (nevronska_mreza == NULL) // Preverjanje inicializacije
{
    printf("Inicializacija nevronske mreže ni uspela\n");
    return 0;
}

// 🆓 Sprostitev virov
nevronska_mreza_unici(nevronska_mreza);
#endif

typedef struct Nevronska_mreza_izhod
{
    size_t st_izhodov;
    float *izhodi;
} Nevronska_mreza_izhod;

typedef struct Nevron
{
    float vr;
    size_t st_utezi;
    float *utezi;
    float *prejsnji_delta;
    float gradient;
} Nevron;

typedef struct Plast
{
    size_t st_nevronov;
    Nevron *nevroni;
} Plast;

typedef struct Nevronska_mreza
{
    size_t st_plasti;
    Plast *plasti;
    float eta;
    float alfa;
} Nevronska_mreza;

/*
 * Nevronska mreža 🧠
@param nevronska_mreza_opisovalec unsigned int seznam, kjer število predstavlja št nevronov na posamezni plasti
@param n število plasti
 */
Nevronska_mreza *nevronska_mreza_inicializiraj(const unsigned int *nevronska_mreza_opisovalec, unsigned int n, float eta, float alfa);

/*
 * naloži in inicializira nevronsko mrežo 🧠 iz datoteke 📁
@param dototeka_pot pot do datoteke, ki hrani podatke o nevronski mreži
! vnre NULL, ko se kaj zatakne
 */
Nevronska_mreza *nevronska_mreza_inicializiraj_iz_datoteke(const char *dototeka_pot);

/*
 * shrani nevronsko mrežo 🧠 v datoteko 📁
@param nevronska_mreza, 🧠 nevronska mreža, ki jo želimo shraniti
@param dototeka_pot pot do datoteke, v katero se shranijo podatki nevronske mreže
! vrne -1, ko se nekaj zatakne
 */
int nevronska_mreza_shrani_v_datoteko(const Nevronska_mreza *nevronska_mreza, const char *dototeka_pot);

/*
 * 🆓 Sprosti pomnilnik
! vrne -1, ko se nekaj zatakne
*/
int nevronska_mreza_unici(Nevronska_mreza *nevronska_mreza);

/*
 * 🏃 Pozene algiritem odlocanja al neki
@param vhodi tabela vhodnih vrednosti
@param n s vhodnih vrednosti
@param mreza nevronska mreža
@param izhod izhodni podatki nevronske mreze
! vrne -1, ko se nekaj zatakne
*/
int nevronska_mreza_pozeni(const float *vhodi, unsigned int n, Nevronska_mreza *mreza, Nevronska_mreza_izhod *izhod);

/*
* 🔄 Backtracking algoritem, ki popravi uteži nevronske mreže glede na pricakovan_izhod
@param nevronska_mreza nevronska mreža, ki jo treniramo
@param pricakovan_izhod pravilen izhod, ki bi ga morala nevronska mreža vrniti
! vrne -1, ko se nekaj zatakne
*/
int nevronska_mreza_vzvratna_propaganda(Nevronska_mreza *nevronska_mreza, const Nevronska_mreza_izhod pricakovan_izhod);

/*
 * 🐋 Inicializira novo nevronsko mrežo, katere uteži nastavi na (a+b)/2
@param a prva vhodna nevronska mreza
@param b druga vhodna nevronska mreza
! vrne NULL, ko se nekaj zatakne
*/
Nevronska_mreza *nevronska_mreza_povprecje(Nevronska_mreza *a, Nevronska_mreza *b);

// Nevronska_mreza_izhod
Nevronska_mreza_izhod nevronska_mreza_izhod_inicializiraj(const Nevronska_mreza *nevronska_mreza);

/*
 * 🆓 Sprosti pomnilnik
! vrne -1, ko se nekaj zatakne
*/
int nevronska_mreza_izhod_unici(Nevronska_mreza_izhod *nevronska_mreza_izhod);

#endif