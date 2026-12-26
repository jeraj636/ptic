#include <assert.h>
#include <stdio.h>

#include "nevronska_mreza.h"

void test_nevronska_mreza(void)
{
    unsigned int opisovalec_nm[] = {1, 3, 3, 1};

    float eta = 0.3;
    float alfa = 0.5;
    Nevronska_mreza *nevronska_mreza = nevronska_mreza_inicializiraj(opisovalec_nm, 4, eta, alfa);
    if (nevronska_mreza == NULL)
        assert(0);
    Nevronska_mreza_izhod izhod = nevronska_mreza_izhod_inicializiraj(nevronska_mreza);

    if (izhod.st_izhodov != 1) // Ker nima bias
        assert(0);

    // 🆓
    nevronska_mreza_izhod_unici(&izhod);
    nevronska_mreza_unici(nevronska_mreza);
}

int main(void)
{
    test_nevronska_mreza();
}