#include <stdio.h>
#include <errno.h>
#include <stdlib.h>
#include <assert.h>
#include "../include/dynamic_array.h"

struct Dynamic_Array_T {
	size_t cap;
	size_t len;
	int *arr;
};

int main()
{
	D_Array d_array;

	d_array = da_create();
	bool empty = da_is_empty(d_array);
	printf("Is Empty: %s\n", empty ? "True" : "False");

	printf("\nInserting 0 into index 0\n");
	bool success = da_insert(d_array, 0, 0);
	printf("Success? %s\n", success ? "True" : "False");

	printf("Inserting 1 into index 1\n");
	success = da_insert(d_array, 1, 1);
	printf("Success? %s\n", success ? "True" : "False");

	printf("Appendeing 2\n");
	success = da_append(d_array, 2);
	
	printf("Prepending 3\n");
	success = da_prepend(d_array, 3);
	da_print_array(d_array);

	printf("\nPrepending 4, Should increase capacity\n");
	success = da_prepend(d_array, 4);
	printf("Success? %s\n", success ? "True" : "False");

	empty = da_is_empty(d_array);
	printf("\nIs Empty: %s\n", empty ? "True" : "False");


	da_print_array(d_array);

	printf("\nGetting index for item 2\n");
	int index = da_get_item_index(d_array, 2);
	printf("Index: %d\n", index);

	printf("\nGetting index for item 5\n");
	index = da_get_item_index(d_array, 5);
	printf("Index: %d\n", index);

	printf("\nPopping head: \n");
	int head = da_pop_head(d_array);
	printf("Head: %d\n", head);
	da_print_array(d_array);

	printf("\nPopping tail: \n");
	int tail = da_pop_tail(d_array);
	printf("Tail: %d\n", tail);
	da_print_array(d_array);

	printf("\nPopping index 1: \n");
	Item item = da_pop_index(d_array, (size_t) 1);
	printf("Index 1: %d\n", item);
	da_print_array(d_array);

	size_t len = da_get_len(d_array);
	printf("\nLEN: %ld\n", len);

	da_destroy(d_array);
}

static void terminate(char *message)
{
	printf("%s\n", message);
	exit(EXIT_FAILURE);
}

static bool increase_capacity(D_Array da)
{
	assert(da != NULL);

	size_t new_cap = (da->cap * 3) / 2;

	int *new_ptr = realloc(da->arr, new_cap * sizeof (*da->arr));
	if (new_ptr == NULL) {
		return false;
	}

	da->arr = new_ptr;
	da->cap = new_cap;

	return true;
}

size_t da_get_len(D_Array da)
{
	assert(da != NULL);

	return da->len;
}

D_Array da_create(void)
{
	D_Array arr = malloc(sizeof(struct Dynamic_Array_T));
	if (arr == NULL)
		return NULL;
	arr->cap = DEFAULT_SIZE;
	arr->len = 0;
	arr->arr = malloc(DEFAULT_SIZE * sizeof(int));
	if (arr->arr == NULL) {
		free(arr);
		return NULL;
	}

	return arr;
}

bool da_is_empty(D_Array da)
{
	assert(da != NULL);

	return (da->len == 0);
}

bool da_insert(D_Array da, size_t index, Item i)
{
	assert(da != NULL);

	if (index > da->len)
		return false;

	if (da->len == da->cap) {
		bool rc = increase_capacity(da);
		if (!rc)
			return false;
	}

	size_t idx = da->len;
	
	while (idx > index) {
		da->arr[idx] = da->arr[idx - 1];
		--idx;
	}
	da->arr[index] = i;
	da->len++;

	return true;
}

bool da_append(D_Array da, Item i)
{
	assert(da != NULL);

	if (da->len >= da->cap) {
		bool rc = increase_capacity(da);
		if (!rc)
			return false;
	}

	da->arr[da->len] = i;
	da->len++;

	return true;
}

bool da_prepend(D_Array da, Item i)
{
	assert(da != NULL);

	size_t index = da->len;

	if (da->len == da->cap) {
		bool rc = increase_capacity(da);
		if (!rc)
			return false;
	}

	while (index > 0) {
		da->arr[index] = da->arr[index - 1];
		index--;
	}
	da->arr[0] = i;
	da->len++;
	return true;
}

int da_get_item_index(D_Array da, Item i)
{
	for (size_t elem = 0; elem < da->len; elem++) {
		if (i == da->arr[elem])
			return (int) elem;
	}

	return -1;
}

Item da_pop_head(D_Array da)
{
	assert(da != NULL);

	if (da->len < 1)
		return NULL;

	Item i = da->arr[0];

	size_t index = 0;

	while (index + 1 < da->len) {
		da->arr[index] = da->arr[index + 1];
		++index;
	}
	da->len--;

	return i;
}

Item da_pop_tail(D_Array da)
{
	assert(da != NULL);

	if (da->len < 1)
		return NULL;

	Item i = da->arr[da->len - 1];
	da->len--;

	return i;
}

Item da_pop_index(D_Array da, size_t index)
{
	assert(da != NULL);

	if (index >= da->len)
		return NULL;

	Item i = da->arr[index];
	
	while (index + 1 < da->len) {
		da->arr[index] = da->arr[index + 1];
		++index;
	}
	da->len--;
	return i;
}

void da_destroy(D_Array da)
{
	free(da->arr);
	free(da);
}

void da_print_array(D_Array da)
{
	assert(da != NULL);

	for (size_t i = 0; i < da->len; i++) {
		printf("Item: %d\n", da->arr[i]);
	}
}
