#include <assert.h>
#include <stdio.h>
#include "nevronska_mreza.h"
int preveri_kompatibilnost(Nevronska_mreza *a, Nevronska_mreza *b);

void test_nevronska_mreza(void)
{
    unsigned int opisovalec_nm1[] = {1, 3, 3, 1};
    unsigned int opisovalec_nm2[] = {1, 2, 3, 1};
    unsigned int opisovalec_nm3[] = {1, 3, 3, 1};
    unsigned int opisovalec_nm4[] = {1, 3, 3, 3};
    float eta = 0.3;
    float alfa = 0.5;

    Nevronska_mreza *nevronska_mreza1 = nevronska_mreza_inicializiraj(opisovalec_nm1, 4, eta, alfa);
    Nevronska_mreza *nevronska_mreza2 = nevronska_mreza_inicializiraj(opisovalec_nm2, 4, eta, alfa);
    Nevronska_mreza *nevronska_mreza3 = nevronska_mreza_inicializiraj(opisovalec_nm3, 4, eta, alfa);
    Nevronska_mreza *nevronska_mreza4 = nevronska_mreza_inicializiraj(opisovalec_nm4, 4, eta, alfa);
    if (nevronska_mreza1 == NULL || nevronska_mreza2 == NULL || nevronska_mreza3 == NULL || nevronska_mreza4 == NULL)
        assert(0);

    // 1 == 3
    assert(0 != preveri_kompatibilnost(nevronska_mreza1, nevronska_mreza2));
    assert(0 != preveri_kompatibilnost(nevronska_mreza2, nevronska_mreza1));
    assert(0 == preveri_kompatibilnost(nevronska_mreza2, nevronska_mreza2));
    assert(0 != preveri_kompatibilnost(nevronska_mreza4, nevronska_mreza3));
    assert(0 == preveri_kompatibilnost(nevronska_mreza1, nevronska_mreza3));

    nevronska_mreza_unici(nevronska_mreza1);
    nevronska_mreza_unici(nevronska_mreza2);
    nevronska_mreza_unici(nevronska_mreza3);
    nevronska_mreza_unici(nevronska_mreza4);
}

int main(void)
{
    test_nevronska_mreza();
}