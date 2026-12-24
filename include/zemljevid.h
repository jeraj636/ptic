#ifndef ZEMLJEVID_H
#define ZEMLJEVID_H

#include <stdlib.h>

#include "vec2.h"

typedef enum Tip_povrsja
{
    ZEMLJEVID_TIP_NAPAKA = -1,
    ZEMLJEVID_VODA,
    ZEMLJEVID_PESEK,
    ZEMLJEVID_TRAVA,
    ZEMLJEVID_ZATOCISCE,
    ZEMLJEVID_OVIRA,

    ZEMLJEVID_STEVILO_TIPOV
} Tip_povrsja;

/*
* sirina - širina polja
* višina - višina polja
* vsebina - polje Tip_povrsja vrednosti

*/
typedef struct Zemljevid
{
    int sirina;
    int visina;
    float uporabna_sirina;
    float uporabna_visina;
    Tip_povrsja *vsebina;
} Zemljevid;

/*
 * ➡️ preslikava iz Tip_povrsja v UTF8

*/
typedef struct Zemljevid_prikaz
{
    char znaki[ZEMLJEVID_STEVILO_TIPOV][20];
} Zemljevid_prikaz;

/*
 * ➡️ preslikava iz Tip_povrsja v RGB
 */
typedef struct Zemljevid_barva
{
    unsigned char barve[ZEMLJEVID_STEVILO_TIPOV][3];
} Zemljevid_barva;

/*
 * ➡️ preslikava iz Tip_povrsja v interval [min, max)
 */
typedef struct Zemljevid_opisovalec
{
    float intervali[ZEMLJEVID_STEVILO_TIPOV][2];
} Zemljevid_opisovalec;

/*
* Ustvari strukturo Zemljevid, nastavi podatke v njej
? sirina - velikost polja vzdolž X osi
? visina - velikost polja vzdolž Y osi
? uporabna_sirina - za prostorsko preslikavo vzdolž X osi
? uporabna_visina - za prostorsko preslikavo vzdolž Y osi
! vrne NULL, ko inicializacija ni možna
*/
Zemljevid *zemljevid_inicializiraj(int sirina, int visina, float uporabna_sirina, float uporabna_visina);

/*
* Z uporabo proceduralnega generiranja in glede na opisovalec terena zapolni Zemljevid.vsebina z ASCI znaki
? zemljevid - zemljevid, kateremu želimo nastaviti vsebino
? seme - seme za srand funkcijo
? opisovalec_terena - struktura v kateri so podatki o terenu
! vrne -1, ko se nekaj zatakne
*/

int zemljevid_generiraj(Zemljevid *zemljevid, int seme, Zemljevid_opisovalec zemljevid_opisovalec);

/*
! TODO
*/
int zemljevid_naredi_teksturo();

/*
 * 🖨️ izpis vsebine zemljevida v stdout
! vrne -1, ko se nekaj zatakne
 */
int zemljevid_izpis_terminal(const Zemljevid *zemljevid, Zemljevid_prikaz zemljevid_prikaz);

/*
 * 🆓 Sprosti pomnilnik, ki ga je zavzela zemljevid
! vrne -1, ko se nekaj zatakne
*/
int zemljevid_unici(Zemljevid *zemljevid);

/*
 * Glede na pozicijo vrne tip površja
? zemljevid - zemljevd, s katerega beremo
? pozicijo - (uporabna) pozicija
! vrne ZEMLJEVID_TIP_NAPAKA, ko je izven območja
*/
Tip_povrsja at(const Zemljevid *zemljevid, vec2 pozicija);

#endif