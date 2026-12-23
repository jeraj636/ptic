#include "zemljevid.h"
const char *internal_tip_v_asci(Tip_povrsja tip, const Zemljevid_prikaz *zemljevid_prikaz);
#include <assert.h>
#include <stdio.h>
#include <string.h>

void test_preslikaj(void)
{
    Zemljevid_prikaz prikaz = {
        .znaki = {
            "~",
            "▓",
            "▒",
            "█",
            "X"}};

    assert(0 == strcmp("~", internal_tip_v_asci(ZEMLJEVID_VODA, &prikaz)));
    assert(0 == strcmp("▓", internal_tip_v_asci(ZEMLJEVID_PESEK, &prikaz)));
    assert(0 == strcmp("▒", internal_tip_v_asci(ZEMLJEVID_TRAVA, &prikaz)));
    assert(0 == strcmp("█", internal_tip_v_asci(ZEMLJEVID_ZATOCISCE, &prikaz)));
    assert(0 == strcmp("X", internal_tip_v_asci(ZEMLJEVID_OVIRA, &prikaz)));
    assert(0 == strcmp("\0", internal_tip_v_asci(-1, &prikaz)));
    assert(0 == strcmp("\0", internal_tip_v_asci(1000, &prikaz)));
}

int main(void)
{
    test_preslikaj();
}