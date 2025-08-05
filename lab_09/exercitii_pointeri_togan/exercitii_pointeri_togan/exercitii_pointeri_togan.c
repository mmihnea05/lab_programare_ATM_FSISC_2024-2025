#define _CRT_SECURE_NO_WARNINGS
#define SIZE 101

#include<stdio.h>

void ex1(char litera) {

	char* char_ptr = &litera;

	printf("%c\n", *char_ptr);

}

void ex2(int cost) {

	int* p_cost = &cost;

	//acces direct
	cost = 100;

	//acces indirect
	*p_cost = 100;


	//print la valoarea pointerului
	printf("Valoarea pointerului : %d\n", *p_cost);

	//print la valoarea pointata
	printf("Valoarea pointata : 0X%p\n", p_cost);

}

void ex3(float raza) {

	float* praza = &raza;

	*praza = 3.5;

	printf("Raza este %.2f\n", *praza);

}

void ex4(int* vector) {

	/*
	   metoda 1 : 

         vector[99] = 100;
	
	*/

	// metoda 2
	
	*(vector + 99) = 100;

	printf("vector[99] = %d\n", *(vector + 99));

}

void total(int* v1, int* v2) {

	int sum = 0, i;

	for (i = 0; i < 5; i++) {
		sum += v1[i] + v2[i];
	}

	printf("Suma elementelor tuturor vectorilor este : %d", sum);
	
}

void adunvect(int* v1, int* v2, int* v3) {

	int i;

	for (i = 0; i < 5; i++) {
		v3[i] = v1[i] + v2[i];
	}

}

void afisare_vectori(int* v1, int* v2, int* v3) {

	int i;

	printf("\nVectorul 1 este : ");

	for (i = 0; i < 5; i++) {
		printf("%d ", v1[i]);
	}

	printf("\nVectorul 2 este : ");

	for (i = 0; i < 5; i++) {
		printf("%d ", v2[i]);
	}

	printf("\nVectorul 3 este : ");

	for (i = 0; i < 5; i++) {
		printf("%d ", v3[i]);
	}

}

int main() {

	char litera = 'M';
	int cost = 0;
	float raza = 2.5;
	int vector[SIZE] = { 0 };
	int i;
	int v1[SIZE] = { 1, 2, 3, 4, 5 }, v2[SIZE] = { 14, 42, 12, 2, 1 };
	int v3[SIZE] = { 0 };

	ex1(litera);
	ex2(cost);
	ex3(raza);
	ex4(vector);
	total(v1, v2);
	adunvect(v1, v2, v3);
	afisare_vectori(v1, v2, v3);

	return 0;
}