#define _CRT_SECURE_NO_WARNINGS
#define SIZE 101

#include<stdio.h>
#include<stdbool.h>

void afisare_matrice(float mat[SIZE][SIZE], int n) {

	int i, j;

	printf("Matricea afisata este:\n");

	for (i = 0; i < n; i++) {
		for (j = 0; j < n; j++) {
			printf("%.2f ", mat[i][j]);
		}
		printf("\n");
	}

}

void verif_inferior_triunghiulara(float mat[SIZE][SIZE], int n) {

	float sum1 = 0, sum2 = 0;
	int i, j;

	//suma elementelor de deasupra diagonalei principale
	for (i = 0; i < n; i++) {
		for (j = i + 1; j < n; j++) {
			sum1 += mat[i][j];
		}
	}

	//suma elementelor de sub diagonala principala
	for (i = 0; i < n; i++) {
		for (j = 0; i > j; j++) {
			sum2 += mat[i][j];
		}
	}

	if (sum1 > sum2) {
		printf("Matricea este inferior triunghiulara.\n");
	}
	else {
		printf("Matricea nu este inferior triunghiulara.\n");
	}

}

void verif_simetrie(float mat[SIZE][SIZE], int n) {

	int i, j;
	bool ok = true;

	for (i = 0; i < n && ok == true; i++) {
		for (j = 0; j <= n / 2 && ok == true; j++) {
			if (mat[i][j] != mat[n - j - 1][n - i - 1]) {
				ok = false;
			}
		}
	}

	if (ok == true) {
		printf("Matricea este simetrica in raport cu diagonala secundara.\n");
	}
	else {
		printf("Matricea nu este simtetrica in raport cu diagonala secundara.\n");
	}

}

void sub_matricea_consistenta(float mat[SIZE][SIZE], int n, int k) {

	int i = 0, j = 0;
	int p = 0, q = 0;
	float sum = 0, sum_max = 0;

	while (1) {

		for (i = q; i < k + q; i++) {
			for (j = p; j < k + p; j++) {
				sum += mat[i][j];
			}
		}

		if (sum > sum_max) {
			sum_max = sum;
		}
 
		sum = 0;

		if (p + k + 1 <= n) {
			p++;
		}
		else if(p + k + 1 > n && q + k + 1 <= n){
			q++;
			p = 0;
		}
		else if (p + k + 1 > n && p + k + 1 > n) {
			break;
		}


	}

	p = 0;
	q = 0;
	sum = 0;

	while (1) {

		for (i = q; i < k + q; i++) {
			for (j = p; j < k + p; j++) {
				sum += mat[i][j];
			}
		}

		if (sum == sum_max) {
			
			printf("Sub-matricea patratica cea mai constanta este:\n");

			for (int x = q; x < k + q; x++) {
				for (int y = p; y < k + p; y++) {
					printf("%.2f ", mat[x][y]);
				}
				printf("\n");
			}

			break;
		}

		sum = 0;

		if (p + k + 1 <= n) {
			p++;
		}
		else if (p + k + 1 > n && q + k + 1 <= n) {
			q++;
			p = 0;
		}
		else if (p + k + 1 > n && p + k + 1 > n) {
			break;
		}


	}

}

int main() {

	float mat[SIZE][SIZE];
	int n;
	int i, j;
	int k;

	printf("Introduceti dimensiunea matricei patratice: ");
	scanf("%d", &n);

	printf("Introduceti elementele matricei:\n");

	for (i = 0; i < n; i++) {
		for (j = 0; j < n; j++) {
			scanf("%f", &mat[i][j]);
		}
	}

	printf("Introduceti numarul k: ");
	scanf("%d", &k);

	afisare_matrice(mat, n);
	verif_inferior_triunghiulara(mat, n);
	verif_simetrie(mat, n);
	sub_matricea_consistenta(mat, n, k);

	return 0;
}

