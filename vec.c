#include "vec.h"
#include <string.h>
#include <stdlib.h>

//32  bytes total; 0 padding
//Note: size_t is of type long int
//Alternatively, one can use unsigned int which is 4 bytes
//for a total of 24 bytes of with 4 bytes of padding
typedef struct vector
{
    void* data; //8 bytes

    size_t capacity; //8 bytes
    size_t elem_size; //8 bytes
    size_t size; //8 bytes
} vector;


void* vector_init(void)
{
    vector* v = (vector*)malloc(sizeof(vector));
    if (v == NULL) return v;

    //Default
    v->capacity = 10;
    v->elem_size = 4;
    v->size = 0;

    v->data = malloc(v->elem_size * v->capacity);
    
    return v;
}
    

int size(vector* v)
{
    if (v == NULL) return -1;

    return v->size;
}

void push_back(vector* v, void* data)
{
    if (v->size == v->capacity)
    {
        v->capacity *= 2;
        v = realloc(v, v->elem_size * v->capacity);
    }

    char* idx = (char*)v->data + v->elem_size * v->size;
    memmove(idx, data, v->elem_size);
    v->size++; 
}

void* at(vector* v, size_t idx)
{
    if (idx >= v->size) return NULL;

    char* dst = (char*)v->data + idx * v->elem_size;
    return dst;
}

void* pop(vector* v)
{
    char* dst = (char*)v->data + (v->size - 1) * v->elem_size;
    
    v->size--;
    return dst;
}

void destroy(vector* v)
{
    free(v->data);
    free(v);
}

//For testing purposes
size_t get_cap(vector* v)
{
    return v->capacity;
}

void* get_array(vector* v)
{
    return v->data;
}
