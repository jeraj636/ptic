#ifndef ZIVAL_VRSTA_H
#define ZIVAL_VRSTA_H
/*
 * ============================================================
 * IZGLED DATOTEKE 🗺️
 * ============================================================
 */

#if 0
masa // float
max_hitrost // float
max_moc // float
max_razdalja // float
fow // float (rad)
#endif

/*
 * ============================================================
 * PRIMER(i) UPORABE 🗺️
 * ============================================================
 */
#if 0

const char *ime_dat = "test.zival";

// Branje iz datoteke
Zival_vrsta *vrsta = zival_vrsta_inicializiraj("neki.ttttt");

// Sproščanje pomnilnika
zival_vrsta_unici(vrsta);

#endif

/*
* Podatki, ki opisujejo vid vrste

*/
typedef struct Zival_vrsta_vid
{
    float max_razdalja;
    float fow;
} Zival_vrsta_vid;

/*
* Podatki, ki opisujejo splosne fizikalne podatke vrste

*/
typedef struct Zival_vrsta_fizika
{
    float masa;
    float max_hitrost;
    float max_moc;
} Zival_vrsta_fizika;

/*
 * Struktura, ki opisuje podatke o določeni živalski vrsti

*/
typedef struct Zival_vrsta
{
    Zival_vrsta_fizika fizika;
    Zival_vrsta_vid vid;
} Zival_vrsta;

/*
 * Iz datoteke .zival nalozi podatke o vrsti
@param pot_do_datoteke pot_do_datoteke ki vsebuje podatke o vrsti
! vnre NULL, ko se kaj zatakne
*/
Zival_vrsta *zival_vrsta_inicializiraj(const char *pot_do_datoteke);

/*
* 🆓 Sprosti pomnilnik živalske vrste
@param zival_vrsta, kazalec, do strukture, ki je za sprostiti
! vrne -1, ko se nekaj zatakne
*/
int zival_vrsta_unici(Zival_vrsta *zival_vrsta);

#endif