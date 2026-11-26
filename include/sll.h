#ifndef SLL_H
#define SLL_H

#include <stddef.h>

typedef struct Linked_List_T *SLL;

typedef int Item;

SLL create_list(void);
void prepend(SLL ll, Item i);
void append(SLL ll, Item i);
void print_list(SLL ll);

#endif
