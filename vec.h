#include <stdio.h>

#ifndef VEC_FILE_H
#define VEC_FILE_H

typedef struct vector vector;

void vector_init(vector* v);
unsigned int size(vector* v);
void push_back(vector* v, void* data);
void* at(vector* v, unsigned int idx);
void remove_at(vector* v, unsigned int idx);
void destroy(vector* v);


#endif