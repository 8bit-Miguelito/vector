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


void* vector_init(size_t elem_size)
{
    vector* v = (vector*)malloc(sizeof(vector));
    if (v == NULL) return v;

    //Default
    v->capacity = 10;
    v->elem_size = (elem_size == 0) ? 4 : elem_size;
    v->size = 0;

    v->data = malloc(v->elem_size * v->capacity);
    
    return v;
}
    

size_t size(vector* v)
{
    if (v == NULL) return -1;

    return v->size;
}

bool push_back(vector* v, void* data)
{
    if (data == NULL) return false;

    if (v->size == v->capacity)
    {
        v->capacity *= 2;
        void* new_v = realloc(v->data, v->elem_size * v->capacity);

        if (new_v == NULL) return false;
        v->data = new_v;
    }

    char* idx = (char*)v->data + v->elem_size * v->size;
    memmove(idx, data, v->elem_size);
    v->size++; 
    return true;
}

void* at(vector* v, size_t idx)
{
    if (idx >= v->size) return NULL;

    char* dst = (char*)v->data + idx * v->elem_size;
    return dst;
}

void* pop(vector* v)
{
    if (v->size == 0) return NULL;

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
