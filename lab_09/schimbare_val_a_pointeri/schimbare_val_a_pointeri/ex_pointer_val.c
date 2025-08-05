#define _CRT_SECURE_NO_WARNINGS

#include<stdio.h>

// modific variabila a fara sa accesez adresa variabilei a sau sa folosesc variabila insasi

int main() {

	int a = 0x12345678;
	int b = 0x87654321;

	int* pb = &b;

	// mut adresa variabilei b la variabila a
	// (32 / sizeof(int)) reprezinta distanta de la adresa lui a la adresa lui b
	// distanta de 32 de biti intre cele doua adrese

	pb = pb - 32 / sizeof(int);


	*pb = b;

	printf("0x%x", a);


	return 0;
}