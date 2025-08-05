#define _CRT_SECURE_NO_WARNINGS
#define SIZE 51

#include<stdio.h>

// calcularea matricei A^n


int main() {

	int n;
	int i, j, k;
	int putere, contputere = 1;
	int a[SIZE][SIZE] = {0}, b[SIZE][SIZE] = {0}, c[SIZE][SIZE] = {0};
	scanf("%d %d", &n, &putere);

	for (i = 0; i < n; i++) {
		for (j = 0; j < n; j++) {
			scanf("%d", &a[i][j]);
			b[i][j] = a[i][j];
		}
	}

	
	while (contputere < putere) {

		for (i = 0; i < n; i++) {
			for (j = 0; j < n; j++) {
				for (k = 0; k < n; k++) {
					c[i][j] += a[i][k] * b[k][j];
				}
			}
		}

		for (i = 0; i < n; i++) {
			for (j = 0; j < n; j++) {
				b[i][j] = c[i][j];
				c[i][j] = 0;
			}
		}

		contputere++;

	}

	printf("\n");

	for (i = 0; i < n; i++) {
		for (j = 0; j < n; j++) {
			printf("%d ", b[i][j]);
		}
		printf("\n");
	}

	return 0;
}

/*

putere = 3
contputere = 1

conditie in bucla : conputere < putere (mai mic strict !!!)

 a : 2 2
     2 2

b : 8 8 
    8 8

c : 8 8 
    8 8

	c = a * b
    b = c


*/

