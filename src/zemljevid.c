#include "zemljevid.h"

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>

// **************** Zemljevid ****************

Zemljevid *zemljevid_inicializiraj(int sirina, int visina, float uporabna_sirina, float uporabna_visina)
{
    // alokacija vsebine
    Zemljevid *zemljevid = (Zemljevid *)malloc(sizeof(Zemljevid));
    if (zemljevid == NULL) // V primeru da je NULL se vrne NULL
        return NULL;

    // ⚙️ Inicializacija
    zemljevid->vsebina = malloc(sizeof(Tip_povrsja) * visina * sirina);

    if (zemljevid->vsebina == NULL) // Lahko se zgodi, da ta malloc spodleti
    {
        free(zemljevid);
        return NULL;
    }
    zemljevid->sirina = sirina;
    zemljevid->visina = visina;
    zemljevid->uporabna_sirina = uporabna_sirina;
    zemljevid->uporabna_visina = uporabna_visina;

    return zemljevid;
}

Tip_povrsja internal_zemljevid_preslikaj_interval_tip_polja(float vr, const Zemljevid_opisovalec zemljevid_opisovalec)
{
    // Sprehodi se skozi vse možne tipe in preveri ali je vr v intervalu določenega tipa,
    // v kolikor je se vrne ta tip
    for (int i = 0; i < ZEMLJEVID_STEVILO_TIPOV; i++)
    {
        if (vr >= zemljevid_opisovalec.intervali[i][0] && vr < zemljevid_opisovalec.intervali[i][1])
            return (Tip_povrsja)i;
    }
    return ZEMLJEVID_TIP_NAPAKA; // V primeru, ko je vr izven intervala [0.0 1.0]
}

int zemljevid_generiraj(Zemljevid *zemljevid, int seme, Zemljevid_opisovalec zemljevid_opisovalec)
{
    // * Sprva bo celičini avtomat, upam, da bo deloval dovolj dobro
    // Nastavimo generator 🚀 naključnih števil
    srand(seme);

    // Deklariramo 2d polje 🧑‍🌾 visina X sirina naključnih vrednosti
    int n = zemljevid->visina * zemljevid->sirina;
    float *polje = (float *)malloc(sizeof(float) * n);
    if (polje == NULL) // če se kaj zalomi 🤦‍♂️
        return -1;

    // Inicializacija
    for (int i = 0; i < n; i++)
    {
        polje[i] = ((float)rand()) / RAND_MAX;
    }

    // Bilinearna interpolacija z utežmi

    // Definicija uteži
    float srednja_utez = 70;
    float pravokotna_utez = 30;
    float posevna_utez = 10;

    for (int i = 0; i < zemljevid->visina; i++)
    {
        for (int j = 0; j < zemljevid->sirina; j++)
        {
            float interpolirana_vr = 0;

            // Pravokotne 📐
            if (j > 0 && j < zemljevid->sirina - 1)
            {
                interpolirana_vr += polje[i * zemljevid->sirina + j - 1] * pravokotna_utez;
                interpolirana_vr += polje[i * zemljevid->sirina + j + 1] * pravokotna_utez;
            }
            if (i > 0 && i < zemljevid->visina - 1)
            {
                interpolirana_vr += polje[(i - 1) * zemljevid->sirina + j] * pravokotna_utez;
                interpolirana_vr += polje[(i + 1) * zemljevid->sirina + j] * pravokotna_utez;
            }
            // Posevne
            if (i > 0 && j > 0) // Zgoraj levo
            {
                interpolirana_vr += polje[(i - 1) * zemljevid->sirina + j - 1] * posevna_utez;
            }
            if (i > 0 && j < zemljevid->sirina - 1) // Zgoraj desno
            {
                interpolirana_vr += polje[(i - 1) * zemljevid->sirina + j + 1] * posevna_utez;
            }
            if (i < zemljevid->visina - 1 && j < zemljevid->sirina - 1) // Spodaj desno
            {
                interpolirana_vr += polje[(i + 1) * zemljevid->sirina + j + 1] * posevna_utez;
            }
            if (i < zemljevid->visina - 1 && j > 0) // Spodaj levo
            {
                interpolirana_vr += polje[(i + 1) * zemljevid->sirina + j - 1] * posevna_utez;
            }
            // Sredina
            interpolirana_vr += polje[i * zemljevid->sirina + j] * srednja_utez;

            // Glede na interpolirano vrednost, lahko ugotovimo kaj je Tip_povrsja v določenih koordinatah 🏝️
            Tip_povrsja tip = internal_zemljevid_preslikaj_interval_tip_polja(interpolirana_vr / (srednja_utez + 4 * posevna_utez + 4 * pravokotna_utez), zemljevid_opisovalec);
            zemljevid->vsebina[i * zemljevid->sirina + j] = tip;
        }
    }
    // Omejevanje prostora
    for (int i = 0; i < zemljevid->visina; i++)
    {
        zemljevid->vsebina[i * zemljevid->sirina] = ZEMLJEVID_OVIRA;
        zemljevid->vsebina[i * zemljevid->sirina + zemljevid->sirina - 1] = ZEMLJEVID_OVIRA;
    }
    for (int i = 0; i < zemljevid->sirina; i++)
    {
        zemljevid->vsebina[i] = ZEMLJEVID_OVIRA;
        zemljevid->vsebina[i + (zemljevid->visina - 1) * zemljevid->sirina] = ZEMLJEVID_OVIRA;
    }
    // 🗑️ sprostimo pomnilnik
    free(polje);
    return 0;
}
const char *internal_tip_v_asci(Tip_povrsja tip, const Zemljevid_prikaz *zemljevid_prikaz)
{
    // Gre čes vsak tip, in ko najde pravega vrne znak, ki mu pripada
    for (int i = 0; i < ZEMLJEVID_STEVILO_TIPOV; i++)
    {
        if (i == (int)tip)
        {
            return zemljevid_prikaz->znaki[i];
        }
    }
    return "\0";
}
int zemljevid_izpis_terminal(const Zemljevid *zemljevid, Zemljevid_prikaz zemljevid_prikaz)
{
    // Preverjanje ali je zmeljevid priseten 🎄
    if (zemljevid == NULL || zemljevid->vsebina == NULL)
        return -1;

    // Izpis vsakega elementa
    for (int i = 0; i < zemljevid->visina; i++)
    {
        for (int j = 0; j < zemljevid->sirina; j++)
        {

            const char *s = internal_tip_v_asci(zemljevid->vsebina[i * zemljevid->sirina + j], &zemljevid_prikaz);
            if (0 == strcmp(s, "\0")) // Ni tipa al neki se je zataknilo :🥹
            {
                return -1;
            }
            printf("%s", s);
        }
        printf("\n");
    }
    return 0;
}

int zemljevid_unici(Zemljevid *zemljevid)
{
    if (zemljevid == NULL) // Lahko da je že NULL oz da je nekaj napak
        return -1;

    if (zemljevid->vsebina != NULL) // 🗑️ ciscenje vsebine
        free(zemljevid->vsebina);
    free(zemljevid); // 🗑️ ciscenje zewmljevida
    return 0;
}

Tip_povrsja zemljevid_at(const Zemljevid *zemljevid, vec2 pozicija)
{
    if (pozicija.x < 0 || pozicija.y < 0 || pozicija.x > zemljevid->uporabna_sirina || pozicija.y > zemljevid->uporabna_visina)
        return ZEMLJEVID_TIP_NAPAKA;

    // Moramo dobiti preslikavo uporabna pozicija > pozicija (grid) 🤔
    // * linearna interpolacija al neki
    int x = zemljevid->sirina * (int)(pozicija.x / zemljevid->uporabna_sirina);
    int y = zemljevid->visina * (int)(pozicija.y / zemljevid->uporabna_visina);

    return zemljevid->vsebina[y * zemljevid->sirina + x];
}