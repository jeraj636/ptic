#ifndef MREZA_H
#define MREZA_H

#include <stddef.h>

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

// TODO
int nevronska_mreza_vzvratna_propaganda(Nevronska_mreza *nevronska_mreza, const Nevronska_mreza_izhod pricakovan_izhod);
// Nevronska_mreza_izhod
Nevronska_mreza_izhod nevronska_mreza_izhod_inicializiraj(const Nevronska_mreza *nevronska_mreza);

/*
 * 🆓 Sprosti pomnilnik
! vrne -1, ko se nekaj zatakne
*/
int nevronska_mreza_izhod_unici(Nevronska_mreza_izhod *nevronska_mreza_izhod);

#endif