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
#endif