#define _CRT_SECURE_NO_WARNINGS
#define SIZE 101

#include<stdio.h>
#include<math.h>


void interval(int mat[SIZE][SIZE], int n, int m, int a, int b) {

	int i, j;

	printf("Numerele din matrice prezente in interval sunt: ");

	for (i = 0; i < n; i++) {
		for (j = 0; j < m; j++) {
			if (a <= mat[i][j] && mat[i][j] <= b) {
				printf("%d ", mat[i][j]);
			}
		}
	}

	printf("\n");

}


void min_max(int mat[SIZE][SIZE], int n, int m, int min, int max) {

	int i, j;
	
	for (i = 0; i < n; i++) {
		for (j = 0; j < m; j++) {
			
			if (mat[i][j] > max) {
				max = mat[i][j];
			}

			if (mat[i][j] < min) {
				min = mat[i][j];
			}
		}
	}

	printf("Valoarea minima a matricei este: %d\n", min);
	printf("Valoarea maxima a matricei este: %d\n", max);

}


void matrice_nr_inversate(int mat[SIZE][SIZE], int n, int m) {

	int i, j, ogl = 0, nr = 0;
	int inv_mat[SIZE][SIZE] = { 0 };

	for (i = 0; i < n; i++) {
		for (j = 0; j < m; j++) {

			nr = mat[i][j];
			
			while (nr) {
				ogl = ogl * 10 + nr % 10;
				nr /= 10;
			}

			inv_mat[i][j] = ogl;
			ogl = 0;

		}
	}
	
	printf("Matricea cu numerele inversate este:\n");

	for (i = 0; i < n; i++) {
		for (j = 0; j < m; j++) {
			printf("%d ", inv_mat[i][j]);
		}
		printf("\n");
	}


}

void suma_doua_cuburi(int mat[SIZE][SIZE], int n, int m) {

	int v[SIZE * SIZE], p = 0;
	int a = 0, b = 0, i, j;
	int x, r, s;
	int ok = 0;

	printf("Numerele ce indeplinesc conditita cerintei sunt:\n");


	for (i = 0; i < n; i++) {
		for (j = 0; j < m; j++) {
			
			ok = 0;
			x = mat[i][j];
			r = pow(a, 3);
			s = pow(b, 3);


			for (a = 0; r <= x && ok == 0; a++) {
				
				r = pow(a, 3);
				

				for (b = 0; s <= x && ok == 0; b++) {
					
					
					if ((r + s) == x) {
						v[p] = x;
						ok = 1;
						p++;
						break;
					}
					
					s = pow(b, 3);

				}

            b = 0;
			s = pow(b, 3);
			
			}

			a = 1;
			b = 1;
			
			
		}
	}



	for (i = 0; i < p; i++) {
		printf("%d ", v[i]);
	}


}

int main() {

	int mat[SIZE][SIZE];
	int n, m, i, j;
	int a, b;
	int min, max = 0;

	printf("Introduceti numarul n: ");
	scanf("%d", &n);
	printf("Introduceti numarul m: ");
	scanf("%d", &m);

	printf("Introduceti capatul din stanga al intervalului: ");
	scanf("%d", &a);
	printf("Introduceti capatul din dreapta al intervalului: ");
	scanf("%d", &b);

	for (i = 0; i < n; i++) {
		for (j = 0; j < m; j++) {
			scanf("%d", &mat[i][j]);
		}
	}

	min = mat[0][0];

	interval(mat, n, m, a, b);
	min_max(mat, n, m, min, max);
	matrice_nr_inversate(mat, n, m);
	suma_doua_cuburi(mat, n, m);


	return 0;
}

