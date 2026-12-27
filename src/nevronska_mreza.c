#include "nevronska_mreza.h"

#include <stdlib.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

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
int preveri_kompatibilnost(Nevronska_mreza *a, Nevronska_mreza *b)
{
    if (a->st_plasti != b->st_plasti)
        return 1;
    // Za vsako plast
    for (size_t i = 0; i < a->st_plasti; i++)
    {
        Plast *pa = &a->plasti[i];
        Plast *pb = &b->plasti[i];
        if (pa->st_nevronov != pb->st_nevronov)
            return 1;

        // Za vsak nevron
        for (size_t j = 0; j < pa->st_nevronov; j++)
        {
            Nevron *na = &pa->nevroni[j];
            Nevron *nb = &pb->nevroni[j];
            if (na->st_utezi != nb->st_utezi)
                return 1;
        }
    }

    return 0;
}
Nevronska_mreza *nevronska_mreza_povprecje(Nevronska_mreza *a, Nevronska_mreza *b)
{
    // 👀 preverjanje vhodnih prarametrov
    if (a == NULL || b == NULL || 0 != preveri_kompatibilnost(a, b))
        return NULL;

    Nevronska_mreza *izhod = (Nevronska_mreza *)malloc(sizeof(Nevronska_mreza));
    if (izhod == NULL)
        return NULL;

    // Nastavljanje parametrov
    // ker je a->parameter === b->parameter
    izhod->alfa = a->alfa;
    izhod->eta = a->eta;
    izhod->st_plasti = a->st_plasti;

    // ⚙️ Rezervacija prostora za plasti
    izhod->plasti = (Plast *)malloc(sizeof(Plast) * izhod->st_plasti);
    if (NULL == izhod->plasti)
    {
        nevronska_mreza_unici(izhod);
        return NULL;
    }

    // Za vsako plast
    for (size_t i = 0; i < a->st_plasti; i++)
    {
        Plast *plast_a = &a->plasti[i];
        Plast *plast_b = &b->plasti[i];

        Plast *plast_izhod = &izhod->plasti[i];

        // Nastavljanje parametrov 🐿️
        plast_izhod->st_nevronov = plast_a->st_nevronov;

        // ⚙️ Rezervacija prostora za nevrone
        plast_izhod->nevroni = (Nevron *)malloc(sizeof(Nevron) * plast_izhod->st_nevronov);

        if (plast_izhod->nevroni == NULL)
        {
            nevronska_mreza_unici(izhod);
            return NULL;
        }
        // Za vsak nevron
        for (size_t j = 0; j < plast_izhod->st_nevronov; j++)
        {
            Nevron *nevron_a = &plast_a->nevroni[j];
            Nevron *nevron_b = &plast_b->nevroni[j];

            Nevron *nevron_izhod = &plast_izhod->nevroni[j];

            // Nastavljanje parametorv 😄
            nevron_izhod->st_utezi = nevron_a->st_utezi;

            // ⚙️ Rezervacija prostora
            nevron_izhod->prejsnji_delta = (float *)malloc(sizeof(float) * nevron_izhod->st_utezi);
            nevron_izhod->utezi = (float *)malloc(sizeof(float) * nevron_izhod->st_utezi);

            // Ko se nekaj zatakne 😢
            if (NULL == nevron_izhod->prejsnji_delta || NULL == nevron_izhod->utezi)
            {
                nevronska_mreza_unici(izhod);
                return NULL;
            }

            // Za vsako utež
            for (size_t k = 0; k < nevron_izhod->st_utezi; k++)
            {
                // Popvrečenje a in b
                nevron_izhod->utezi[k] = (nevron_a->utezi[k] + nevron_b->utezi[k]) / 2.0;
                nevron_izhod->prejsnji_delta[k] = (nevron_a->prejsnji_delta[k] + nevron_b->prejsnji_delta[k]) / 2.0;
            }
        }
    }

    return izhod;
}
int nevronska_mreza_unici(Nevronska_mreza *nevronska_mreza)
{
    if (nevronska_mreza == NULL)
        return -1;

    // Za vsako plast
    if (nevronska_mreza->plasti != NULL)
        for (size_t i = 0; i < nevronska_mreza->st_plasti; i++)
        {
            // Za vsak nevron
            if (nevronska_mreza->plasti[i].nevroni != NULL)
                for (size_t j = 0; j < nevronska_mreza->plasti[i].st_nevronov; j++)
                {
                    // Spostimo polja, ki jih ima nevron 🆓
                    free(nevronska_mreza->plasti[i].nevroni[j].utezi);
                    free(nevronska_mreza->plasti[i].nevroni[j].prejsnji_delta);
                }
            // Spostimo polje nevronov 🆓
            free(nevronska_mreza->plasti[i].nevroni);
        }
    // Spostimo polje plasti 🆓
    free(nevronska_mreza->plasti);
    // Spostimo mevronsko mrezo 🆓
    free(nevronska_mreza);
    return 0;
}
// **************** Shranjevanje & nalaganje nevronske mreze ****************

int preveri_koncnico_datoteke(const char *dototeka_pot)
{
    const char *koncnica = strrchr(dototeka_pot, '.');
    return strcmp(koncnica, ".nm");
}

int preberi_int(FILE *datoteka)
{
    char vrstica[50];
    if (fgets(vrstica, 50, datoteka))
    {
        // Trim
        while (vrstica[strlen(vrstica) - 1] == '\n')
            vrstica[strlen(vrstica) - 1] = '\0';

        return atoi(vrstica);
    }
    return 0;
}

float preberi_float(FILE *datoteka)
{
    char vrstica[50];
    if (fgets(vrstica, 50, datoteka))
    {
        // Trim
        while (vrstica[strlen(vrstica) - 1] == '\n')
            vrstica[strlen(vrstica) - 1] = '\0';

        return atof(vrstica);
    }
    return 0;
}

Nevronska_mreza *nevronska_mreza_inicializiraj_iz_datoteke(const char *dototeka_pot)
{

    if (strlen(dototeka_pot) == 0)
        return NULL;

    // 👀 Preverjanje končnice
    if (preveri_koncnico_datoteke(dototeka_pot))
    {
        return NULL;
    }

    // Odpiranje datoteke 📂 v načinu branje
    FILE *dat_nevronske_mreze = fopen(dototeka_pot, "r");
    if (dat_nevronske_mreze == NULL)
    {
        return NULL;
    }

    Nevronska_mreza *nevronska_mreza = (Nevronska_mreza *)malloc(sizeof(Nevronska_mreza));
    if (nevronska_mreza == NULL)
    {
        fclose(dat_nevronske_mreze);
        return NULL;
    }
    nevronska_mreza->st_plasti = preberi_int(dat_nevronske_mreze);
    nevronska_mreza->eta = preberi_float(dat_nevronske_mreze);
    nevronska_mreza->alfa = preberi_float(dat_nevronske_mreze);

    if (nevronska_mreza->st_plasti <= 0)
    {
        fclose(dat_nevronske_mreze);
        free(nevronska_mreza);
        return NULL;
    }

    // ⚙️ Rezervacija prostora za plasti
    nevronska_mreza->plasti = (Plast *)malloc(sizeof(Plast) * nevronska_mreza->st_plasti);
    if (nevronska_mreza->plasti == NULL)
    {
        fclose(dat_nevronske_mreze);
        free(nevronska_mreza);
        return NULL;
    }

    // Inicialiacije plasti
    for (size_t i = 0; i < nevronska_mreza->st_plasti; i++)
    {
        nevronska_mreza->plasti[i].st_nevronov = preberi_int(dat_nevronske_mreze);

        // Rezervacija prostora za nevrone ne plasti
        nevronska_mreza->plasti[i].nevroni = (Nevron *)malloc(sizeof(Nevron) * nevronska_mreza->plasti[i].st_nevronov);
        if (nevronska_mreza->plasti[i].nevroni == NULL)
        {
            nevronska_mreza_unici(nevronska_mreza);
            fclose(dat_nevronske_mreze);
            return NULL;
        }

        // Nastavljanje nevronov
        for (size_t j = 0; j < nevronska_mreza->plasti[i].st_nevronov; j++)
        {
            nevronska_mreza->plasti[i].nevroni[j].st_utezi = preberi_int(dat_nevronske_mreze);

            if (nevronska_mreza->plasti[i].nevroni[j].st_utezi > 0)
            {
                nevronska_mreza->plasti[i].nevroni[j].utezi = (float *)malloc(sizeof(float) * nevronska_mreza->plasti[i].nevroni[j].st_utezi);
                nevronska_mreza->plasti[i].nevroni[j].prejsnji_delta = (float *)malloc(sizeof(float) * nevronska_mreza->plasti[i].nevroni[j].st_utezi);
                if (NULL == nevronska_mreza->plasti[i].nevroni[j].utezi || NULL == nevronska_mreza->plasti[i].nevroni[j].prejsnji_delta)
                {
                    nevronska_mreza_unici(nevronska_mreza);
                    fclose(dat_nevronske_mreze);
                    return NULL;
                }
                for (size_t k = 0; k < nevronska_mreza->plasti[i].nevroni[j].st_utezi; k++)
                {
                    nevronska_mreza->plasti[i].nevroni[j].utezi[k] = preberi_float(dat_nevronske_mreze);
                    nevronska_mreza->plasti[i].nevroni[j].prejsnji_delta[k] = preberi_float(dat_nevronske_mreze);
                }
            }
            else
            {
                nevronska_mreza->plasti[i].nevroni[j].utezi = NULL;
                nevronska_mreza->plasti[i].nevroni[j].prejsnji_delta = NULL;
            }
        }
    }

    fclose(dat_nevronske_mreze);
    return nevronska_mreza;
}

int nevronska_mreza_shrani_v_datoteko(const Nevronska_mreza *nevronska_mreza, const char *dototeka_pot)
{
    if (strlen(dototeka_pot) == 0)
        return -1;

    // 👀 Preverjanje končnice
    if (preveri_koncnico_datoteke(dototeka_pot))
    {
        return -1;
    }

    FILE *dat_nevronske_mreze = fopen(dototeka_pot, "w");
    fprintf(dat_nevronske_mreze, "%lli\n%f\n%f\n", nevronska_mreza->st_plasti, nevronska_mreza->eta, nevronska_mreza->alfa);

    if (nevronska_mreza->plasti == NULL) // Nekaj se je zalomilo
    {
        fclose(dat_nevronske_mreze);
        remove(dototeka_pot);
        return -1;
    }

    // Za vsako plast
    for (size_t i = 0; i < nevronska_mreza->st_plasti; i++)
    {
        Plast *plast = &nevronska_mreza->plasti[i];
        fprintf(dat_nevronske_mreze, "%lli\n", plast->st_nevronov);

        if (plast->nevroni == NULL) // Nekaj se je zalomilo
        {
            fclose(dat_nevronske_mreze);
            remove(dototeka_pot);
            return -1;
        }

        // Za vsak nevron
        for (size_t j = 0; j < plast->st_nevronov; j++)
        {
            Nevron *n = &plast->nevroni[j];
            fprintf(dat_nevronske_mreze, "%lli\n", n->st_utezi);
            if (0 < n->st_utezi)
            {
                if (NULL == n->prejsnji_delta || NULL == n->utezi)
                {
                    fclose(dat_nevronske_mreze);
                    remove(dototeka_pot);
                    return -1;
                }
                for (size_t k = 0; k < n->st_utezi; k++)
                {
                    fprintf(dat_nevronske_mreze, "%f\n", n->utezi[k]);
                    fprintf(dat_nevronske_mreze, "%f\n", n->prejsnji_delta[k]);
                }
            }
        }
    }
    fclose(dat_nevronske_mreze);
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