#include "zemljevid.h"
Tip_povrsja internal_zemljevid_preslikaj_interval_tip_polja(float vr, const Zemljevid_opisovalec zemljevid_opisovalec);
#include <assert.h>
#include <stdio.h>

void test_preslikaj(void)
{
    /*
    Zemljevid_opisovalec opisovalec = {
        .intervali = {
            {0.0f, 0.2f}, // 💧
            {0.2f, 0.3f}, // ⏳
            {0.3f, 0.6f}, // 🌿
            {0.6f, 0.7f}, // 🏠
            {0.7f, 1.0f}, // 🚫
        }};

        */
    Zemljevid_opisovalec opisovalec = {
        .intervali = {
            {0.0f, 0.1f},  // 💧
            {0.1f, 0.4f},  // ⏳
            {0.4f, 0.85f}, // 🌿
            {0.85f, 0.9f}, // 🏠
            {0.9f, 1.0f},  // 🚫
        }};
    assert(ZEMLJEVID_VODA == internal_zemljevid_preslikaj_interval_tip_polja(0.01, opisovalec));
    assert(ZEMLJEVID_PESEK == internal_zemljevid_preslikaj_interval_tip_polja(0.2, opisovalec));
    assert(ZEMLJEVID_PESEK == internal_zemljevid_preslikaj_interval_tip_polja(0.25, opisovalec));
    assert(ZEMLJEVID_PESEK == internal_zemljevid_preslikaj_interval_tip_polja(0.299, opisovalec));
    assert(ZEMLJEVID_TRAVA == internal_zemljevid_preslikaj_interval_tip_polja(0.41, opisovalec));
    assert(ZEMLJEVID_TRAVA == internal_zemljevid_preslikaj_interval_tip_polja(0.5, opisovalec));
    assert(ZEMLJEVID_ZATOCISCE == internal_zemljevid_preslikaj_interval_tip_polja(0.85, opisovalec));
    assert(ZEMLJEVID_ZATOCISCE == internal_zemljevid_preslikaj_interval_tip_polja(0.89, opisovalec));
    assert(ZEMLJEVID_OVIRA == internal_zemljevid_preslikaj_interval_tip_polja(0.9, opisovalec));
    assert(ZEMLJEVID_TIP_NAPAKA == internal_zemljevid_preslikaj_interval_tip_polja(1.1, opisovalec));
    assert(ZEMLJEVID_TIP_NAPAKA == internal_zemljevid_preslikaj_interval_tip_polja(-1.0, opisovalec));
}

int main(void)
{
    test_preslikaj();
}