#define _CRT_SECURE_NO_WARNINGS

#include<stdio.h>
#include<stdlib.h>
#include<math.h>
#include<string.h>

void ex1();
void ex2();


typedef struct {

	double real;
	double imag;

}COMPLEX;

typedef struct {

	int grad;
	COMPLEX coeficienti[20];

}POLINOM;

COMPLEX adunacomplex(COMPLEX c1, COMPLEX c2){

	COMPLEX rezultat;

	rezultat.real = c1.real + c2.real;
	rezultat.imag = c1.imag + c2.imag;

	return rezultat;
}

COMPLEX inmultirecomplex(COMPLEX c1, COMPLEX c2) {

	COMPLEX rezultat;

	rezultat.real = c1.real * c2.real - c1.imag * c2.imag;
	rezultat.imag = c1.real * c2.imag + c1.imag * c2.real;

	return rezultat;
	
}

COMPLEX calculpolinom(COMPLEX z, POLINOM val) {

	int i;
	COMPLEX power = z;
	COMPLEX rez = { val.coeficienti[0].real, val.coeficienti[0].imag };

	for (i = 1; i < val.grad; i++) {
		rez = adunacomplex(rez, inmultirecomplex(power, val.coeficienti[i]));
		power = inmultirecomplex(z, power);
	}
	
	return rez;
}

typedef struct {

	int L, C;
	int N;
	int *LIN;
	int *COL;
	float* X;

}mat;


void citire_mat(mat *M1) {
	
	printf("Introduceti numarul de linii: ");
	scanf("%d", &M1->L);

	printf("Introduceti numarul de coloane: ");
	scanf("%d", &M1->C);

	int i, j;
	int nr, m = 0;

	M1->LIN = (int*)malloc(M1->L * M1->C * sizeof(int));

	if (M1->LIN == NULL) {
		printf("Eroare la alocarea dinamica.");
		exit(0);
	}
    
	M1->COL = (int*)malloc(M1->L * M1->C * sizeof(int));

	if (M1->COL == NULL) {
		printf("Eroare la alocarea dinamica.");
		exit(1);
	}

	M1->X = (float*)malloc((M1->L * M1->C + 1) * sizeof(float));

	if (M1->X == NULL) {
		printf("Eroare la alocarea dinamica.");
		exit(2);
	}

	printf("Introduceti elementele matricei rare: \n");
	
	for (i = 0; i < M1->L; i++) {
		for (j = 0; j < M1->C; j++) {
			scanf("%d", &nr);
			if (nr) {
				M1->X[m] = nr;
				M1->LIN[m] = i;
				M1->COL[m] = j;
				m++;
			}
			
		}
	}

	M1->N = m;
}

void afisare_mat(mat *M1) {

	int i, j, m = 0;

	printf("Matricea rara este: \n");
	
	for (i = 0; i < M1->L; i++) {
		for (j = 0; j < M1->C; j++) {
			if (M1->LIN[m] == i && M1->COL[m] == j) {
				printf("%.2f ", M1->X[m]);
				m++;
			}
			else {
				printf("%.2f ", 0);
			}
		}
		printf("\n");
	}
	
}

void adunare_mat(mat* M1, mat* M2, mat *M3) {

	if (M1->L != M2->L || M1->C != M2->C) {
		printf("Cele doua matrice rare nu pot fi adunate.");
		exit(0);
	}


	int i, j, c1 = 0, c2 = 0;
	float nr = 0;
	int c = 0;

	printf("Rezultatul celor doua matrice rare adunate este: \n");

	for (i = 0; i < M1->L; i++) {
		for (j = 0; j < M1->C; j++) {
		
			if (M1->LIN[c1] == i && M1->COL[c1] == j) {
				nr += M1->X[c1];
				c1++;
			}

			if (M2->LIN[c2] == i && M2->COL[c2] == j) {
				nr += M2->X[c2];
				c2++;
			}

			if (nr) {
				M3->X[c] = nr;
				M3->LIN[c] = i;
				M3->COL[c] = j;
				c++;
			}

			nr = 0;

		}
	}

}

void aloca_M3(mat* M3, mat *M2) {

	M3->L = M2->L;
	M3->C = M2->C;

	M3->LIN = (int*)malloc(M3->L * sizeof(int));

	if (M3->LIN == NULL) {
		printf("Eroare la alocarea dinamica.");
		exit(0);
	}

	M3->COL = (int*)malloc(M3->C * sizeof(int));

	if (M3->COL == NULL) {
		printf("Eroare la alocarea dinamica.");
		exit(1);
	}

	M3->X = (float*)malloc(M3->L * M3->C * sizeof(float));

	if (M3->X == NULL) {
		printf("Eroare la alocarea dinamica.");
		exit(2);
	}



}

void dezalocari(mat* M1, mat* M2, mat* M3) {

	if (M1->LIN) free(M1->LIN);
	if (M1->COL) free(M1->COL);
	if (M1->X) free(M1->X);

	if (M2->LIN) free(M2->LIN);
	if (M2->COL) free(M2->COL);
	if (M2->X) free(M2->X);

	if (M3->LIN) free(M3->LIN);
	if (M3->COL) free(M3->COL);
	if (M3->X) free(M3->X);
	
}


int main() {

	ex1();
	ex2();

	
	return 0;
}

void ex1() {


	COMPLEX num1 = { 4,5 };
	COMPLEX num2 = { 4,10 };

	COMPLEX suma;
	suma = adunacomplex(num1, num2);

	printf("Suma celor doua numere complexe este: %.2f + %.2fi\n", suma.real, suma.imag);

	COMPLEX inmultire;
	inmultire = inmultirecomplex(num1, num2);

	printf("Inmultirea celor doua numere complexe este: %.2f + %.2fi\n", inmultire.real, inmultire.imag);

	COMPLEX z = { 1,2 };
	COMPLEX rezultat;
	POLINOM val = { 3, {{2,4}, {4,6}, {1,7}} };

	rezultat = calculpolinom(z, val);

	printf("Calculul valorii unui polinom de variabila complexa cu coeficienti complecsi este : %.2f + %.2fi \n", rezultat.real, rezultat.imag);



}

void ex2() {

	mat M1;
	mat M2;
	mat M3;

	citire_mat(&M1);
	afisare_mat(&M1);

	citire_mat(&M2);
	aloca_M3(&M3, &M2);
	adunare_mat(&M1, &M2, &M3);
	afisare_mat(&M3);

	dezalocari(&M1, &M2, &M3);
	
}




























/*
typedef struct {

	double real;
	double imag;

} COMPLEX;

double dmodul(COMPLEX* z);


int main() {

	COMPLEX z = { 2,2 };
	COMPLEX* pz = &z;
	double modz;

	printf("z = %.2lf + %.2lf * i \n", z.real, z.imag);
	printf("z = %.2lf + %.2lf * i \n", pz->real, pz->imag);

	modz = dmodul(&z);

	printf("Modulul numarului z este: %.2lf \n", modz);

	return 0;
}

double dmodul(COMPLEX* z) {

	return sqrt(z->real * z->real + z->imag * z->imag);

}

*/