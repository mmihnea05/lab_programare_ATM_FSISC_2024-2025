#define _CRT_SECURE_NO_WARNINGS

#include<stdio.h>
#include<stdlib.h>
#include"structs.h"

void create_buffer(DynamicBuffer* buffer, int initial_capacity);
void insert(DynamicBuffer* buffer, int element);
void remove(DynamicBuffer* buffer);
void insert_remove(DynamicBuffer* buffer);

void main() {

	DynamicBuffer buffer;

	create_buffer(&buffer, 10);
	insert_remove(&buffer);

	free(buffer.data);
}



void create_buffer(DynamicBuffer *buffer, int initial_capacity) {

	buffer->data = (int*)malloc(initial_capacity * sizeof(int));
	if (buffer->data == NULL) {
		printf("Eroare la alocarea dinamica.");
		exit(0);
	}

	buffer->size = 0;
	buffer->capacity = initial_capacity;

}

void insert(DynamicBuffer* buffer, int element) {

	if (buffer->size < buffer->capacity) {

		buffer->data[buffer->size] = element;
		buffer->size = buffer->size + 1;

	}
	else if (buffer->size >= buffer->capacity) {

		buffer->capacity = buffer->capacity + (0.1 * buffer->capacity);

		int* temp = (int*)realloc(buffer->data, buffer->capacity * sizeof(int));
		if (temp) {
			buffer->data = temp;
		}
		
		buffer->data[buffer->size] = element;
		buffer->size = buffer->size + 1;

		printf("Dimensiunea vectorului a crescut cu 10%%\n");

	}

}

void remove(DynamicBuffer* buffer) {

	if (buffer->size < (buffer->capacity - (0.2 * buffer->capacity))) {

        buffer->size = buffer->size - 1;
		buffer->data[buffer->size] = 0;
		buffer->capacity = buffer->capacity - (0.1 * buffer->capacity);

		int* temp = (int*)realloc(buffer->data, buffer->capacity * sizeof(int));
		if (temp) {
			buffer->data = temp;
		}
		printf("Dimensiunea vectorului a scazut cu 10%%\n");

	}
	else {

		buffer->size = buffer->size - 1;
		buffer->data[buffer->size] = 0;

	}

}

void insert_remove(DynamicBuffer* buffer) {

	int i;

	for (i = 0; i < 12; i++) {
		insert(buffer, 5);
	}

	for (i = 0; i < 7; i++) {
		remove(buffer);
	}

}