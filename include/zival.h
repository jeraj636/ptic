#ifndef ZIVAL_H
#define ZIVAL_H

#include "vec2.h"
#include "nevronska_mreza.h"
#include "zemljevid.h"
/*
* Struktura hrani podatke, ki jih žival občuti
? zeja - [0, 1] 💦 1- zelo žejna 0- ni žejna
? lakota - [0, 1] 🍜  1- zelo lačna 0- ni lačna
? utrujenost - [0, 1]  🛏️ 1- zelo utrujena 0- ni utrujena
? energija - [0, 1]  🛏️ 1- plona energija 0- nima energije
? strah - [0, 1]  👻 1- zelo prestrašena 0- ni prestrašena
? pohota - [0, 1] 😈 1- zelo pohotna 0- ni pohotna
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
 * Vse možne živalske vrste v simulatorju

*/
typedef enum Zival_vrsta
{
    ZIVAL_VRSTA_KOKOS,
    ZIVAL_VRSTA_LISICA,

    ZIVAL_ST_VRST_ZIVALI
} Zival_tip_zivali;

/*
 * Možne vidne zaznave živali (AKA kaj lahko žival vidi)

*/
typedef enum Zival_tip_objekta
{
    ZIVAL_OBJEKT_NIC,
    ZIVAL_OBJEKT_LISICA,
    ZIVAL_OBJEKT_KOKOS,
    ZIVAL_OBJEKT_TRAVA,
    ZIVAL_OBJEKT_VODA,
    ZIVAL_OBJEKT_OVIRA,

    ZIVAL_ST_TIP_OBJEKTOV
} Zival_tip_objekta;

/*
 * Struktura, ki predstavlja en vidni žarek
? smer - smer žarka 🔫
? razdalja - razdalje med živaljo in videnim objektov 📏
? tip_objekta - kaj je žival videla

*/
typedef struct Zival_vidna_zaznava
{
    vec2 smer;
    float razdalja;
    Zival_tip_objekta tip_objekta;
} Zival_vidna_zaznava;

/*
 * 16 vidnih zaznav, vsaka v določeni smeri

*/
typedef struct Zival_vid
{
    float fow;
    vec2 smer_pogleda;
    Zival_vidna_zaznava zaznave[16];
} Zival_vid;

/*
 * Struktura za fizično premikanje živali 🏃🏿‍♂️‍➡️
? smer_premikanja - smer v kateri se žival premika
? pozicija - pozicija živali v 2D svetu
? max_moc - moc zivali

*/
typedef struct Zival_fizika
{
    vec2 smer_premikanja;
    vec2 pozicija;
    float max_moc;
};

/*
* Splošna struktura živali 🐄
? psihologija - podatki, ki jih žival občuti 🙂
? fizika - fizikalne lastnosti živali 🏃
? vid - vidno polje živali
? mozgani - nevronska mreža, ki poganja akcije
*/
typedef struct Zival
{
    Zival_psihologija psihologija;
    Zival_fizika fizika;
    Zival_vid vid;
    Zival_vrsta vrsta;

    Nevronska_mreza *mozgani;
} Zival;

/*
* Struktura, ki hrani izhode nevronske mreže

*/
typedef struct zival_akcije
{
    vec2 smer_gibanja;
    vec2 smer_gledanja;
    float moc_gibanja;
    float hranjenje;
    float premikanje;
    float pocivaje;
    float seksanje;
};

/*
 * Iz podatkov, ki so v zival in v zemljevidu, se požene nevronsko mrežo
 * Vrne se struktura zival_akcije
? out - struktura zival_akcije (izhod nevronske mreže)
? zival - struktura zivali (podatki, o živali in njeni možgani) 🧠
? zemljevid - prostor v katerem se živali gibljejo 🗺️
? vse_zivali - seznam vseh živali 🗒️
? n - velikost polja vse_zivali
 */
int zival_pomisli(zival_akcije *out, const Zival *zival, const Zemljevid *zemljevid, const Zival vse_zivali[], int n);

/*
 * Glede na zival_akcije izvrži možne akcije, spreminja notranje stanje živali
? zival - zival na kateri izvršimo akcijo 🏃
? akcije - izhod možganov (nevronske mreže) 🧠

*/
int zival_naredi_akcijo(Zival *zival, const zival_akcije *akcije);

#endif