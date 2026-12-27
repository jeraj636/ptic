#include "vec2.h"

#include <math.h>

vec2 vec2_inicializiraj(float x, float y)
{
    vec2 out = {
        .x = x,
        .y = y};

    return out;
}
vec2 vec2_normalizidaj(vec2 a)
{
    float d = vec2_dolzina(a);
    vec2 out = {
        .x = a.x / d,
        .y = a.y / d};
    return out;
}

float vec2_dolzina(vec2 a)
{
    return sqrtf(a.x * a.x + a.y * a.y);
}

vec2 vec2_skaliraj(vec2 a, float b)
{
    a.x *= b;
    a.y *= b;
    return a;
}

vec2 vec2_sestej(vec2 a, vec2 b)
{
    a.x += b.x;
    a.y += b.y;
    return a;
}

int vec2_blizu(vec2 a, vec2 b, float napaka)
{
    float dx = a.x - b.x;
    float dy = a.y - b.y;
    return sqrtf(dx * dx + dy * dy) < napaka;
}