#include <assert.h>

#include <stdio.h>

#include "datoteka.h"

void test_preveri_koncnico(void)
{

    assert(0 == preveri_koncnico_datoteke("test.nm", ".nm"));
    assert(0 != preveri_koncnico_datoteke("test.nam", ".nm"));
    assert(0 != preveri_koncnico_datoteke("test.nm.nam", ".nm"));
    assert(0 == preveri_koncnico_datoteke("test.nm.nam.nm", ".nm"));
}

int main(void)
{
    test_preveri_koncnico();
}