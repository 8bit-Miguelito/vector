#include <string.h>
#include <stdio.h>
#include <stdbool.h>

#include "vec.h"

bool test_init()
{
    vector* v = vector_init();
    destroy(v);

    return true;
}

int main()
{
    if (!test_init())
    {
        printf("vector_init function failed\n");
    }
    else
    {
        printf("vector_init PASSED\n");
    }

    return 0;
}