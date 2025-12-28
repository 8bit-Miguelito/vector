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
    if (v == NULL) return 0;

    return v->size;
}

//vector currently allows push to happen with incorrect data as long as
//elem_sz is correct
bool push_back(vector* v, const void* data, const size_t elem_sz)
{
    if (v == NULL) return false;
    if (data == NULL) return false;
    
    if (elem_sz != v->elem_size) return false;

    if (v->size == v->capacity)
    {
        size_t new_cap = v->capacity * 2;
        void* new_v = realloc(v->data, v->elem_size * new_cap);

        if (new_v == NULL) return false;

        v->capacity = new_cap;
        v->data = new_v;
    }

    char* idx = (char*)v->data + v->elem_size * v->size;
    memcpy(idx, data, v->elem_size);
    v->size++; 
    return true;
}

void* at(vector* v, size_t idx)
{
    if (v == NULL) return NULL;

    if (idx >= v->size) return NULL;

    char* dst = (char*)v->data + idx * v->elem_size;
    return dst;
}

void* pop(vector* v)
{
    if (v == NULL) return NULL;

    if (v->size == 0) return NULL;

    char* dst = (char*)v->data + (v->size - 1) * v->elem_size;
    
    v->size--;
    return dst;
}

void destroy(vector* v)
{
    if (v == NULL) return;

    free(v->data);
    free(v);
}

//For testing purposes
size_t get_cap(vector* v)
{
    if (v == NULL) return 0;
    return v->capacity;
}

void* get_array(vector* v)
{
    if (v == NULL) return NULL;
    return v->data;
}
