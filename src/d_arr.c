#include <stdlib.h>
#include <stdio.h>
#include <errno.h>

#define DEFAULT_SIZE 5

struct Dynamic_Array {
	size_t cap;
	size_t len;
	int *arr;
};

void init_array(struct Dynamic_Array*, size_t initial_size);
void add_element(struct Dynamic_Array*, int element);
void print_elements(struct Dynamic_Array*);
void increase_capacity(struct Dynamic_Array*);
void free_array(struct Dynamic_Array*);


int main()
{
	struct Dynamic_Array d_arry;

	init_array(&d_arry, (size_t) DEFAULT_SIZE);

	for (int i = 0; i < DEFAULT_SIZE; i++) {
		add_element(&d_arry, i);
	}
	print_elements(&d_arry);
	printf("\n");
	increase_capacity(&d_arry);
	add_element(&d_arry, 6);
	print_elements(&d_arry);
	free_array(&d_arry);
}

void init_array(struct Dynamic_Array* array, size_t initial_size)
{
	array->arr = malloc(initial_size * sizeof(int));
	if (array->arr == NULL) {
		printf("Error allocating Memory %d", errno);
		exit(EXIT_FAILURE);
	}
	array->len = 0;
	array->cap = initial_size;
}

void add_element(struct Dynamic_Array* array, int element)
{
	if (array->len >= array->cap) {
		increase_capacity(array);
	}

	array->arr[array->len] = element;
	array->len++;
}

void increase_capacity(struct Dynamic_Array* array)
{
	int *tmp;
	size_t new_capacity = (array->cap * 3) / 2;
	tmp = reallocarray(array->arr, new_capacity, sizeof(int));
	if (tmp == NULL) {
		printf("Unable to resize array");
	} else {
		array->arr = tmp;
		array->cap = new_capacity;
	}
}

void free_array(struct Dynamic_Array* array)
{
	free(array->arr);
	array->arr = NULL;
	array->len = array->cap = 0;
}

void print_elements(struct Dynamic_Array* array)
{
	for (int i = 0; i < array->cap; i++) {
		printf("Index: %d, Element: %d\n", i, array->arr[i]);
	}
}


