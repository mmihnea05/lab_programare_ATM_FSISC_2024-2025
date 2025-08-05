#define _CRT_SECURE_NO_WARNINGS
#define SIZE 101

#include<stdio.h>
#include<stdbool.h>


void matrice_initiala(int mat_initiala[SIZE][SIZE], int mat[SIZE][SIZE], int n, int m) {

	int i, j;
	
	for (i = 0; i < n; i++) {
		for (j = 0; j < m; j++) {
			mat_initiala[i][j] = mat[i][j];
		}
	}

}

void permutare(int mat[SIZE][SIZE], int n, int m, int j) {

	int aux, i;

	aux = mat[n - 1][j];

	for (i = n + 1; i >= 1; i--) {
		mat[i][j] = mat[i - 1][j];
	}

	mat[0][j] = aux;

}

void citeste_matrice(int mat[SIZE][SIZE], int n, int m) {

	int i, j;

	printf("Introduceti elementele matricei:\n");

	for (i = 0; i < n; i++) {
		for (j = 0; j < m; j++) {
			scanf("%d", &mat[i][j]);
		}
	}

}

void afisare_matrice(int mat[SIZE][SIZE], int n, int m) {

	int i, j;

	printf("Elementele matricei sunt: \n");

	for (i = 0; i < n; i++) {
		for (j = 0; j < m; j++) {
			printf("%d ", mat[i][j]);
		}
		printf("\n");
	}

}

void sort_col_k(int mat[SIZE][SIZE], int n, int m, int k) {

	int i, j, aux;

	for (i = 0; i < n - 1; i++) {
		for (j = i + 1; j < n; j++) {
			if (mat[i][k] > mat[j][k]) {
				aux = mat[i][k];
				mat[i][k] = mat[j][k];
				mat[j][k] = aux;
			}
		}
	}

}

void permut_circulara(int mat[SIZE][SIZE], int n, int m) {

	int i, j, de_cate_ori;

	for (j = 1; j < m; j++) {
		
		de_cate_ori = j;

		while (de_cate_ori) {
			permutare(mat, n, m, j);
			de_cate_ori--;
		}

	}

}

void generare_matrice_noua(int mat_initiala[SIZE][SIZE], int n, int m) {

	int i, j;
	int min = mat_initiala[0][0], cmin;
	int mat_noua[SIZE][SIZE] = { 0 };
	int l = 0, linie = 0, col = 0, k;
	int ok = true;

	for (i = 0; i < n; i++) {
		for (j = 0; j < m; j++) {
			if (min < mat_initiala[i][j]) {
				min = mat_initiala[i][j];
			}
		}
	}

	cmin = min;
	
	for (j = 0; j < m; j++) {
		for (i = 0; i < m && ok == true; i++) {

			for (k = 0; k < m; k++) {
				if (mat_initiala[i][k] < min) {
					min = mat_initiala[i][k];
				}
			}

			for (k = 0; k < n; k++) {
				if (mat_initiala[k][j] < min) {
					min = mat_initiala[k][j];
				}
			}

			if (mat_initiala[i][j] == min) {
				ok = false;
			}
	       
			min = cmin;

		}
		if (ok == true) {
			for (l = 0; l < n; l++) {
				mat_noua[linie][col] = mat_initiala[l][j];
				linie++;
			}
	    linie = 0;
		col++;

		}

		ok = true;
		
	}

	
	printf("Matricea noua generata este:\n");

	for (i = 0; i < n; i++) {
		for (j = 0; j < col; j++) {
			printf("%d ", mat_noua[i][j]);
		}
		printf("\n");
	}
}

int main() {

	int n, m;
	int mat[SIZE][SIZE] = { 0 };
	int mat_initiala[SIZE][SIZE] = { 0 };
	int i, j;
	int k;

	printf("Introduceti numarul de linii al matricei: ");
	scanf("%d", &n);

	printf("Introduceti numarul de coloane al matricei: ");
	scanf("%d", &m);

	printf("Introduceti numarul k: ");
	scanf("%d", &k);

	citeste_matrice(mat, n, m);
	afisare_matrice(mat, n, m);
	matrice_initiala(mat_initiala, mat, n, m);
	sort_col_k(mat, n, m, k);
	permut_circulara(mat, n, m);
	generare_matrice_noua(mat_initiala, n, m);

	return 0;
}
