#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#include "nevronska_mreza.h"

void test_nevronska_mreza(void)
{
    unsigned int opisovalec_nm[] = {2, 16, 16, 1};
    /* ! Logični AND
    1, 1 -> 1
    0, 1 -> 0
    1, 0 -> 0
    0, 0 -> 0
    */
    float eta = 0.3;
    float alfa = 0.0;
    Nevronska_mreza *nevronska_mreza = nevronska_mreza_inicializiraj(opisovalec_nm, 4, eta, alfa);

    if (nevronska_mreza == NULL)
        assert(0);

    Nevronska_mreza_izhod izhod = nevronska_mreza_izhod_inicializiraj(nevronska_mreza);
    Nevronska_mreza_izhod privakovan_izhod = nevronska_mreza_izhod_inicializiraj(nevronska_mreza);

    // Treniranje nevronske mreze
    srand(67);
    for (size_t i = 0; i < 10000; i++)
    {
        float v = (float)((int)(2 * rand() / ((float)RAND_MAX + 1.0f)));  // vrne  0 ali 1
        float v2 = (float)((int)(2 * rand() / ((float)RAND_MAX + 1.0f))); // vrne  0 ali 1
        float r = fmax(v + v2 - 1.0, 0.0);
        float vhodi[2] = {v, v2};

        privakovan_izhod.izhodi[0] = r;

        nevronska_mreza_pozeni(vhodi, 2, nevronska_mreza, &izhod);
        nevronska_mreza_vzvratna_propaganda(nevronska_mreza, privakovan_izhod);
    }

    srand(100);
    for (int i = 0; i < 100; i++)
    {
        float v = (float)((int)(2 * rand() / ((float)RAND_MAX + 1.0f)));  // vrne  0 ali 1
        float v2 = (float)((int)(2 * rand() / ((float)RAND_MAX + 1.0f))); // vrne  0 ali 1
        float r = fmax(v + v2 - 1.0, 0.0);
        float vhodi[2] = {v, v2};

        nevronska_mreza_pozeni(vhodi, 2, nevronska_mreza, &izhod);
        assert(roundf(izhod.izhodi[0]) == r);
    }
    nevronska_mreza_izhod_unici(&privakovan_izhod);
    nevronska_mreza_izhod_unici(&izhod);
    nevronska_mreza_unici(nevronska_mreza);
}

int main(void)
{
    test_nevronska_mreza();
}