#include <stdio.h>
#include <stdbool.h>

#ifndef VEC_FILE_H
#define VEC_FILE_H

typedef struct vector vector;

void* vector_init(size_t elem_size);
size_t size(vector* v);
bool push_back(vector* v, void* data);
void* at(vector* v, size_t idx);
void* pop(vector* v);
void destroy(vector* v);

//For testing purposes
size_t get_cap(vector* v);
void* get_array(vector* v);


#endif
