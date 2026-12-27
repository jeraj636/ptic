#include <assert.h>
#include <stdio.h>

#include "vec2.h"

void test_inicializacija(void)
{
    vec2 v = vec2_inicializiraj(0.0f, 0.0f);
    vec2 v1 = vec2_inicializiraj(-0.0f, 0.0f);
    vec2 v2 = vec2_inicializiraj(-1.0, 1.0);

    if (0.0 != v.x || 0.0 != v.y)
        assert(0);

    if (0.0 != v1.x || 0.0 != v1.y)
        assert(0);

    if (-1 != v2.x || 1 != v2.y)
        assert(0);
}

int main(void)
{
    test_inicializacija();
}