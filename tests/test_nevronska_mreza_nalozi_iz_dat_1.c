#include <assert.h>
#include <stdio.h>

#include "nevronska_mreza.h"

#define EPS 1e-5f

#include <math.h>

int float_cmp(float a, float b)
{
    return (fabs(a - b) < EPS);
}
void test_nevronska_mreza(void)
{
    // Ustvarjanje testne datoteke
    FILE *dat = fopen("test.nm", "w");

    if (dat == NULL)
        assert(0);

    fprintf(dat, "3\n");
    fprintf(dat, "0.2\n");
    fprintf(dat, "0.3\n");
    fprintf(dat, "1\n");
    fprintf(dat, "2\n");
    fprintf(dat, "0.5\n");
    fprintf(dat, "0.2\n");
    fprintf(dat, "0.2\n");
    fprintf(dat, "0.5\n");
    fprintf(dat, "2\n");
    fprintf(dat, "1\n");
    fprintf(dat, "0.6\n");
    fprintf(dat, "0.7\n");
    fprintf(dat, "1\n");
    fprintf(dat, "0.8\n");
    fprintf(dat, "0.8\n");
    fprintf(dat, "1\n");
    fprintf(dat, "0\n");
    fclose(dat);

    Nevronska_mreza *nevronska_mreza = nevronska_mreza_inicializiraj_iz_datoteke("test.nm");
    if (nevronska_mreza == NULL)
        assert(0);

    assert(nevronska_mreza->st_plasti == 3);
    assert(float_cmp(nevronska_mreza->eta, 0.2));
    assert(float_cmp(nevronska_mreza->alfa, 0.3));
    size_t plasti[] = {1, 2, 1};
    size_t st_utezi[] = {2, 1, 1, 0};
    size_t i_st_utezi = 0;

    float utezi[] = {0.5, 0.2, 0.6, 0.8};
    size_t i_utezi = 0;
    float prejsni_delta[] = {0.2, 0.5, 0.7, 0.8};
    size_t i_prejsni_delta = 0;

    // Za vsako plast
    for (size_t i = 0; i < nevronska_mreza->st_plasti; i++)
    {
        // Preverjanje ali se ujema stevilo nevronov
        Plast *plast = &nevronska_mreza->plasti[i];
        assert(plast->st_nevronov == plasti[i]);

        // Za vsak nevron
        for (size_t j = 0; j < plast->st_nevronov; j++)
        {
            Nevron *n = &plast->nevroni[j];

            // Preverjanje ali se ujema st utezi
            assert(n->st_utezi == st_utezi[i_st_utezi++]);

            // Za vsako ute
            for (size_t k = 0; k < n->st_utezi; k++)
            {
                assert(float_cmp(n->utezi[k], utezi[i_utezi++]));
                assert(float_cmp(n->prejsnji_delta[k], prejsni_delta[i_prejsni_delta++]));
            }
        }
    }
    nevronska_mreza_unici(nevronska_mreza);

    remove("test.nm");
}

int main(void)
{
    test_nevronska_mreza();
}