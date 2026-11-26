#include <stdio.h>
#include <stdbool.h>
#include "../include/sll.h"

int main()
{
	SLL linked_list = create_list();
	prepend(linked_list, 0);
	append(linked_list, 1);
	print_list(linked_list);
}

