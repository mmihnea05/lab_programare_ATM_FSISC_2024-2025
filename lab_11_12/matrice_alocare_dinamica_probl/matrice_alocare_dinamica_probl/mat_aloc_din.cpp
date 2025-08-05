#define _CRT_SECURE_NO_WARNINGS

#include<stdio.h>
#include<stdlib.h>

int **inmultire_matrice(int** mat1, int** mat2, int n, int **mat_inmultita) {

	int i, j, k;
	

	for (i = 0; i < n; i++) {
		for (j = 0; j < n; j++) {
			mat_inmultita[i][j] = 0;
			for (k = 0; k < n; k++) {
				mat_inmultita[i][j] = mat_inmultita[i][j] + mat1[i][k] * mat2[k][j];
			}
		}
	}

	return mat_inmultita;

}

void afisare_matrice(int** mat_inmultita, int n) {
	
	int i, j;
	
	printf("Rezultatul inmultiri celor doua matrice este: \n");
	
	for (i = 0; i < n; i++) {
		for (j = 0; j < n; j++) {
			printf("%d ", mat_inmultita[i][j]);
		}
		printf("\n");
	}

}

void dezalocare_matrice(int** mat, int n) {

	int i;

	for (i = 0; i < n; i++) {
		free(mat[i]);
	}

	free(mat);

}


int main() {

	int n;
	int i, j;

	printf("Introduceti numarul n: ");
	scanf("%d", &n);

	int** mat1 = (int**)calloc(n, sizeof(int *));
	int** mat2 = (int**)calloc(n, sizeof(int*));
	int** mat_inmultita = (int**)calloc(n, sizeof(int*));

	for (i = 0; i < n; i++) {
		mat1[i] = (int*)calloc(n, sizeof(int));
		mat2[i] = (int*)calloc(n, sizeof(int));
		mat_inmultita[i] = (int*)calloc(n, sizeof(int));
	}

	printf("Introduceti elemenele matricei 1 superior triunghiulare: \n");
	
	for (i = 0; i < n; i++) {
		for (j = 0; j < n; j++) {
			if (i >= j) {
				scanf("%d", &mat1[i][j]);
			}
		}
	}

	printf("Introduceti elementele matricei 2 inferior triunghiulare: \n");

	for (i = 0; i < n; i++) {
		for (j = 0; j < n; j++) {
			if (i <= j) {
				scanf("%d", &mat2[i][j]);
			}
		}
	}


	mat_inmultita = inmultire_matrice(mat1, mat2, n, mat_inmultita);

	afisare_matrice(mat_inmultita, n);
	dezalocare_matrice(mat1, n);
	dezalocare_matrice(mat2, n);
	dezalocare_matrice(mat_inmultita, n);

	return 0;
}