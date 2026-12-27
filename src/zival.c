#include "zival.h"

#include "nevronska_mreza.h"
#include "zival_vrsta.h"

Zival *zival_inicializiraj(const Zival_vrsta *vrsta, Nevronska_mreza *mozgani, vec2 pozicija)
{
    // ⚙️ Rezervacija pomnilnika
    Zival *nova_zival = (Zival *)malloc(sizeof(Zival));

    // Nastavljanje vrednosti
    nova_zival->vrsta = vrsta;
    nova_zival->mozgani = mozgani;
    nova_zival->smer = vec2_inicializiraj(1, 0);

    // Fizika 🏃
    nova_zival->fizika.pozicija = pozicija;

    // Psiha 🧠
    nova_zival->psihologija.energija = 1;
    nova_zival->psihologija.lakota = 0;
    nova_zival->psihologija.pohota = 0;
    nova_zival->psihologija.strah = 0;
    nova_zival->psihologija.utrujenost = 0;
    nova_zival->psihologija.zeja = 0;

    // Vračanje živali
    return nova_zival;
}

Zival *zival_inicializiraj_nakljucno(const Zival_vrsta *vrsta, vec2 pozicija)
{
    unsigned int opisovalec[4] = {
        104,
        128,
        64,
        7};
    Nevronska_mreza *mozgani = nevronska_mreza_inicializiraj(opisovalec, 4, 0.0, 0.0);
    return zival_inicializiraj(vrsta, mozgani, pozicija);
}

Zival *zival_inicializiraj_iz_daoteke(const Zival_vrsta *vrsta, const char *pot_do_nevronske_mreze, vec2 pozicija)
{
    Nevronska_mreza *mozgani = nevronska_mreza_inicializiraj_iz_datoteke(pot_do_nevronske_mreze);
    return zival_inicializiraj(vrsta, mozgani, pozicija);
}

int zival_unici(Zival *zival)
{
    nevronska_mreza_unici(zival->mozgani);
    free(zival);
    return 0;
}