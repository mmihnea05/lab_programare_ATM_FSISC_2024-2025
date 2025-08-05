#define _CRT_SECURE_NO_WARNINGS
#define SIZE 11
#define SIZE_NUMAR 2049

#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#include<stdbool.h>

void adunare_numere(int numar_1[SIZE_NUMAR], int *numar1_cifre, int adunare[SIZE_NUMAR]) {

	int i, nr_cifre_nou = *numar1_cifre;
	bool ok = false;


	for (i = 0; i < *numar1_cifre; i++) {

		if ((numar_1[i] + adunare[i]) < 10) {
			adunare[i] = (numar_1[i] + adunare[i]);
		}
		else if((numar_1[i] + adunare[i]) >= 10) {
			adunare[i + 1]++;
			adunare[i] = (numar_1[i] + adunare[i]) % 10;

			if (i == *numar1_cifre - 1) {
				nr_cifre_nou++;
			}

		}

	}

	*numar1_cifre = nr_cifre_nou;


}

void problema1(int a, int b, int c) {

	if (a > b && a > c) {
		printf("Maximul dintre cele trei numere scris in baza 16 este: %x\n", a);
	}
	else if (b > a && b > c) {
		printf("Maximul dintre cele trei numere scris in baza 16 este: %x\n", b);
	}
	else if (c > a && c > b) {
		printf("Maximul dintre cele trei numere scris in baza 16 este: %x\n", c);
	}

	if (a < b && a < c) {
		printf("Minimul dintre cele trei numere scris in baza 8 este: %o\n", a);
	}
	else if (b < a && b < c) {
		printf("Minimul dintre cele trei numere scris in baza 8 este: %o\n", b);
	}
	else if (c < a && c < b) {
		printf("Minimul dintre cele trei numere scris in baza 8 este: %o\n", c);
	}


}

void problema2(unsigned int n) {

	unsigned int factorial = 1;

	while (n != 1) {

		factorial *= n;
		n--;

	}

	printf("Factorialul numarului nfact este: %u\n", factorial);

}

void problema3(int mat[SIZE][SIZE], int n, int x) {

	int i, j;

	for (i = 0; i < n; i++) {
		mat[i][0] = x;
		mat[0][i] = x;
	}

	for (i = 1; i < n; i++) {
		for (j = 1; j < n; j++) {
			if (j == 1) {
				mat[i][j] = mat[i][j - 1] + mat[i - 1][j];
			}
			else {
				mat[i][j] = mat[i][j - 1] + mat[0][j];
			}
		}
	}

	printf("Matricea generata este:\n");

	for (i = 0; i < n; i++) {
		for (j = 0; j < n; j++) {
			printf("%d\t", mat[i][j]);
		}
		printf("\n");
	}

}

void problema4(int X, int Y) {

  //punctul a

	int mask = 0b0;

	X = X & mask;

	mask = 0b00000011;
	mask = mask << 5;

	X = X ^ mask;
	mask = 0b1;

	X = X ^ mask;

	printf("Numarul X prelucrat este: %d\n", X);

   //punctul b

	mask = 0b11;
	mask = mask & Y;
	Y = Y >> 2;
	mask = mask << 30;
	Y = Y ^ mask;

	printf("Numarul Y rotit la dreapta cu doua pozitii este: %d\n", Y);
}

void problema5(int numar_1[SIZE_NUMAR], int numar_2[SIZE_NUMAR], int numar1_cifre, int numar2_cifre) {

	int i;
	int de_cate_ori = 0;
	int adunare[SIZE_NUMAR] = { 0 };

	for (i = 0; i < SIZE_NUMAR; i++) {
		adunare[i] = numar_1[i];
	}

	for (i = numar2_cifre - 1; i >= 0; i--) {
		de_cate_ori = de_cate_ori * 10 + numar_2[i];
	}

  	
	i = 1;
	
	while (i < de_cate_ori) {
		adunare_numere(numar_1, &numar1_cifre, adunare);
		i++;
	}
	
	printf("Inmultirea celor doua numere este: ");
	
	for (i = numar1_cifre - 1; i >= 0; i--) {
		printf("%d", adunare[i]);
	}
	
	printf("\n");

}

int main() {

	int a, b, c;
	unsigned int nfact;
	int n, x, mat[SIZE][SIZE] = { 0 };
	int X, Y;
	int numar_1[SIZE_NUMAR] = { 0 }, numar_2[3] = { 0 }, numar1_cifre, numar2_cifre;
	int i, j;

	srand(time(NULL));
	
	printf("Introduceti numarul a: ");
	scanf("%d", &a);

	printf("Introduceti numarul b: ");
	scanf("%d", &b);

	printf("Introduceti numarul c: ");
	scanf("%d", &c);

	printf("Introduceti numarul nfact: ");
	scanf("%u", &nfact);

	printf("Introduceti numarul X: ");
	scanf("%d", &X);

	printf("Introduceti numarul Y: ");
	scanf("%d", &Y);
	
	problema1(a, b, c);


	problema2(nfact);

	printf("Urmeaza generarea aleatorie a numerelor n si x ...\n");

	
	n = rand() % (10 + 1 - 3) + 3;
	x = rand() % (50 + 1 - 1) + 1;

	problema3(mat, n, x);
	problema4(X, Y);

	printf("Citeste numarul de cifre al primului numar: ");
	scanf("%d", &numar1_cifre);

	if (numar1_cifre > 2048) {
		printf("Numarul este prea mare.");
		return 0;
	}

	printf("Citeste cifrele primului numar de la stanga la dreapta: \n");
	
	for (i = numar1_cifre - 1; i >= 0; i--) {

		printf("Cifra a %d - a este: ", i);
		scanf("%d", &numar_1[i]);

	}
	
	printf("Citeste numarul de cifre al celui de-al doilea numar: ");
	scanf("%d", &numar2_cifre);

	if (numar2_cifre > 99) {
		printf("Numarul este prea mare.");
		return 0;
	}


	printf("Citeste cifrele celui de-al doilea numar de la stanga la dreapta: \n");

	for (i = numar2_cifre - 1; i >= 0; i--) {

		printf("Cifra a %d - a este: ", i);
		scanf("%d", &numar_2[i]);

	}

	problema5(numar_1, numar_2, numar1_cifre, numar2_cifre);

	return 0;
}