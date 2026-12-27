#ifndef VEC2
#define VEC2
typedef struct vec2
{
    float x;
    float y;
} vec2;

/*
* Nastavljanje začetnih vrednosti
@param x X komponenta vektorja
@param y Y komponenta vektorja
*/
vec2 vec2_inicializiraj(float x, float y);
vec2 vec2_normalizidaj(vec2 a);
float vec2_dolzina(vec2 a);
vec2 vec2_skaliraj(vec2 a, float b);
vec2 vec2_sestej(vec2 a, vec2 b);
int vec2_blizu(vec2 a, vec2 b, float napaka);
#endif