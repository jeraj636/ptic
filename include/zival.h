#ifndef ZIVAL_H
#define ZIVAL_H

#include "vec2.h"
#include "nevronska_mreza.h"
#include "zemljevid.h"
#include "zival_vrsta.h"
#include "scena.h"
/*
* Struktura hrani podatke, ki jih žival občuti
@param zeja [0, 1] 💦 1 - zelo žejna 0 - ni žejna
@param lakota [0, 1] 🍜  1 - zelo lačna 0 - ni lačna
@param utrujenost [0, 1]  🛏️ 1 - zelo utrujena 0 - ni utrujena
@param energija [0, 1]  🛏️ 1 - plona energija 0 - nima energije
@param strah [0, 1]  👻 1 - zelo prestrašena 0 - ni prestrašena
@param pohota [0, 1] 😈 1 - zelo pohotna 0 - ni pohotna
*/
typedef struct Zival_psihologija
{
    float zeja;
    float lakota;
    float utrujenost;
    float energija;
    float strah;
    float pohota;
} Zival_psihologija;

/*
 * Možne vidne zaznave živali (AKA kaj lahko žival vidi)

*/
typedef enum Zival_tip_objekta
{
    ZIVAL_OBJEKT_LISICA,
    ZIVAL_OBJEKT_KOKOS,
    ZIVAL_OBJEKT_TRAVA,
    ZIVAL_OBJEKT_VODA,
    ZIVAL_OBJEKT_OVIRA,
    ZIVAL_OBJEKT_ZATOCISCE,

    ZIVAL_ST_TIP_OBJEKTOV
} Zival_tip_objekta;

/*
 * Struktura, ki predstavlja en vidni žarek
@param smer smer žarka 🔫
@param razdalja razdalje med živaljo in videnim objektov 📏
@param tip_objekta kaj je žival videla

*/
typedef struct Zival_vidna_zaznava
{
    vec2 smer;
    float razdalja[ZIVAL_ST_TIP_OBJEKTOV];
} Zival_vidna_zaznava;

/*
 * 16 vidnih zaznav, vsaka v določeni smeri

*/
typedef struct Zival_vid
{
    Zival_vidna_zaznava zaznave[16];
} Zival_vid;

/*
 * Struktura za fizično premikanje živali 🏃🏿‍♂️‍➡️
@param smer_premikanja smer v kateri se žival premika
@param pozicija pozicija živali v 2D svetu
@param max_moc moc zivali
*/
typedef struct Zival_fizika
{
    vec2 pozicija;
} Zival_fizika;

/*
* Splošna struktura živali 🐄
@param psihologija podatki, ki jih žival občuti 🙂
@param fizika fizikalne lastnosti živali 🏃
@param vid vidno polje živali 🐮
@param mozgani nevronska mreža, ki poganja akcije 🧠
*/
typedef struct Zival
{
    // Se nanasa na podatke o vrsti
    const Zival_vrsta *vrsta;
    vec2 smer;
    // Se nanasa na stanje posameznega osebka
    Zival_psihologija psihologija;
    Zival_fizika fizika;
    Zival_vid vid;

    // Nevronska mreza agenta 🧠
    Nevronska_mreza *mozgani;
} Zival;

/*
* Struktura, ki hrani izhode nevronske mreže

*/
typedef struct Zival_mozne_akcije
{
    vec2 smer;
    float hitrost_gibanja;
    float hranjenje;
    float premikanje;
    float pocivaje;
    float seksanje;
} Zival_mozne_akcije;

/*
* Ustvari zival z nakljucno nevronsko mrezo
@param vrsta, kazalec, do strukture, ki opisuje zivalsko vrsto
! vnre NULL, ko se kaj zatakne
*/
Zival *zival_inicializiraj_nakljucno(const Zival_vrsta *vrsta, vec2 pozicija);

/*
* Ustvari zival z nevronsko mrežo 🧠 naloženo iz datoteke
@param vrsta, kazalec, do strukture, ki opisuje zivalsko vrsto
@param pot_do_nevronske_mreze, pot do .nm datoteke, ki vsebuje nevronsko mrezo
! vnre NULL, ko se kaj zatakne
*/
Zival *zival_inicializiraj_iz_daoteke(const Zival_vrsta *vrsta, const char *pot_do_nevronske_mreze, vec2 pozicija);

/*
* 🆓 Sprosti pomnilnik živali
@param zival, kazalec, do strukture, ki je za sprostiti
! vrne -1, ko se nekaj zatakne
*/
int zival_unici(Zival *zival);

typedef struct Scena Scena;
void zival_poglej(Zival *zival, const Scena *scena);

/*
 * Iz podatkov, ki so v zival in v zemljevidu, se požene nevronsko mrežo
 * Vrne se struktura zival_mozne_akcije
@param out struktura zival_mozne_akcije (izhod nevronske mreže)
@param zival struktura zivali (podatki, o živali in njeni možgani) 🧠
@param zemljevid prostor v katerem se živali gibljejo 🗺️
@param vse_zivali seznam vseh živali 🗒️
@param n velikost polja vse_zivali

*/
// TODO
int zival_pomisli(Zival_mozne_akcije *out, const Zival *zival);

/*
 * Glede na zival_mozne_akcije izvrži možne akcije, spreminja notranje stanje živali
@param zival zival na kateri izvršimo akcijo 🏃
@param akcije izhod možganov (nevronske mreže) 🧠

*/
// TODO
int zival_naredi_akcijo(Zival *zival, const Zival_mozne_akcije *akcije, Scena *scena);

/*
! Vrne 0 ko je žival ŽIVA 💓
! Vrne != 0 koe je žival mrtva 😵
*/
int zival_ali_si_se_ziva(Zival *zival);
#endif