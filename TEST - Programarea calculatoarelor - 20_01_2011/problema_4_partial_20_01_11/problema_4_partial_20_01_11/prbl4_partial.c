#define _CRT_SECURE_NO_WARNINGS

#include<stdio.h>
#include<stdbool.h>

void rotire_matrice_spre_dreapta(int mat[3][3]) {

	int aux = mat[2][2];
	int i, j;
	int* p = (int*)&mat[2][2];

	while (p > &mat[0][0]) {
		*p = *(p - 1);
		p--;
	}

	mat[0][0] = aux;

}

void formare_vector(int mat[3][3], int v[10], int* m) {

	int i, j;
	int k;
	bool ok = true;

	for (i = 0; i < 3; i++) {
		for (j = 0; j < 3; j++) {

			for (k = 0; k < 9 && ok == true; k++) {
				if (v[k] == mat[i][j]) {
					ok = false;
				}
			}

			if (ok == true) {
				v[*m] = mat[i][j];
				*m = *m + 1;
			}

			ok = true;

		}
	}
}

void problema4(int mat_noua[3][3], int v[10], int m) {

	int index = 0;
	int k = 0;

	while (index <= m / 2) {

		// min, max
		mat_noua[0][0] = v[k];
		mat_noua[2][2] = v[m - k - 1];

		rotire_matrice_spre_dreapta(mat_noua);

		k++;
		index++;

	}


}

int main() {


	int mat[3][3] = { 1,2,3,4,5,6,7,8,9 };
	int v[10], m = 0;
	int mat_noua[3][3] = { 0 };
	int i, j;

	formare_vector(mat, v, &m);
	problema4(mat_noua, v, m);

	printf("Matricea noua generata este:\n");

	for (i = 0; i < 3; i++) {
		for (j = 0; j < 3; j++) {
			printf("%d ", mat_noua[i][j]);
		}
		printf("\n");
	}
	
	

	return 0;
}
/*
0 1 2 3 4 5 6 7 8 
00 0 0 0 0 0 0 0 
*/