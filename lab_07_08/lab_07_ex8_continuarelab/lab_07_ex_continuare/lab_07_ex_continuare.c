#define _CRT_SECURE_NO_WARNINGS
#define SIZE 101

#include<stdio.h>
#include<math.h>

//ex. 8

float determinant(float a, float b, float c, float d, float e, float f) {

	return ((1 * c * f) + (1 * e * b) + (1 * a * d) - (1 * c * b) - (1 * a * f) - (1 * e * d));

}




int main() {

	unsigned int n, index = 0, arie_triunghi, arie_triunghi_max = 0, determ;
	int i, j, k;
	float x[SIZE], y[SIZE];

	printf("Introduceti numarul de puncte: ");
	scanf("%d", &n);

	if (n < 3) {
		printf("Trebuie sa existe cel putin 3 puncte.\n");
		return 1;
	}


	while (index < n) {

		printf("Punctul %d (x, y): ", index + 1);
		scanf("%f %f", &x[index], &y[index]);

		index++;
	}

	for (i = 0; i < n - 2; i++) {
		for (j = i + 1; j < n - 1; j++) {
			for (k = j + 1; k < n; k++) {
				
				determ = determinant(x[i], y[i], x[j], y[j], x[k], y[k]);
				if (determ == 0) {
					printf("Punctele (%.2f, %.2f) ; (%.2f, %.2f) ; (%.2f, %.2f) sunt coliniare.\n", x[i], y[i], x[j], y[j], x[k], y[k]);
				}

				arie_triunghi = ((abs)(determ))/ 2;
				
				if (arie_triunghi > arie_triunghi_max) {
					arie_triunghi_max = arie_triunghi;
				}
			}
		}
	}

	for (i = 0; i < n - 2; i++) {
		for (j = i + 1; j < n - 1; j++) {
			for (k = j + 1; k < n; k++) {
				determ = determinant(x[i], y[i], x[j], y[j], x[k], y[k]);
				arie_triunghi = ((abs)(determ)) / 2;

				if (arie_triunghi == arie_triunghi_max) {
					printf("Punctele (%.2f, %.2f) ; (%.2f, %.2f) ; (%.2f, %.2f) au aria triunghiului determinata maxima.\n ", x[i], y[i], x[j], y[j], x[k], y[k]);
				}

			}
		}
	}


	
	return 0;
}

/*
x = 1 2 3 4 
y = 2 3 4 5

(1, 2) (2, 3) (3, 4) (4, 5)

(1, 2) (2, 3) (3, 4)  ;  (1, 2), (2, 3), (4,5) ; (1, 2), (3,4) (4,5)




*/