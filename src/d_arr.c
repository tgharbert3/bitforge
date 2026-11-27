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

	d_array = init();
	if (d_array != NULL) {
		printf("LEN: %ld\n", d_array->len);
		printf("CAP: %ld\n", d_array->cap);
	}

	printf("Inserting 0 into index 0\n");
	bool success = da_insert(d_array, 0, 0);
	printf("Success? %s\n", success ? "True" : "False");

	printf("Inserting 1 into index 1\n");
	success = da_insert(d_array, 1, 1);
	printf("Success? %s\n", success ? "True" : "False");

	printf("Appendeing 2\n");
	success = append(d_array, 2);
	
	printf("Prepending 3\n");
	success = prepend(d_array, 3);

	print_array(d_array);
}

static void terminate(char *message)
{
	printf("%s\n", message);
	exit(EXIT_FAILURE);
}


D_Array init()
{
	D_Array arr = malloc(sizeof(struct Dynamic_Array_T));
	if (arr == NULL)
		terminate("Error: Unable allocate Dynamic Array");
	arr->cap = DEFAULT_SIZE;
	arr->len = 0;
	arr->arr = malloc(DEFAULT_SIZE * sizeof(int));
	if (arr->arr == NULL)
		terminate("Error: Unable to allocate Dynamic Array");

	return arr;
}

bool da_insert(D_Array da, size_t index, Item i)
{
	assert(da != NULL);

	if (index > da->cap)
		return false;

	da->arr[index] = i;
	da->len++;

	return true;
}

bool append(D_Array da, Item i)
{
	assert(da != NULL);

	if (da->len >= da->cap)
		return false;

	da->arr[da->len] = i;
	da->len++;

	return true;
}

bool prepend(D_Array da, Item i)
{
	Item new_value = i;
	size_t index = 0;
	Item tmp;

	if ((da->len + 1) >= da->cap)
		return false;

	while (index < da->len + 1) {
		tmp = da->arr[index];
		da->arr[index] = new_value;
		new_value = tmp;
		++index;
	}

	da->len++;
	return true;
}

void print_array(D_Array da)
{
	for (size_t i = 0; i < da->len; i++) {
		printf("Item: %d\n", da->arr[i]);
	}
}


