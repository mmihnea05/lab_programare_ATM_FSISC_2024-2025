#define _CRT_SECURE_NO_WARNINGS

#include<stdio.h>

void swap(int** pa, int** pb) {

	int aux;

	printf("Numerele a si b inainte de inversare sunt: %d, %d\n", **pa, **pb);

	aux = **pa;
	**pa = **pb;
	**pb = aux;

}

int main() {

	int a, b;

	printf("Introduceti numarul a: ");
	scanf("%d", &a);

	printf("Introduceti numarul b: ");
	scanf("%d", &b);

	int* pa = &a;
	int* pb = &b;
    

	swap(&pa, &pb);

	printf("Numerele a si b dupa inversare sunt: %d, %d\n", *pa, *pb);

	return 0;
}