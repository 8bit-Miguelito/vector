#include "vec.h"

typedef struct vector
{
    void* data;
    unsigned int front;
    unsigned int capacity;
    unsigned int size;
} vector;

void vector_init(vector* v)
{
    v = (vector*)malloc(sizeof(vector));
    v->data = malloc();
}