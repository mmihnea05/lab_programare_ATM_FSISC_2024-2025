#define _CRT_SECURE_NO_WARNINGS
#define SIZE 51

#include<stdio.h>

void citire_matrice(int a[SIZE][SIZE], int n, int m) {

	int i, j;

	for (i = 0; i < n; i++) {
		for (j = 0; j < m; j++) {
			scanf("%d", &a[i][j]);
		}
	}

}


void matrice_transpusa(int a[SIZE][SIZE], int n, int m) {

	int i, j;

	printf("Matricea transpusa este:\n");

	for (j = 0; j < m; j++) {
		for (i = 0; i < n; i++) {
			printf("%d ", a[i][j]);
		}
		printf("\n");
	}


}

void inmultire_mat_cu_index(int a[SIZE][SIZE], int n, int m, int index) {

	int i, j;
	int vect[SIZE * SIZE] = {0}, cont = 0;


	for (i = 0; i < n; i++) {
		for (j = 0; j < m; j++) {
			vect[cont] = vect[cont] + a[index][j] * a[i][j];
		}
		cont++;
	}

	printf("\nInmultirea matricei cu indexul %d este:\n", index);

	for (i = 0; i < cont; i++) {
		printf("%d ", vect[i]);
	}

}

void ordoneaza_dupa_ma(int a[SIZE][SIZE], int n, int m) {

	int i, j, k, l, ok = 0;
	int suma1 = 0, suma2 = 0;
	float ma1 = 0, ma2 = 0;

	while (ok == 0) {

		ok = 1;

		for (i = 0; i < n - 1; i++) {

			for (j = 0; j < m; j++) {
				suma1 += a[i][j];
				suma2 += a[i + 1][j];
			}

			ma1 = (float)((float)suma1 / (float)m);
			ma2 = (float)((float)suma2 / (float)m);

			if (ma1 > ma2) {

				for (l = 0; l < m; l++) {

					int aux = a[i][l];
					a[i][l] = a[i + 1][l];
					a[i + 1][l] = aux;

				}
			}

			suma1 = 0;
			suma2 = 0;

		}

		suma1 = 0;
		suma2 = 0;

		for (i = 0; i < n - 1 && ok == 1; i++) {

			for (j = 0; j < m && ok == 1; j++) {
				suma1 += a[i][j];
				suma2 += a[i + 1][j];
			}

			ma1 = (float)((float)suma1 / (float)m);
			ma2 = (float)((float)suma2 / (float)m);

			if (ma1 > ma2) {
				ok = 0;
				break;
			}

			suma1 = 0;
			suma2 = 0;

		}

	}

	printf("\n\nMatricea ordonata pe linii dupa media aritmetica este:\n");

	for (i = 0; i < n; i++) {
		for (j = 0; j < m; j++) {
			printf("%d ", a[i][j]);
		}
		printf("\n");
	}

}


int main() {

	unsigned int n, m;
	int a[SIZE][SIZE] = { 0 };
	int i, j;
	int index;

	printf("Introduceti valoarea n: ");
	scanf("%d", &n);
	printf("Introduceti valoarea m: ");
	scanf("%d", &m);
	printf("Introduceti valoarea indexului liniei: ");
	scanf("%d", &index);

	
	citire_matrice(a, n, m);
	

    printf("\n");

	matrice_transpusa(a, n, m);
	inmultire_mat_cu_index(a, n, m, index);
	ordoneaza_dupa_ma(a, n, m);


	return 0;
}



