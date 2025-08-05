#define _CRT_SECURE_NO_WARNINGS

#include<stdio.h>
#include"header.h"

void increase() {

	static int x = 0, y = 0;

	printf("x = %d ; y = %d\n", x, y);

	x++;
	y++;
}

//pointer la functie

int nr(int x, int (*fp)(int)) {
	return ((*fp)(x));
}

int pow(int x) {
	return x * x;
}

int main() {

	
	printf("%d", nr(x, pow));

	return 0;
}