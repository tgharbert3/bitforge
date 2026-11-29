#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <assert.h>
#include "../include/sll.h"

struct Node {
	Item data;
	struct Node *next;
} ;

struct Linked_List_T {
	struct Node *head;
	struct Node *tail;
	size_t len;
};

static void terminate(const char *message)
{
	printf("%s\n", message);
	exit(EXIT_FAILURE);
}

static struct Node *create_node(Item i)
{
	struct Node *ptr = malloc(sizeof(struct Node));
	if (ptr == NULL) {
		terminate("Error Creating Node");
	}

	ptr->data = i;
	ptr->next = NULL;

	return ptr;
}

bool is_empty(SLL ll)
{
	return (ll->head == NULL && ll->tail == NULL);
}

SLL create_list(void)
{
	struct Linked_List_T *list = malloc(sizeof(struct Linked_List_T));
	if (list == NULL) {
		terminate("Error creating list, Exiting");
	}
	list->head = NULL;
	list->tail = NULL;
	list->len = 0;

	return list;
}

void prepend(SLL ll, Item i)
{
	assert(ll != NULL);

	struct Node *new_node = create_node(i);

	if (is_empty(ll)) {
		ll->head = new_node;
		ll->tail = new_node;
	} else {
		new_node->next = ll->head;
		ll->head = new_node;
	}
	ll->len++;
}

void append(SLL ll, Item i)
{
	assert(ll != NULL);

	struct Node *new_node = create_node(i);

	if (is_empty(ll)) {
		ll->head = new_node;
		ll->tail = new_node;
		ll->len++;
		return;
	}

	struct Node *curr = ll->head;

	while (curr->next != NULL) {
		curr = curr->next;
	}
	
	curr->next = new_node;
	ll->tail = new_node; 
	ll->len++;
}

Item pop_head(SLL ll)
{
	assert(ll != NULL);

	struct Node *old_head = ll->head;
	Item i;

	if (is_empty(ll))
		terminate("Error: cannot pop an empty list");

	i = old_head->data;
	ll->head = old_head->next;
	free(old_head);
	ll->len--;
	
	return i;
}

Item pop_tail(SLL ll)
{
	assert(ll != NULL);

	struct Node *curr = ll->head;
	struct Node *prev = NULL;
	Item i;

	if (is_empty(ll))
		terminate("Error: cannont pop an empty list");

	if (ll->head == ll->tail && ll->len == 1) {
		i = curr->data;
		ll->head = NULL;
		ll->tail = NULL;
	} else {
		while (curr->next != NULL) {
			prev = curr;
			curr = curr->next;
		}

		i = curr->data;
		ll->tail = prev;
		prev->next = NULL;
	}
	ll->len--;

	free(curr);
	return i;
}

bool search(SLL ll, Item i)
{
	assert(ll != NULL);

	if (is_empty(ll)) {
		printf("List is Empty");
		return false;
	}

	struct Node *curr = ll->head;

	while (curr != NULL) {
		if (curr->data == i)
			return true;
		curr = curr->next;
	}

	return false;
}

int get_index(SLL ll, Item i)
{

	assert(ll != NULL);

	if (is_empty(ll))
		terminate("Error: cannot pop an empty list");

	struct Node *curr = ll->head;
	int index = 0;

	while (curr != NULL) {
		if (curr->data == i) {
			return index;
		}
		curr = curr->next;
		index++;
	}

	return -1;
}

void destroy_head(SLL ll) {
	assert(ll != NULL);

	if (is_empty(ll))
		terminate("Error: cannot destroy an empty list");

	struct Node *old_head = ll->head;

	ll->head = ll->head->next;
	free(old_head);

	return;
}


void destroy_node(SLL ll, Item i) {

	assert(ll != NULL);

	if (is_empty(ll))
		terminate("Error: cannot pop an empty list");

	struct Node *curr = ll->head;
	struct Node *prev = NULL;

	// Only 1 node in list
	if (ll->head == ll->tail && ll->len == 1) {
		if (curr->data == i) {
			ll->head = NULL;
			ll->tail = NULL;
			free(curr);
			return;
		}
	}

	// Node to remove is the head
	if (ll->head->data == i) {
		destroy_head(ll);
		return;
	}

	// We know the list is more than one and it is not the head node
	while (curr != NULL) {
		prev = curr;
		curr = curr->next;
		if (curr->data == i) {
			prev->next = curr->next;
			free(curr);
			return;
		}
	}
}

void print_list(SLL ll)
{
	struct Node *curr = ll->head;

	while (curr != NULL) {
		printf("Payload: %d\n", curr->data);
		curr = curr->next;
	}
	printf("\n");
}
