#include "zemljevid.h"

#include <assert.h>
#include <stdio.h>

void test_at(void)
{

    // Ustvarjanje okolja
    Zemljevid_opisovalec opisovalec = {
        .intervali = {
            {0.0f, 0.1f},  // 💧
            {0.1f, 0.4f},  // ⏳
            {0.4f, 0.85f}, // 🌿
            {0.85f, 0.9f}, // 🏠
            {0.9f, 1.0f},  // 🚫
        }};
    Zemljevid *zemljevid = zemljevid_inicializiraj(10, 10, 1000.0, 1000.0);
    if (zemljevid == NULL)
    {
        assert(0);
    }
    if (-1 == zemljevid_generiraj(zemljevid, 67, opisovalec))
    {
        assert(0);
    }

    // Zdaj bi morali imeti zemljevid
    // Lahko testiram zemljevid_at

    // * Test 1
    if (zemljevid->vsebina[0] != zemljevid_at(zemljevid, vec2_inicializiraj(0, 0)))
    {
        assert(0);
    }
    // * Test 2
    if (zemljevid->vsebina[zemljevid->sirina * zemljevid->visina - 1] != zemljevid_at(zemljevid, vec2_inicializiraj(999.0, 999.0)))
    {
        assert(0);
    }
}

int main(void)
{
    test_at();
}