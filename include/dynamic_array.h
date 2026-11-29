#ifndef DYNAMIC_ARRAY
#define DYNAMIC_ARRAY

#include <stdlib.h>
#include <stdbool.h>

#define DEFAULT_SIZE 5

typedef struct Dynamic_Array_T *D_Array;
typedef int Item;

size_t da_get_len(D_Array da);
D_Array da_create();
bool da_is_empty(D_Array da);
bool da_insert(D_Array da, size_t index, Item i);
bool da_append(D_Array da, Item i);
bool da_prepend(D_Array da, Item i);
int da_get_item_index(D_Array da, Item i);
Item da_pop_head(D_Array da);
Item da_pop_tail(D_Array da);
Item da_pop_index(D_Array da, size_t index);
void da_destroy(D_Array da);
void da_print_array(D_Array da);

#endif
