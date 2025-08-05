#define _CRT_SECURE_NO_WARNINGS
#define SIZE 101

#include<stdio.h>

int main() {

	int n, i, index = 3;
	int v[SIZE];
	int a = 0, b = 1, c;

	printf("Introduceti valoarea n: ");
	scanf("%d", &n);

	if (n < 1) {

		printf("Valoare incorecta.");
		return 0;

	} else if (n == 1) {
		v[0] = 0;
	}
	else if (n == 2) {
		v[0] = 0;
		v[1] = 1;
	}
	else if (n >= 3) {

		c = a + b;
		a = b;
		b = c;
		
		v[0] = 0;
		v[1] = 1;
		v[2] = 1;
		
		for (i = 3; i < n; i++) {
			
			c = a + b;
			a = b;
			b = c;
	
			v[index] = c;
			index++;

		}

	}

	printf("\nVectorul tip Fibonacci este:\n");

	for (i = 0; i < n; i++) {

		printf("%d ", v[i]);

	}

	return 0;
}