#define _CRT_SECURE_NO_WARNINGS
#define SIZE 51

#include<stdio.h>

int main() {

	int m, n, i, j, x, l, p, k, contor = 1;
	int a[SIZE][SIZE] = { 0 }, mat1[SIZE][SIZE] = { 0 }, mat2[SIZE][SIZE] = { 0 };

	l = 0;
	p = 0;

	printf("Introduceti valoarea m: ");
	scanf("%d", &m);
	printf("Introduceti valoarea n: ");
	scanf("%d", &n);
	printf("Introduceti valoarea k: ");
	scanf("%d", &k);


	for (i = 0; i < m; i++) {
		for (j = 0; j < m; j++) {

			scanf("%d", &a[i][j]);
			mat1[i][j] = a[i][j];
			mat2[i][j] = 0;
		
		}
	}



	while (contor < k) {

		for (i = 0; i < m; i++) {
			for (j = 0; j < m; j++) {
				for (x = 0; x < m; x++) {
					mat2[l][p] = mat2[l][p] + a[i][x] * mat1[x][j];
				}
				p++;
			}
			l++;
			p = 0;
		}


		for (i = 0; i < m; i++) {
			for (j = 0; j < m; j++) {
				mat1[i][j] = mat2[i][j];
				mat2[i][j] = 0;
			}
		}

		l = 0, p = 0;
		contor++;
	}

	printf("\nMatricea A la %d este:\n", k);

	for (i = 0; i < m; i++) {
		for (j = 0; j < m; j++) {
			printf("%d ", mat1[i][j]);
		}
		printf("\n");
	}

	return 0;
}
