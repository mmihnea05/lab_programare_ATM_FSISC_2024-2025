#define _CRT_SECURE_NO_WARNINGS
#define SIZE 101

#include<stdio.h>


void citire_matrice(int mat[SIZE][SIZE], int n, int m) {

	int i, j;

	printf("Introduceti elementele matricei:\n");
	for (i = 0; i < n; i++) {
		for (j = 0; j < m; j++) {
			scanf("%d", &mat[i][j]);
		}
	}
	printf("\n");
}

void afis_mat_transpusa(int mat[SIZE][SIZE], int n, int m) {

	int i, j;

	printf("Matricea transpusa este:\n");
	for (j = 0; j < m; j++) {
		for (i = 0; i < n; i++) {
			printf("%d ", mat[i][j]);
		}
		printf("\n");
	}
	printf("\n");
}

void ex3(int mat[SIZE][SIZE], int n, int m) {

	int v[SIZE] = { 0 };
	int index;
	int i, j;
	int nr = 0;

	printf("Introduceti valoarea indexului: ");
	scanf("%d", &index);

	for (i = 0; i < n; i++) {
		for (j = 0; j < m; j++) {
			v[nr] = v[nr] + mat[i][j] * mat[index][j];
		}
		nr++;
	}

	printf("\n");

	// afisam elementele vectorului

	printf("Elementele vectorului sunt: ");
	for (i = 0; i < nr; i++) {
		printf("%d ", v[i]);
	}
	printf("\n");
	printf("\n");
}

void ex4(int mat[SIZE][SIZE], int n, int m) {

	int mat_noua[SIZE][SIZE] = { 0 };
	int i, j, k = 0;
	float car[SIZE] = { 0 };
	int sum = 0;

	for (i = 0; i < n; i++) {
		for (j = 0; j < m; j++) {
			sum += mat[i][j];
		}
		car[k] = (float)sum / n;
		k++;
		sum = 0;
	}
	
	for (i = 0; i < n - 1; i++) {
		for (j = i + 1; j < n; j++) {
			if (car[i] > car[j]) {
				for (k = 0; k < m; k++) {
					mat[i][k] = mat[i][k] ^ mat[j][k];
					mat[j][k] = mat[j][k] ^ mat[i][k];
					mat[i][k] = mat[i][k] ^ mat[j][k];
				}
			 }
		}
	}

	// afisam matricea 

	printf("Matricea afisata este:\n");
	for (i = 0; i < n; i++) {
		for (j = 0; j < m; j++) {
			printf("%d ", mat[i][j]);
		}
		printf("\n");
	}


}

int main() {

	int n, m;
	int mat[SIZE][SIZE] = { 0 };

	printf("Introduceti numarul de linii: ");
	scanf("%d", &n);

	printf("Introduceti numarul de coloane: ");
	scanf("%d", &m);

	citire_matrice(mat, n, m);
	afis_mat_transpusa(mat, n, m);
	ex3(mat, n, m);
	ex4(mat, n, m);


	return 0;
}