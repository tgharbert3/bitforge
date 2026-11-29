#include <stdio.h>
#include <stdbool.h>
#include "../include/sll.h"

int main()
{
	SLL linked_list = create_list();

	printf("Prepending and appending:\n");
	prepend(linked_list, 0);
	append(linked_list, 1);
	append(linked_list, 2);
	print_list(linked_list);

	printf("Popping Head\n");
	Item i = pop_head(linked_list);
	printf("Popped Item: %d\n", i);
	print_list(linked_list);

	printf("Popping tail\n");
	Item j = pop_tail(linked_list);
	printf("Popped Item: %d\n", j);
	print_list(linked_list);

	printf("Searching for 1\n");
	bool exists = search(linked_list, 1);
	printf("is 1 in the list: %s\n", exists ? "True" : "False");

	printf("Searching for 0\n");
	bool exists1 = search(linked_list, 0);
	printf("is 0 in the list: %s\n\n", exists1 ? "True" : "False");

	printf("Getting index for Item: 1\n");
	int index = get_index(linked_list, 1);
	printf("Index of 1: %d\n\n", index);
}

