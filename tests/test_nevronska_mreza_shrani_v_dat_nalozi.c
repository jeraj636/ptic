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
    unsigned int nm_opisovalec[] = {1, 2, 1};
    Nevronska_mreza *nm = nevronska_mreza_inicializiraj(nm_opisovalec, 3, 0.2, 0.3);

    if (nm == NULL)
        assert(0);

    // 🧠 prvi nevron
    nm->plasti[0].nevroni[0].utezi[0] = 0.5;
    nm->plasti[0].nevroni[0].prejsnji_delta[0] = 0.2;
    nm->plasti[0].nevroni[0].utezi[1] = 0.2;
    nm->plasti[0].nevroni[0].prejsnji_delta[1] = 0.5;

    // 🧠 drugi nevron
    nm->plasti[1].nevroni[0].utezi[0] = 0.6;
    nm->plasti[1].nevroni[0].prejsnji_delta[0] = 0.7;

    // 🧠 tretji nevron
    nm->plasti[1].nevroni[1].utezi[0] = 0.8;
    nm->plasti[1].nevroni[1].prejsnji_delta[0] = 0.8;

    nevronska_mreza_shrani_v_datoteko(nm, "test.nm");

    Nevronska_mreza *nm_preb = nevronska_mreza_inicializiraj_iz_datoteke("test.nm");

    assert(nm->st_plasti == nm_preb->st_plasti);
    assert(float_cmp(nm->eta, nm_preb->eta));
    assert(float_cmp(nm->alfa, nm_preb->alfa));

    // Za vsako plast
    for (size_t i = 0; i < nm->st_plasti; i++)
    {
        Plast *p1 = &nm->plasti[i];
        Plast *p2 = &nm_preb->plasti[i];
        assert(p1->st_nevronov == p2->st_nevronov);

        // Za vsak nevron
        for (size_t j = 0; j < p1->st_nevronov; j++)
        {
            Nevron *n1 = &p1->nevroni[j];
            Nevron *n2 = &p2->nevroni[j];
            assert(n1->st_utezi == n2->st_utezi);

            // Za vsako utez
            for (size_t k = 0; k < n1->st_utezi; k++)
            {
                assert(float_cmp(n1->utezi[k], n2->utezi[k]));
                assert(float_cmp(n1->prejsnji_delta[k], n2->prejsnji_delta[k]));
            }
        }
    }

    nevronska_mreza_unici(nm);
    nevronska_mreza_unici(nm_preb);
    remove("test.nm");
}

int main(void)
{
    test_nevronska_mreza();
}