#include <stdio.h>

#include "zemljevid.h"
#include "nevronska_mreza.h"

int main(void)
{
    printf("Pozdravljen svet! 🖕\n");

    // Ustvarjanje zemljevida 🗺️

    // Opisovalec
    Zemljevid_opisovalec opisovalec = {
        .intervali = {
            {0.0f, 0.25f},  // 💧
            {0.25f, 0.65f}, // ⏳
            {0.65f, 0.84f}, // 🌿
            {0.84f, 0.9f},  // 🏠
            {0.9f, 1.0f},   // 🚫
        }};

    // ASCI prikaz
    Zemljevid_prikaz asci_prikaz = {
        .znaki = {
            "~",
            ".",
            ";",
            "#",
            "X"}};

    Zemljevid *zemljevid = zemljevid_inicializiraj(60, 50, 100.0, 100.0);

    if (zemljevid == NULL)
    {
        printf("Napaka pri inicializaciji zemljevida\n");
        return 0;
    }

    if (-1 == zemljevid_generiraj(zemljevid, 100, opisovalec))
    {
        printf("Napaka pri generiranju zemljevida\n");
        return 0;
    }

    zemljevid_izpis_terminal(zemljevid, asci_prikaz);

    printf("Konec programa 😵\n");

    // Nevronska mreža
    unsigned int opisovalec_nm[] = {1, 2, 3};
    Nevronska_mreza *nevronska_mreza = nevronska_mreza_inicializiraj(opisovalec_nm, 3, 0.0f, 0.0f);
    if (nevronska_mreza == NULL)
    {
        printf("Napaka pri inicializaciji nevronske mreze\n");
        return 0;
    }
    // Čiščenje za sabo
    zemljevid_unici(zemljevid); // 🗺️
}
