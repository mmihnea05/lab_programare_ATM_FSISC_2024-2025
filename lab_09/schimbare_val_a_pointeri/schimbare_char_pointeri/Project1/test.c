#define _CRT_SECURE_NO_WARNINGS

#include<stdio.h>

int main() {

	char a = 'M', b = 'B';

	int* p = (int *) & b;

	p = p - 8 / sizeof(char);


	printf("%c", a);

	return 0;
}