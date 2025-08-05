#define _CRT_SECURE_NO_WARNINGS

#include<stdio.h>
#include<stdlib.h>
#include<stdarg.h>

// argv - vector de siruri de caractere

int main(int argc, char **argv) {
	/*
	char vector[10] = { 'b','b','b','b','b','b','b','b','b','\0'};

	printf("%s\n", vector);

	scanf("%d", &vector[3]);

	printf("%s", vector);
	

	int vector[] = { 1,2, 3, 4, 5, 5, 42, 43, 99};


	int* p = vector;
	int** q;
	q = &p;

	printf("%p\n", &p + 3);
	printf("%p", &p);
	*/

	char* name;
	int nr;

	nr = atoi(argv[1]);
	name = argv[2];
	
	for (int i = 0; i < nr; i++) {
		printf("%s\n", name);
	}

	/*char* b1, * b2;

	b1 = argv[1];
	b2 = argv[2];

	

	for (int i = 1; i <argc; i++) {
		printf("%s\n", argv[i]);
	}
	*/
	// de vazut!!!

	return 0;
}