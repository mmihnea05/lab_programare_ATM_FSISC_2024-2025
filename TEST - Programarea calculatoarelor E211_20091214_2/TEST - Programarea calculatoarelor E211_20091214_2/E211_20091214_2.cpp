#define _CRT_SECURE_NO_WARNINGS
#define SIZE 101

#include<stdio.h>
#include<stdbool.h>

void formare_mat_initiala(int mat[SIZE][SIZE], int mat_initiala[SIZE][SIZE], int m, int n) {

	int i, j;

	for (i = 0; i < m; i++) {
		for (j = 0; j < n; j++) {
			mat_initiala[i][j] = mat[i][j];
		}
	}

}

void citire_matrice(int mat[SIZE][SIZE], int m, int n) {
	
	int i, j;

	printf("Introduceti elementele matricei:\n");

	for (i = 0; i < m; i++) {
		for (j = 0; j < n; j++) {
			scanf("%d", &mat[i][j]);
		}
	}

}

void problema2(int mat[SIZE][SIZE], int m, int n) {

	int mat_transpusa[SIZE][SIZE] = { 0 };
	int i, j, k, aux = 0;
	int m_schimbat, n_schimbat;

	for (i = 0; i < n; i++) {
		for (j = 0; j < m; j++) {
			mat_transpusa[i][j] = mat[j][i];
		}
	}

	m_schimbat = n;
	n_schimbat = m;

	printf("\nMatricea inmultita cu transpusa ei este:\n");

	for (i = 0; i < m; i++) {
		for (j = 0; j < n_schimbat; j++) {
			for (k = 0; k < n; k++) {
				aux = aux + mat[i][k] * mat_transpusa[k][j];
			}
			printf("%d ", aux);
			aux = 0;
		}
		printf("\n");
	}

}

void problema3(int mat[SIZE][SIZE], int m, int n) {

	int i, j;
	int aux;

		for (i = 0; i < m - 1; i++) {
			for (j = i + 1; j < m; j++) {
				if (mat[i][n - i - 1] > mat[j][n - j - 1]) {
					aux = mat[i][n - i - 1];
					mat[i][n - i - 1] = mat[j][n - j - 1];
					mat[j][n - j - 1] = aux;
				}
			}
		}
	

	printf("\nMatricea modificata cu elementele de pe diagonala secundara ordonata crescator este:\n");

	for (i = 0; i < m; i++) {
		for (j = 0; j < n; j++) {
			printf("%d ", mat[i][j]);
		}
		printf("\n");
	}

}

void problema4(int mat_initiala[SIZE][SIZE], int m, int n) {

	int index, p = 0, max = 0;
	int i, j, k;
	int mat_noua[SIZE][SIZE] = { 0 };
	int potrivire[SIZE] = { 0 };
	int l = 0, col = 1, v_col = 0;

	printf("\nIntroduceti indexul: ");
	scanf("%d", &index);



	for (i = 0; i < m; i++) {
		mat_noua[i][0] = mat_initiala[i][index];
	}

	// formam vectorul potrivire

	for (j = 0; j < n; j++) {
		for (i = 0; i < m; i++) {
			for (k = 0; k < m; k++) {
				if (index != j && mat_initiala[i][j] == mat_noua[k][0]) {
					potrivire[p]++;
				}
			}
			
		}
		p++;
	}


	// completam mat_noua

	while (col < n) {

		for (i = 0; i < p; i++) {

			if (potrivire[i] >= max && i != index) {
				max = potrivire[i];
				v_col = i;
			}

		}

		potrivire[v_col] = -1;

		for (l = 0; l < m; l++) {
			mat_noua[l][col] = mat_initiala[l][v_col];
		}

		col++;
		max = -1;
		v_col = 0;

	}

	printf("Matricea afisata in functie de gradul potrivirii a doi vectori este:\n");

	for (i = 0; i < m; i++) {
		for (j = 0; j < n; j++) {
			printf("%d ", mat_noua[i][j]);
		}
		printf("\n");
	}

}


int main() {

	int mat[SIZE][SIZE] = { 0 }, mat_initiala[SIZE][SIZE] = { 0 };
	int m, n;

	printf("Introduceti numarul de linii: ");
	scanf("%d", &m);

	printf("Introduceti numarul de coloane: ");
	scanf("%d", &n);


	citire_matrice(mat, m, n);
	formare_mat_initiala(mat, mat_initiala, m, n);
	problema2(mat, m, n);
	problema3(mat, m, n);
	problema4(mat_initiala, m, n);
	

	return 0;
}