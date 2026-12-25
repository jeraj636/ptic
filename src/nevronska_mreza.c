#include "nevronska_mreza.h"

#include <stdlib.h>
#include <math.h>

// **************** Prenosne funkcije ****************
float prenosna_funkcija(float x)
{
    return tanh(x);
}

float prenosna_funkcija_odvod(float x)
{
    return 1 - x * x;
}

// **************** free nevron & plast ****************
void unici_nevron(Nevron *n)
{
    if (n == NULL)
        return;
    free(n->utezi);
    free(n->prejsnji_delta);
    n->utezi = NULL;
    n->prejsnji_delta = NULL;
}
void unici_plast(Plast *p)
{
    if (p == NULL)
        return;

    if (p->nevroni != NULL)
    {
        for (size_t i = 0; i < p->st_nevronov; i++)
        {
            unici_nevron(&p->nevroni[i]);
        }
        free(p->nevroni);
        p->nevroni = NULL;
    }
    p->st_nevronov = 0;
}

// **************** Nevronska mreža ****************
Nevronska_mreza *nevronska_mreza_inicializiraj(const unsigned int *nevronska_mreza_opisovalec, unsigned int n, float eta, float alfa)
{
    if (nevronska_mreza_opisovalec == NULL || n == 0)
        return NULL;
    // Rezervacija prostora
    Nevronska_mreza *nova = (Nevronska_mreza *)malloc(sizeof(Nevronska_mreza));

    if (nova == NULL)
        return NULL;

    // Nastavljanje vrednosti
    nova->eta = eta;
    nova->alfa = alfa;

    // Rezervacija prostora za plasti
    nova->st_plasti = n;
    nova->plasti = (Plast *)malloc(sizeof(Plast) * nova->st_plasti);

    if (nova->plasti == NULL)
    {
        free(nova);
        return NULL;
    }

    // Nastavljanje plasti
    for (size_t i = 0; i < nova->st_plasti; i++)
    {
        // Rezervacija prostora za nevrone
        nova->plasti[i].st_nevronov = nevronska_mreza_opisovalec[i] + 1;
        nova->plasti[i].nevroni = (Nevron *)malloc(sizeof(Nevron) * nova->plasti[i].st_nevronov);
        if (nova->plasti[i].nevroni == NULL)
        {
            for (size_t j = 0; j < i; j++)
            {
                unici_plast(&nova->plasti[j]);
            }
            free(nova->plasti);
            free(nova);
            return NULL;
        }

        // Nastavljanje nevronov znotaj plasti
        for (size_t j = 0; j < nova->plasti[i].st_nevronov; j++)
        {
            nova->plasti[i].nevroni[j].st_utezi = (i < nova->st_plasti - 1) ? nevronska_mreza_opisovalec[i + 1] : 0;
            nova->plasti[i].nevroni[j].vr = 0.0;

            // uteži posameznega nevtrona
            if (nova->plasti[i].nevroni[j].st_utezi > 0)
            {

                // Rezervacija prostora za utezi
                nova->plasti[i].nevroni[j].utezi = (float *)malloc(sizeof(float) * nova->plasti[i].nevroni[j].st_utezi);
                nova->plasti[i].nevroni[j].prejsnji_delta = (float *)malloc(sizeof(float) * nova->plasti[i].nevroni[j].st_utezi);

                // 💔 srčno upam da se to nigdar ne zgodi
                // ! Če je kje memmory leak je to tukaj
                if (nova->plasti[i].nevroni[j].prejsnji_delta == NULL || nova->plasti[i].nevroni[j].utezi == NULL)
                {
                    free(nova->plasti[i].nevroni[j].utezi);
                    free(nova->plasti[i].nevroni[j].prejsnji_delta);
                    /*
                    for (size_t m = j; m < nova->plasti[i].st_nevronov; m++)
                    {
                        nova->plasti[i].nevroni[m].utezi = NULL;
                        nova->plasti[i].nevroni[m].prejsnji_delta = NULL;
                    }
                    */
                    for (size_t k = 0; k <= i; k++)
                    {
                        unici_plast(&nova->plasti[k]);
                    }
                    free(nova->plasti);
                    free(nova);
                    return NULL;
                }

                // Inicializacija prejsnji delta
                for (size_t k = 0; k < nova->plasti[i].nevroni[j].st_utezi; k++)
                    nova->plasti[i].nevroni[j].prejsnji_delta[k] = 0.0f;

                // Nastavlanje uteži nevtronov na neki random
                for (size_t k = 0; k < nova->plasti[i].nevroni[j].st_utezi; k++)
                {
                    // nova->plasti[i].nevroni[j].utezi[k] = rand() / (float)RAND_MAX; // [0 , 1]
                    nova->plasti[i].nevroni[j].utezi[k] = 2.0 * rand() / ((float)RAND_MAX + 1.0) - 1;
                }
            }
            else
            {
                nova->plasti[i].nevroni[j].utezi = NULL;
                nova->plasti[i].nevroni[j].prejsnji_delta = NULL;
            }
        }
    }
    return nova;
}
int nevronska_mreza_pozeni(const float *vhodi, unsigned int n, Nevronska_mreza *mreza, Nevronska_mreza_izhod *izhod)
{
    if (vhodi == NULL || n == 0 || mreza == NULL || izhod == NULL || izhod->izhodi == NULL || izhod->st_izhodov == 0)
        return -1;

    // Preverjanje ali se vhodi in izhodi ujemajo
    if (mreza->plasti[0].st_nevronov != n + 1 /*bias*/ || mreza->plasti[mreza->st_plasti - 1].st_nevronov != izhod->st_izhodov + 1 /*bias*/)
    {
        return -1;
    }

    // Nastavljanje acetnih vrsnosti
    for (size_t i = 0; i < n; i++)
    {
        mreza->plasti[0].nevroni[i].vr = vhodi[i];
    }
    mreza->plasti[0].nevroni[mreza->plasti[0].st_nevronov - 1].vr = 1.0f; // bias

    // preracunavanje
    // Jao meni O(n^3) 😠
    for (size_t i = 1; i < mreza->st_plasti; i++)
    {
        for (size_t j = 0; j < mreza->plasti[i].st_nevronov - 1; j++)
        {
            mreza->plasti[i].nevroni[j].vr = 0.0;

            /*
            Gre čez vsak nevron na prejšji plasti in utež*vr prišteje sebi
            * index_uteži == indek_nevrona_za_katerega_računamo === j
            */
            for (size_t k = 0; k < mreza->plasti[i - 1].st_nevronov; k++)
            {
                float vr = mreza->plasti[i - 1].nevroni[k].vr;
                float utez = mreza->plasti[i - 1].nevroni[k].utezi[j];
                mreza->plasti[i].nevroni[j].vr += vr * utez;
            }

            // Da bo vedno (0, 1)
            mreza->plasti[i].nevroni[j].vr = prenosna_funkcija(mreza->plasti[i].nevroni[j].vr);
        }
        mreza->plasti[i].nevroni[mreza->plasti[i].st_nevronov - 1].vr = 1.0f;
    }

    // Filanje izhoda
    for (size_t i = 0; i < izhod->st_izhodov; i++)
    {
        izhod->izhodi[i] = mreza->plasti[mreza->st_plasti - 1].nevroni[i].vr;
    }
    return 0;
}

// Pomozne funkcije za vzvratno propagando

int nevronska_mreza_vzvratna_propaganda(Nevronska_mreza *nevronska_mreza, const Nevronska_mreza_izhod pricakovan_izhod)
{
    if (nevronska_mreza == NULL || pricakovan_izhod.st_izhodov == 0 || pricakovan_izhod.izhodi == NULL)
        return -1;

    // Racunanje skupne napake RMS
    float napaka = 0.0f;

    Plast *izhodna = &nevronska_mreza->plasti[nevronska_mreza->st_plasti - 1];
    if (izhodna->st_nevronov - 1 != pricakovan_izhod.st_izhodov)
        return -1;

    for (size_t i = 0; i < pricakovan_izhod.st_izhodov; i++)
    {
        float d = pricakovan_izhod.izhodi[i] - izhodna->nevroni[i].vr;
        napaka += d * d;
    }
    napaka /= pricakovan_izhod.st_izhodov;
    napaka = sqrt(napaka); // RMS

    // Racunanje izhodnih gradientov
    for (size_t i = 0; i < izhodna->st_nevronov - 1; i++)
    {
        // racunanje izhodnih gradientov
        // glede ne pricakovan izhod
        Nevron *n = &izhodna->nevroni[i];
        float d = pricakovan_izhod.izhodi[i] - n->vr;

        n->gradient = d * prenosna_funkcija_odvod(n->vr); // To je to
    }

    // Racunanje gradientov na skritih plasteh
    if (nevronska_mreza->st_plasti < 2)
        return -1;
    for (size_t i = nevronska_mreza->st_plasti - 2; i > 0; i--)
    {
        Plast *skrita = &nevronska_mreza->plasti[i];
        Plast *naslednja = &nevronska_mreza->plasti[i + 1];

        for (size_t j = 0; j < skrita->st_nevronov - 1; j++)
        {
            // izracun skritih gradientov
            Nevron *n = &skrita->nevroni[j];
            float d = 0.0f;

            // Gremo čez vse nevrona ne naslednji plasti
            for (size_t k = 0; k < naslednja->st_nevronov - 1; k++)
            {
                d += n->utezi[k] * naslednja->nevroni[k].gradient;
            }

            n->gradient = d * prenosna_funkcija_odvod(n->vr);
        }
    }
    // Na tej točki, so nastavljeni gradienti na vseh nevronih

    // Posodobitev uteži
    for (size_t i = nevronska_mreza->st_plasti - 1; i > 0; i--)
    {
        Plast *plast = &nevronska_mreza->plasti[i];
        Plast *prejsnja = &nevronska_mreza->plasti[i - 1];

        // Za vsak nevron
        for (size_t j = 0; j < plast->st_nevronov - 1; j++)
        {
            Nevron *ciljni_n = &plast->nevroni[j];
            // Posodobitev vhodnih uteži (uteži nevronov na prejšnji plasti)
            for (size_t k = 0; k < prejsnja->st_nevronov; k++)
            {
                Nevron *prejsnji_n = &prejsnja->nevroni[k];
                float staraUtez = prejsnji_n->prejsnji_delta[j];

                float novaUtez = nevronska_mreza->eta * prejsnji_n->vr * ciljni_n->gradient + nevronska_mreza->alfa * staraUtez;

                prejsnji_n->prejsnji_delta[j] = novaUtez;
                prejsnji_n->utezi[j] += novaUtez;
            }
        }
    }

    return 0;
}

#include <stdio.h>
int nevronska_mreza_unici(Nevronska_mreza *nevronska_mreza)
{
    printf("TU %i\n", 1);
    if (nevronska_mreza == NULL)
        return -1;

    for (size_t i = 0; i < nevronska_mreza->st_plasti; i++)
    {
        for (size_t j = 0; j < nevronska_mreza->plasti[i].st_nevronov; j++)
        {
            free(nevronska_mreza->plasti[i].nevroni[j].utezi);
            free(nevronska_mreza->plasti[i].nevroni[j].prejsnji_delta);
        }
        free(nevronska_mreza->plasti[i].nevroni);
    }
    free(nevronska_mreza->plasti);

    return 0;
}

// **************** Izhod nevronske mreže ****************
Nevronska_mreza_izhod nevronska_mreza_izhod_inicializiraj(const Nevronska_mreza *nevronska_mreza)
{
    Nevronska_mreza_izhod izhod;
    // Nastavljanje velikosti
    izhod.st_izhodov = nevronska_mreza->plasti[nevronska_mreza->st_plasti - 1].st_nevronov - 1;
    // Rezervacija pomnilnika
    izhod.izhodi = malloc(sizeof(float) * izhod.st_izhodov);

    return izhod;
}

int nevronska_mreza_izhod_unici(Nevronska_mreza_izhod *nevronska_mreza_izhod)
{
    if (nevronska_mreza_izhod == NULL)
        return -1;
    // 🆓 sproscanje pomnilnika
    free(nevronska_mreza_izhod->izhodi);

    return 0;
}