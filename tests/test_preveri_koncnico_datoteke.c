#include <assert.h>

#include <stdio.h>

int preveri_koncnico_datoteke(const char *dototeka_pot);
#include "nevronska_mreza.h"

void test_preveri_koncnico(void)
{

    assert(0 == preveri_koncnico_datoteke("test.nm"));
    assert(0 != preveri_koncnico_datoteke("test.nam"));
    assert(0 != preveri_koncnico_datoteke("test.nm.nam"));
    assert(0 == preveri_koncnico_datoteke("test.nm.nam.nm"));
}

int main(void)
{
    test_preveri_koncnico();
}