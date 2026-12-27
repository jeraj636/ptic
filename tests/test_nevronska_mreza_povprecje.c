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
    unsigned int nm_opisovalec2[] = {1, 2, 2};

    Nevronska_mreza *nm_a = nevronska_mreza_inicializiraj(nm_opisovalec, 3, 0.2, 0.3);
    Nevronska_mreza *nm_b = nevronska_mreza_inicializiraj(nm_opisovalec, 3, 0.2, 0.3);
    Nevronska_mreza *nm_c = nevronska_mreza_inicializiraj(nm_opisovalec2, 3, 0.2, 0.3);

    if (nm_b == NULL || nm_a == NULL)
        assert(0);

    // A
    // 🧠 prvi nevron
    nm_a->plasti[0].nevroni[0].utezi[0] = 0.5;
    nm_a->plasti[0].nevroni[0].prejsnji_delta[0] = 0.2;
    nm_a->plasti[0].nevroni[0].utezi[1] = 0.2;
    nm_a->plasti[0].nevroni[0].prejsnji_delta[1] = 0.5;

    // 🧠 drugi nevron
    nm_a->plasti[1].nevroni[0].utezi[0] = 0.6;
    nm_a->plasti[1].nevroni[0].prejsnji_delta[0] = 0.7;

    // 🧠 tretji nevron
    nm_a->plasti[1].nevroni[1].utezi[0] = 0.8;
    nm_a->plasti[1].nevroni[1].prejsnji_delta[0] = 0.8;

    // B
    // 🧠 prvi nevron
    nm_b->plasti[0].nevroni[0].utezi[0] = 0.5;
    nm_b->plasti[0].nevroni[0].prejsnji_delta[0] = 0.4;
    nm_b->plasti[0].nevroni[0].utezi[1] = 0.4;
    nm_b->plasti[0].nevroni[0].prejsnji_delta[1] = 0.5;

    // 🧠 drugi nevron
    nm_b->plasti[1].nevroni[0].utezi[0] = 0.4;
    nm_b->plasti[1].nevroni[0].prejsnji_delta[0] = 0.3;

    // 🧠 tretji nevron
    nm_b->plasti[1].nevroni[1].utezi[0] = 0.16;
    nm_b->plasti[1].nevroni[1].prejsnji_delta[0] = 0.6;

    Nevronska_mreza *pov = nevronska_mreza_povprecje(nm_a, nm_c);
    assert(NULL == pov);

    pov = nevronska_mreza_povprecje(nm_a, nm_b);

    assert(NULL != pov);

    // 🧠 Prvi nevron
    assert(float_cmp(pov->plasti[0].nevroni[0].utezi[0], 0.5));
    assert(float_cmp(pov->plasti[0].nevroni[0].prejsnji_delta[0], 0.3));
    assert(float_cmp(pov->plasti[0].nevroni[0].utezi[1], 0.3));
    assert(float_cmp(pov->plasti[0].nevroni[0].prejsnji_delta[1], 0.5));

    // 🧠 Drugi nevron
    assert(float_cmp(pov->plasti[1].nevroni[0].utezi[0], 0.5));
    assert(float_cmp(pov->plasti[1].nevroni[0].prejsnji_delta[0], 0.5));

    // 🧠 Tretji nevron
    assert(float_cmp(pov->plasti[1].nevroni[1].utezi[0], 0.48));
    assert(float_cmp(pov->plasti[1].nevroni[1].prejsnji_delta[0], 0.7));

    nevronska_mreza_unici(nm_a);
    nevronska_mreza_unici(nm_b);
    nevronska_mreza_unici(pov);
}

int main(void)
{
    test_nevronska_mreza();
}