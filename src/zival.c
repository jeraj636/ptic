#include "zival.h"

#include <math.h>

#include "nevronska_mreza.h"
#include "zival_vrsta.h"
#include "vec2.h"

Zival *zival_inicializiraj(const Zival_vrsta *vrsta, Nevronska_mreza *mozgani, vec2 pozicija)
{
    // ⚙️ Rezervacija pomnilnika
    Zival *nova_zival = (Zival *)malloc(sizeof(Zival));

    // Nastavljanje vrednosti
    nova_zival->vrsta = vrsta;
    nova_zival->mozgani = mozgani;
    nova_zival->smer = vec2_inicializiraj(1, 0);

    // Fizika 🏃
    nova_zival->fizika.pozicija = pozicija;

    // Psiha 🧠
    nova_zival->psihologija.energija = 1;
    nova_zival->psihologija.lakota = 0;
    nova_zival->psihologija.pohota = 0;
    nova_zival->psihologija.strah = 0;
    nova_zival->psihologija.utrujenost = 0;
    nova_zival->psihologija.zeja = 0;

    // Vračanje živali
    return nova_zival;
}

Zival *zival_inicializiraj_nakljucno(const Zival_vrsta *vrsta, vec2 pozicija)
{
    unsigned int opisovalec[4] = {
        104,
        128,
        64,
        7};
    Nevronska_mreza *mozgani = nevronska_mreza_inicializiraj(opisovalec, 4, 0.0, 0.0);
    return zival_inicializiraj(vrsta, mozgani, pozicija);
}

Zival *zival_inicializiraj_iz_daoteke(const Zival_vrsta *vrsta, const char *pot_do_nevronske_mreze, vec2 pozicija)
{
    Nevronska_mreza *mozgani = nevronska_mreza_inicializiraj_iz_datoteke(pot_do_nevronske_mreze);
    return zival_inicializiraj(vrsta, mozgani, pozicija);
}

int zival_unici(Zival *zival)
{
    nevronska_mreza_unici(zival->mozgani);
    free(zival);
    return 0;
}

void zival_poglej(Zival *zival, const Scena *scena)
{

    for (size_t i = 0; i < 16; i++)
    {
        for (size_t j = 0; j < ZIVAL_ST_TIP_OBJEKTOV; j++)
        {
            zival->vid.zaznave[i].razdalja[j] = -1.0;
        }
    }
    float fow = zival->vrsta->vid.fow;
    float max_razdalja = zival->vrsta->vid.max_razdalja;
    // Gremo cez vseh 16 zarkov, ki gredo iz zivalinih oci
    for (int i = 0; i < 16; i++)
    {

        vec2 vidni_zarek;
        // Izračunamo žarek na določenem indeksu glede na fow in sner
        {

            float kot_vrtenja = (i - 7.5f) * (fow / 15.0);

            vec2 smer = zival->smer;

            // Rotation matrix wiki 2D
            float c = cos(kot_vrtenja);
            float s = sin(kot_vrtenja);
            vidni_zarek = vec2_inicializiraj(
                smer.x * c - smer.y * s, smer.x * s + smer.y * c);

            vidni_zarek = vec2_normalizidaj(vidni_zarek);
        }
        // Poglabljamo da ugotovimo kaj žarek preseka na določeni distanci
        for (float dx = max_razdalja; dx > 0; dx -= 0.2)
        {
            // Upoštevamo tudi pozicijo kokoši
            vec2 tocka = vec2_sestej(vec2_skaliraj(vidni_zarek, dx), zival->fizika.pozicija);
            Tip_povrsja povrsje = zemljevid_at(scena->zemljevid, tocka);
            switch (povrsje)
            {
            case ZEMLJEVID_TRAVA:
                zival->vid.zaznave[i].razdalja[ZIVAL_OBJEKT_TRAVA] = dx;
                break;
            case ZEMLJEVID_VODA:
                zival->vid.zaznave[i].razdalja[ZIVAL_OBJEKT_VODA] = dx;
                break;
            case ZEMLJEVID_ZATOCISCE:
                zival->vid.zaznave[i].razdalja[ZIVAL_OBJEKT_ZATOCISCE] = dx;
                break;
            case ZEMLJEVID_OVIRA:
                zival->vid.zaznave[i].razdalja[ZIVAL_OBJEKT_OVIRA] = dx;
                break;
            default:
                break;
            }
            // Gremo cez vse zivali v sceni, če kakšno vidimo
            for (size_t j = 0; j < scena->max_st_kokosi; j++)
            {
                if (scena->kokosi[j] == NULL || zival == scena->kokosi[j])
                    continue;
                if (vec2_blizu(tocka, scena->kokosi[j]->fizika.pozicija, 0.2))
                    zival->vid.zaznave[i].razdalja[ZIVAL_OBJEKT_KOKOS] = dx;
            }
            for (size_t j = 0; j < scena->max_st_lisic; j++)
            {
                if (scena->lisice[j] == NULL || zival == scena->lisice[j])
                    continue;
                if (vec2_blizu(tocka, scena->lisice[j]->fizika.pozicija, 0.2))
                    zival->vid.zaznave[i].razdalja[ZIVAL_OBJEKT_LISICA] = dx;
            }
        }

        // Distance skrčimo na interval [0 1]
        for (size_t j = 0; j < ZIVAL_ST_TIP_OBJEKTOV; j++)
            if (zival->vid.zaznave[i].razdalja[j] >= 0.0)
                zival->vid.zaznave[i].razdalja[j] = zival->vid.zaznave[i].razdalja[j] / max_razdalja;
    }
}

int zival_pomisli(Zival_mozne_akcije *out, const Zival *zival);
int zival_naredi_akcijo(Zival *zival, const Zival_mozne_akcije *akcije, Scena *scena);
int zival_ali_si_se_ziva(Zival *zival);
