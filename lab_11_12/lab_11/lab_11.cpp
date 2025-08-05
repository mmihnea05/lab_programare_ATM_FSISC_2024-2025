#define _CRT_SECURE_NO_WARNINGS

#include<stdio.h>
#include<stdlib.h>
#include<stdarg.h>
#include<string.h>


void construct(int** bn, char s[], int size)
{

	*bn = (int*)malloc(size * sizeof(int));

	for (int i = 0; i < size; i++)
	{
		(*bn)[i] = s[i] - '0';
	}
}

void printbn(int* bn, int size)
{
	int i;

	for (i = 0; i < size; i++) {
		printf("%d", bn[i]);
	}


}

int* sum(int* bn1, int size1, int* bn2, int size2, int *bn3, int *size3) {
	

	int i, j, aux;
	int carry = 0;
	int maxSize = (size1 > size2 ? size1 : size2) + 1; 
	bn3 = (int*)realloc(bn3, maxSize * sizeof(int));


	for (i = 0; i < *size3; i++) {
		bn3[i] = 0;
	}

	for (i = 0; i < size1 / 2; i++) {
		aux = bn1[i];
		bn1[i] = bn1[size1 - i - 1];
		bn1[size1 - i - 1] = aux;
	}

	for (i = 0; i < size2 / 2; i++) {
		aux = bn2[i];
		bn2[i] = bn2[size2 - i - 1];
		bn2[size2 - i - 1] = aux;
	}


	for (i = 0; i < size1 || i < size2; i++) {

		int digit1 = (i < size1) ? bn1[i] : 0;
		int digit2 = (i < size2) ? bn2[i] : 0;

		int sum = digit1 + digit2 + carry;

		bn3[i] = sum % 10;
		carry = sum / 10;
	}
  
	if (carry) {
		bn3[i] = carry;
		i++;
	}

	for (i = 0; i < *size3 / 2; i++) {
		aux = bn3[i];
		bn3[i] = bn3[*size3 - i - 1];
		bn3[*size3 - i - 1] = aux;
	}

	return bn3;
}

int compare(int* bn1, int* bn2, int size1, int size2) {

	if (size1 > size2) {
		return 1;
	}
	else if(size1 < size2) {
		return -1;
	}
	else if (size1 == size2) {
		
		int i;

		for (i = size1 - 1; i >= 0 ; i--) {

			if (bn1[i] > bn2[i]) {
				return 1;
			}
			else if (bn1[i] < bn2[i]) {
				return -1;
			}
		}

	}

	return 0;
}

int *dif(int* bn1, int* bn2, int* bn3, int size1, int size2, int *size3) {

	int rezultat;
	int i;
	int carry = 0, diferenta = 0;
	int dim_max = 0;

	if (size1 > size2) {
		dim_max = size1;
	}
	else {
		dim_max = size2;
	}


	rezultat = compare(bn1, bn2, size1, size2);

	if (rezultat == 1) {

		for (i = 0; i < size1 || i < size2; i++) {
			
			int digit1 = (i < size1) ? bn1[i] : 0;
			int digit2 = (i < size2) ? bn2[i] : 0;

			if (digit1 < digit2) {
				diferenta = (10 - digit2) + digit1 - carry;
				carry = 1;
			}
			else {
				diferenta = digit1 - digit2 - carry;
				if (diferenta == -1) {
					diferenta = 9; // caz numere egale
				}
				
				carry = 0;
				
			}
 
			bn3[i] = diferenta % 10;

 		}

	}
	else {

		for (i = 0; i < size1 || i < size2; i++) {

			int digit1 = (i < size1) ? bn1[i] : 0;
			int digit2 = (i < size2) ? bn2[i] : 0;

			if (digit2 < digit1) {
				diferenta = (10 - digit1) + digit2 - carry;
				carry = 1;
			}
			else {
				diferenta = digit2 - digit1 - carry;
				carry = 0;
			}

			bn3[i] = diferenta % 10;

		}


	}

	for (i = dim_max - 1 ; i >= 0; i--) {
		if (bn3[i] == 0) {
			*size3 = i;
			break;
		}
	}
	
	for (i = 0; i < *size3 / 2; i++) {
		int aux = bn3[i];
		bn3[i] = bn3[*size3 - i - 1];
		bn3[*size3 - i - 1] = aux;
	}


	int* temp = (int*)realloc(bn3, *size3 * sizeof(int));

	if (temp) {
		bn3 = temp;
		temp = NULL;
		free(temp);
	}


	return bn3;

}



int main(int argc, char **argv)
{
	//char BN1[] = "30799";
	//char BN2[] = "110811";
	
	
	char* BN1 = argv[1];
	char* BN2 = argv[2];
	
	

	int* bn1, * bn2, * bn3;
	int i;
	int size1, size2, size3 = 0;
	size1 = strlen(BN1);
	size2 = strlen(BN2);
	

	construct(&bn1, BN1, size1);
	construct(&bn2, BN2, size2);
	
	printf("Cele doua numere mari sunt: \n");
	printbn(bn1, size1);
	printf("\n");
	printbn(bn2, size2);
	printf("\n");
	

	if (size1 > size2) {
		size3 = size1;
	}
	else {
		size3 = size2;
	}
 
	bn3 = (int *)malloc(size3 * sizeof(int));
	bn3 = sum(bn1, size1, bn2, size2, bn3, &size3);
	printf("Suma celor doua numere mari este: ");
	printbn(bn3, size3);
	printf("\n");

	free(bn3);
	bn3 = NULL;

	int rezultat = 0;

	rezultat = compare(bn1, bn2, size1, size2);


	if (rezultat == 1) {
		printf("Primul numar este mai mare decat al doilea numar.\n");
	}
	else if (rezultat == -1) {
		printf("Al doilea numar este mai mare decat primul numar.\n");
	}
	else if (rezultat == 0) {
		printf("Numerele sunt egale.\n");
	}

	
	bn3 = (int*)malloc(size3 * sizeof(int));
	bn3 = dif(bn1, bn2, bn3, size1, size2, &size3);
	printf("Diferenta dintre cele doua numere este: ");
	printbn(bn3, size3);

	free(bn1);
	free(bn2);
	free(bn3);



	return 1;
}