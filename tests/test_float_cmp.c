#include <assert.h>

#include "pomagac.h"

void test_float_cmp()
{
    assert(float_cmp(0.5, 0.5));
    assert(float_cmp(0.2, 0.2));
    assert(!float_cmp(0.2, 0.1));
    assert(!float_cmp(0.7, 0.1));
    assert(!float_cmp(1.7, 1.1));
    assert(!float_cmp(6.7, 67));
    assert(float_cmp(6.7, 6.7));
}
int main()
{
    test_float_cmp();
}