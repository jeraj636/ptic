#include "nevronska_mreza.h"

#include <stdlib.h>

void unici_nevron(Nevron *n)
{
    if (n == NULL)
        return;
    free(n->utezi);
    n->utezi = NULL;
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

Nevronska_mreza *nevronska_mreza_inicializiraj(const unsigned int *nevronska_mreza_opisovalec, unsigned int n)
{
    if (nevronska_mreza_opisovalec == NULL || n == 0)
        return NULL;
    // Rezervacija prostora
    Nevronska_mreza *nova = (Nevronska_mreza *)malloc(sizeof(Nevronska_mreza));

    if (nova == NULL)
        return NULL;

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

                // 💔 srčno upam da se to nigdar ne zgodi
                // ! Če je kje memmory leak je to tukaj
                if (nova->plasti[i].nevroni[j].utezi == NULL)
                {
                    for (size_t m = j; m < nova->plasti[i].st_nevronov; m++)
                    {
                        nova->plasti[i].nevroni[m].utezi = NULL;
                    }
                    for (size_t k = 0; k <= i; k++)
                    {
                        unici_plast(&nova->plasti[k]);
                    }
                    free(nova->plasti);
                    free(nova);
                    return NULL;
                }

                // Nastavlanje uteži nevtronov na neki random
                for (size_t k = 0; k < nova->plasti[i].nevroni[j].st_utezi; k++)
                {
                    nova->plasti[i].nevroni[j].utezi[k] = rand() / (float)RAND_MAX; // [0 , 1]
                }
            }
            else
            {
                nova->plasti[i].nevroni[j].utezi = NULL;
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

/*
Nevronska_mreza_izhod nevronska_mreza_izhod_inicializiraj(const Nevronska_mreza *nevronska_mreza)
{
}

int nevronska_mreza_izhod_unici(Nevronska_mreza_izhod *nevronska_mreza_izhod)
{
}
*/