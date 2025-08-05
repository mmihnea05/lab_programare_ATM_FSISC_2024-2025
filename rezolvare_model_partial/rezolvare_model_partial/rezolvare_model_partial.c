#define _CRT_SECURE_NO_WARNINGS
#define SIZE 51

#include<stdio.h>
#include<math.h>
#include<stdbool.h>
#include<string.h>
#include<stdlib.h>

void toggle_bit_from_string(char* cuvant, int octet, int byte) {

	cuvant[octet] = cuvant[octet] ^ (1 << (8 - byte));

}


void encrypt(char* cuvant, int k) {

	int i, lungime = strlen(cuvant);

	for (i = 0; i < lungime * 8; i += k) {
		toggle_bit_from_string(cuvant, i / 8, i % 8);
	}
}


void problema1(int a, int b, int c) {

	int delta;
	delta = b * b - 4 * a * c;

	if (delta > 0) {
		printf("Solutiile ecuatiei sunt : ");
		printf("x1 = %.2f, ",(float)(-b + sqrt(delta)) / (2 * a));
		printf("x2 = %.2f\n", (float)(-b - sqrt(delta)) / (2 * a));
	}
	else if (delta == 0) {
		printf("Solutia ecuatiei este : ");
		printf("x1 = x2 = %.2f\n", (float) (- b) / 2 * a);
	}
	else if (delta < 0) {
		printf("Ecuatia nu are solutii reale.\n");
	}


}


void problema2(float numar) {

	int nrintreg;

	printf("Cifrele numarului 'numar' sunt : \n");

	while (numar != (int)numar) {
		numar *= 10;
	}

	nrintreg = (int)numar;

	while (nrintreg) {

		printf("%d\n", nrintreg % 10);
		nrintreg /= 10;

	}
	

}


void problema3(int mat[SIZE][SIZE], int m) {

	//deasupra diagonale principale : i < j

	int cont = 0, sum = 0;
	int i, j;

	for (i = 0; i < m; i++) {
		for (j = 0; j < m; j++) {
			if (i < j && mat[i][j]%5 == 0) {
				sum += mat[i][j];
				cont++;
			}
		}
	}

	if (cont > 0) {
		printf("Media aritmetica a elementelor divizibile cu 5 de deasupra diagonalei principale este : %.2f\n", (float)sum / cont);
	}
	else if(cont <= 0) {
		printf("Nu exista elemente divizibile cu 5 deasupra diagonalei principale a matricei.\n");
	}
}


void problema4(int n) {

	int index = 2, ogl = 0, div, valoare_initiala = 0;
	int cont = 0;
	bool ok = false;

	printf("Primele n numere care au oglinditul numar prim sunt : ");
	
	while (cont < n) {

		valoare_initiala = index;

		while (valoare_initiala) {
			ogl = ogl * 10 + valoare_initiala % 10;
			valoare_initiala /= 10;
		}
		
		for (div = 2; div <= ogl / 2 && ok == false; div++) {
			if (ogl % div == 0) {
				ok = true;
			}
		}

		  
		if (ok == false) {
			printf("%d ", index);
			cont++;
		}

		ok = false;
		ogl = 0;
		index++;
	}

	printf("\n");
}


void problema5(char *cuvant) {

	int suma = 0;
	int lungime = strlen(cuvant);
	int i;
	int k;

	for (i = 0; i < lungime; i++) {
		suma += cuvant[i];
	}

	printf("Suma valorilor caracterelor cuvantului este : %d\n", suma);


	int suma_cifrelor = 0;

	while (suma) {

		suma_cifrelor += suma % 10;
		suma /= 10;

	}
	
	printf("Suma cifrelor sumei valorilor caracterelor este : %d\n", suma_cifrelor);


	suma_cifrelor = (suma_cifrelor % 7) + 1;
	printf("Suma cifrelor scalata in intervalul [1, 7] este : %d\n", suma_cifrelor);

     k = suma_cifrelor;
	// suma de control a cheii = k

	printf("Cuvantul inainte de criptare : %s\n", cuvant);

	encrypt(cuvant, k);
	printf("Cuvantul dupa critare : %s\n", cuvant);
	encrypt(cuvant, k);
	printf("Cuvantul decriptat dupa criptare: %s\n", cuvant);

	

}


int main() {
	
	int a, b, c;
	printf("Citeste numarul a : ");
	scanf("%d", &a);

	printf("Citeste numarul b : ");
	scanf("%d", &b);

	printf("Citeste numarul c : ");
	scanf("%d", &c);

	problema1(a, b, c);

	float numar;
	printf("Citeste numarul 'numar' : ");
	scanf("%f", &numar);

	problema2(numar);
	
	int mat[51][51], m;
	int i, j;

	printf("Citeste numarul de linii si de coloane ale unei matrice patratice: ");
	scanf("%d", &m);


	printf("Citeste elementele matricei: \n");

	for (i = 0; i < m; i++) {
		for (j = 0; j < m; j++) {
			scanf("%d", &mat[i][j]);
		}
	}

	problema3(mat, m);
	
	int n;
	
	printf("Citeste numarul n : ");
	scanf("%d", &n);

	problema4(n);

	

	char cuvant[10], cheie[10];

	printf("Citeste textul care va fi criptat : ");
	scanf("%s", &cuvant);

	getchar();

	printf("Citeste cheia pentru criptarea cuvantului : ");
	scanf("%s", &cheie);

	problema5(cuvant);


	return 0;
}

