#ifndef ZIVAL_H
#define ZIVAL_H

#include "vec2.h"
#include "nevronska_mreza.h"
#include "zemljevid.h"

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
 * Vse možne živalske vrste v simulatorju

*/
typedef enum Zival_tip_vrsta
{
    ZIVAL_TIP_VRSTA_KOKOS,
    ZIVAL_TIP_VRSTA_LISICA,

    ZIVAL_ST_VRST_ZIVALI
} Zival_tip_zivali;

/*
 * Struktura, ki opisuje podatke o določeni živalski vrsti

*/
typedef struct Zival_vrsta
{
    Zival_tip_vrsta vrsta;

    float max_hitrost;
    float max_moc;

    float doseg_vida;
    float fow;

    float poraba_energije;
};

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
@param smer smer žarka 🔫
@param razdalja razdalje med živaljo in videnim objektov 📏
@param tip_objekta kaj je žival videla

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
    vec2 smer_pogleda;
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
    vec2 smer_premikanja;
    vec2 pozicija;
    float max_moc;
};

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
    Zival_vrsta *vrsta;

    // Se nanasa na stanje posameznega osebka
    Zival_psihologija psihologija;
    Zival_fizika fizika;
    Zival_vid vid;
    Zival_vrsta vrsta;

    // Nevronska mreza kokosi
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
@param out struktura zival_akcije (izhod nevronske mreže)
@param zival struktura zivali (podatki, o živali in njeni možgani) 🧠
@param zemljevid prostor v katerem se živali gibljejo 🗺️
@param vse_zivali seznam vseh živali 🗒️
@param n velikost polja vse_zivali

*/
// TODO
int zival_pomisli(zival_akcije *out, const Zival *zival, const Zemljevid *zemljevid, const Zival vse_zivali[], int n);

/*
 * Glede na zival_akcije izvrži možne akcije, spreminja notranje stanje živali
@param zival zival na kateri izvršimo akcijo 🏃
@param akcije izhod možganov (nevronske mreže) 🧠

*/
// TODO
int zival_naredi_akcijo(Zival *zival, const zival_akcije *akcije);

#endif