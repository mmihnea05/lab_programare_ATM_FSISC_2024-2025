#define _CRT_SECURE_NO_WARNINGS
#define SIZE 101

#include<stdbool.h>
#include<stdbool.h>
#include<stdio.h>

//matricea - zona continua de memorie

void citire_matrice(unsigned int mat[SIZE][SIZE], int n) {

	int i, j;
	
	printf("Introduceti elementele matricei:\n");
	for (i = 0; i < n; i++) {
		for (j = 0; j < n; j++) {
			scanf("%u", &mat[i][j]);
		}
	}

}

void afisare_matrice(unsigned int mat[SIZE][SIZE], int n) {

	int i, j;

	printf("Matricea patratica este:\n");

	for (i = 0; i < n; i++) {
		for (j = 0; j < n; j++) {
			printf("%u ", mat[i][j]);
		}
		printf("\n");
	}

}

void matrice_initiala(unsigned int mat[SIZE][SIZE], unsigned int mat_initiala[SIZE][SIZE], int n) {

	int i, j;

	for (i = 0; i < n; i++) {
		for (j = 0; j < n; j++) {
			mat_initiala[i][j] = mat[i][j];
		}
	}

}

void sort_desc_diag_sec(unsigned int mat[SIZE][SIZE], int n) {

	int i, j;
	int aux;

	for (i = 0; i < n - 1; i++) {
		for (j = i + 1; j < n; j++) {
			if (mat[i][n - i - 1] < mat[j][n - j - 1]) {
				aux = mat[i][n - i - 1];
				mat[i][n - i - 1] = mat[j][n - j - 1];
				mat[j][n - j - 1] = aux;
			}
		}
	}

	printf("Matricea cu elementele aflate pe diagonala secundara sortate descrescator este:\n");

	for (i = 0; i < n; i++) {
		for (j = 0; j < n; j++) {
			printf("%u ", mat[i][j]);
		}
		printf("\n");
	}
}

void formare_vector(unsigned int mat_initiala[SIZE][SIZE], int vector[SIZE], int n) {

	int i, j;
	int min = mat_initiala[0][0];
	int m = 0;
	

	for (i = 0; i < n; i++) {

		for (j = 0; j < n; j++) {
			if (mat_initiala[i][j] < min) {
				min = mat_initiala[i][j];
			}
		}
		
		vector[m] = min;
		m++;
		min = mat_initiala[i + 1][0];
		
	}

}

void produs_matrice_vector(unsigned int mat_initiala[SIZE][SIZE], int vector[SIZE], int n) {

	int i, j;
	int val = 0;

	printf("Produsul dintre matricea initiala si elementele vectorului este:\n");

	for (i = 0; i < n; i++) {
		for (j = 0; j < n; j++) {
				val = val + mat_initiala[i][j] * vector[j];	
		}
		printf("%d\n", val);
		val = 0;
	}

}

void formare_alt_vector(unsigned int mat_initiala[SIZE][SIZE], int alt_vector[SIZE], int n, int *m) {

	int i, j, k;
	bool ok = true;

	for (i = 0; i < n; i++) {
		for (j = 0; j < n; j++) {

			for (k = 0; k < *m && ok == true; k++) {
				if (mat_initiala[i][j] == alt_vector[k]) {
					ok = false;
				}
			}

			if (ok == true) {
				alt_vector[*m] = mat_initiala[i][j];
				*m = *m + 1;
			}

			ok = true;
		}
	}

}

void sort_cresc(int alt_vector[SIZE], int m) {

	int i, aux;
	bool ok;
	do {

		ok = 1;

		for (i = 0; i < m - 1; i++) {
			if (alt_vector[i] > alt_vector[i + 1]) {
				aux = alt_vector[i];
				alt_vector[i] = alt_vector[i + 1];
				alt_vector[i + 1] = aux;
				ok = 0;
			}
		}



	} while (ok == 0);


}


/*
 
 ultima problema pe celalalt proiect (inca nu stim alocare dinamica)

   M[4][4] - matrice
  int aux = M[3][3];

  int *p = (int*)&M[n-1][n-1];

  while(p > &M[0][0]){
  
      *p = *(p - 1);
       p --;
  }

  M[0][0] = aux;

  1 2 3
  4 5 6 
  7 8 9 


  dar in memorie : 1 2 3 4 5 6 7 8 9 !!


  */

int main() {

	unsigned int mat[SIZE][SIZE] = { 0 };
	unsigned int mat_initiala[SIZE][SIZE] = { 0 }, mat_noua[SIZE][SIZE] = { 0 };
	unsigned int vector[SIZE] = { 0 }, alt_vector[SIZE] = { 0 };
	unsigned int i, j;
	int n, m = 0;
	
	printf("Introduceti dimensiunea matricei patratice: ");
	scanf("%d", &n);

	citire_matrice(mat, n);
	matrice_initiala(mat, mat_initiala, n);
	afisare_matrice(mat, n);
	sort_desc_diag_sec(mat, n);
	formare_vector(mat_initiala, vector, n);
	produs_matrice_vector(mat_initiala, vector, n);
	formare_alt_vector(mat_initiala, alt_vector, n, &m);
    sort_cresc(alt_vector, m);
	

	return 0;
}

