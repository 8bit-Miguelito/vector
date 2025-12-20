#include <stdio.h>

#ifndef VEC_FILE_H
#define VEC_FILE_H

typedef struct vector vector;

void resize(vector* v);
void* vector_init();
int size(vector* v);
void push_back(vector* v, void* data);
void* at(vector* v, size_t idx);
void* pop(vector* v);
void destroy(vector* v);

//For testing purposes
size_t get_cap(vector* v);
void* get_array(vector* v);


#endif