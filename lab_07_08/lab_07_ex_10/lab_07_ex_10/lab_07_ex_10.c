#define _CRT_SECURE_NO_WARNINGS
#include<stdio.h>

int main() {
    
	int a[101][101] = { 0 }, i, j;
	unsigned int n;
	
	printf("Introduceti numarul n: ");
	scanf("%u", &n);

	for (i = 0; i < n; i++) {

		a[i][n - 1] = 1;
		a[n - 1][i] = 1;

	}
	
	for (j = n - 2; j >= 0; j--) {
		for (i = n - 2; i >= 0; i--) {
			a[i][j] = a[i + 1][j] + a[i][j + 1];
		}
	}

	for (i = 0; i < n; i++) {
		for (j = 0; j < n; j++) {
			printf("%d  ", a[i][j]);
		}
		printf("\n");
	}


	return 0;
}