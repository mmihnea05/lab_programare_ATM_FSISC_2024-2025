#define _CRT_SECURE_NO_WARNINGS
#define SIZE 51

#include<stdio.h>
#include<math.h>

int main() {

	int m, n;
	int a[SIZE][SIZE], ciur[(SIZE * SIZE) + 1];
	int i, j, k, ok = 0, elem_maxim = 0;
	int nr1, nr2, nr3;

	printf("Introduceti numarul m: ");
	scanf("%d", &m);
	printf("Introduceti numarul n: ");
	scanf("%d", &n);

	
	for (i = 0; i < m; i++) {
		for (j = 0; j < n; j++) {

			scanf("%d", &a[i][j]);

			if (a[i][j] > elem_maxim) {
				elem_maxim = a[i][j];
			}

		}
	}
	
	// implementarea: Ciurul lui Eratostene

	for (i = 0; i <= elem_maxim; i++) {
		ciur[i] = 0;
	}


	ciur[0] = 1;
	ciur[1] = 1;

	for (i = 2; i <= sqrt(elem_maxim); i++) {

		if (ciur[i] == 0) {

			for (k = 2; k <= (elem_maxim) / i; k++) {
				ciur[k * i] = 1;
			}

		}

	}

	printf("Numerele din matrice care indeplinesc conditia din cerinta sunt: ");

	for (i = 0; i < m; i++) {
		for (j = 0; j < n; j++) {
			for (nr1 = 2; nr1 < elem_maxim && ok == 0; nr1++) {
				for (nr2 = 2; nr2 < elem_maxim && ok == 0; nr2++) {
					for (nr3 = 2; nr3 < elem_maxim && ok == 0; nr3++) {
						
						if (ciur[nr1] == 0 && ciur[nr2] == 0 && ciur[nr3] == 0 && (nr1 * nr2 * nr3) == a[i][j]) {
							ok = 1;
							printf("%d ", a[i][j]);
						}

					}
				}
			}
			ok = 0;
		}
	}
	

	return 0;
}


