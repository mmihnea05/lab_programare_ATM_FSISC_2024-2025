#define _CRT_SECURE_NO_WARNINGS
#define SIZE 101


#include<stdio.h>

void permutare(int mat_initiala[SIZE][SIZE], int i, int c) {

	int aux;
	int j;

	aux = mat_initiala[i][c - 1];

	for (j = c; j >= 1; j--) {
		mat_initiala[i][j] = mat_initiala[i][j - 1];
	}
	
	mat_initiala[i][c] = 0;
	mat_initiala[i][0] = aux;

}

void afisare_vector(int *v, int dim) {

	int i;

	printf("Elementele vectorului sunt: ");
	for (i = 0; i < dim; i++) {
		printf("%d ", v[i]);
	}

	printf("\n");
}

void afisare_matrice(int mat[SIZE][SIZE], int l, int c) {

	int i, j;

	printf("Elementele matricei sunt:\n");

	for (i = 0; i < l; i++) {
		for (j = 0; j < c; j++) {
			printf("%d ", mat[i][j]);
		}
		printf("\n");
	}

}

void modificare_matrice(int mat[SIZE][SIZE], int l, int c) {

	int i, j, k;

	for (i = 0; i < l; i++) {
		for (j = 0; j < c - 1; j++) {

			if (i <= j) {
				for (k = j + 1; k < c; k++) {
					if (mat[i][j] > mat[i][k]) {
						int aux = mat[i][j];
						mat[i][j] = mat[i][k];
						mat[i][k] = aux;
					}
				}
			}
		}
	}


}

void ex4(int mat_initiala[SIZE][SIZE], int l, int c) {

	int i, poz = 0;

	for (i = 0; i < l; i++) {
		
		poz = i + 1;
		while (poz) {
			permutare(mat_initiala, i, c);
			poz--;
		}
		
	}

}

int main() {

	int a[SIZE], b[SIZE];
	int n, m;
	int i, j;


	printf("Introduceti dimensiunea primului vector: ");
	scanf("%d", &n);

	printf("Introduceti dimensiunea celui de-al doilea vector: ");
	scanf("%d", &m);

	printf("Introduceti elementele primului vector: ");
	for (i = 0; i < n; i++) {
		scanf("%d", &a[i]);
	}

	printf("Introduceti elementele celui de-al doilea vector: ");
	for (i = 0; i < m; i++) {
		scanf("%d", &b[i]);
	}

	afisare_vector(a, n);
	afisare_vector(b, m);


	int mat[SIZE][SIZE] = { 0 };
	int mat_initiala[SIZE][SIZE] = { 0 };

	for (j = 0; j < n; j++) {
		mat[0][j] = a[j];
	}

	for (i = 0; i < m; i++) {
		mat[i][n - 1] = b[i];
	}

	if (a[n - 1] < b[0]) {
		mat[0][n - 1] = a[n - 1];
	}
	else {
		mat[0][n - 1] = b[0];
	}

	for (j = n - 2; j >= 0; j--) {
		for (i = 1; i < m; i++) {
			mat[i][j] = mat[i - 1][j] + mat[i][j + 1];
		}
	}
	
	// salvam matricea

	for (i = 0; i < m; i++) {
		for (j = 0; j < n; j++) {
			mat_initiala[i][j] = mat[i][j];
		}
	}

	afisare_matrice(mat, m, n);
	modificare_matrice(mat, m, n);
	afisare_matrice(mat, m, n);
	ex4(mat_initiala, m, n);
	afisare_matrice(mat_initiala, m, n);



	return 0;
}