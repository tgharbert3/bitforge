#ifndef DYNAMIC_ARRAY
#define DYNAMIC_ARRAY

#include <stdlib.h>
#include <stdbool.h>

#define DEFAULT_SIZE 5

typedef struct Dynamic_Array_T *D_Array;
typedef int Item;

D_Array init();
bool da_insert(D_Array da, size_t index, Item i);
bool append(D_Array da, Item i);
bool prepend(D_Array da, Item i);
void print_array(D_Array da);

#endif
