#ifndef SLL_H
#define SLL_H

#include <stddef.h>

typedef struct Linked_List_T *SLL;

typedef int Item;

SLL create_list(void);
void prepend(SLL ll, Item i);
void append(SLL ll, Item i);
void print_list(SLL ll);
Item pop_head(SLL ll);
Item pop_tail(SLL ll);
bool search(SLL ll, Item i);
int get_index(SLL ll, Item i);
void destroy_head(SLL ll);
void destroy_node(SLL ll, Item i);

#endif
