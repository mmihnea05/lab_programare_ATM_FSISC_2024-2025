#include<stdio.h>
#define SIZE 101
#define SIZE_MAT 21


int main() {

	//ex.1 
	/*
	int v[SIZE], n, i;
	scanf("%d", &n);

	for (i = 0; i < n; i++) {
		
		scanf("%d", &v[i]);
		
	}

	for (i = 0; i < n; i++) {

		if (i % 2) {
			printf("%d ", v[i]);
		}

	}
	*/


	//ex.2
	/*
	int a[SIZE_MAT][SIZE_MAT] = {0}, i, j, n, m;
	scanf("%d %d", &n, &m);

	for (i = 0; i < n; i++) {
		for (j = 0; j < m; j++) {
			scanf("%d", &a[i][j]);
		}
	}

	for (i = 0; i < n; i++) {

		if (i % 2 == 0) {

			for (j = 0; j < m; j++) {
				if (a[i][j] % 2) {
					printf("%d ", a[i][j]);
				 }
			}

		}
	}
	*/


	//ex.3
	/*
	int v[SIZE], n, sum = 0, i;
	scanf("%d", &n);

	for (i = 0; i < n; i++) {
		scanf("%d", &v[i]);
		sum += v[i];
	}

	printf("%.2f", (float)(sum / n));
	*/

	//ex.4
	/*
	int valori[SIZE], ponderi[SIZE], n, sum = 0, cont = 0;
	scanf("%d", &n);

	int i;
	for (i = 0; i < n; i++) {
		scanf("%d", &valori[i]);
	}

	for (i = 0; i < n; i++) {
		scanf("%d", &ponderi[i]);
	}

	for (i = 0; i < n; i++) {

		sum += ponderi[i];
		cont = cont + valori[i] * ponderi[i];

	}
	
	printf("%.2f", (cont / (float)sum));
	*/
	


	//ex.5 (Bubble Sort)
	/*
	int v[SIZE], n, ok = 0, i;
	scanf("%d", &n);

	for (i = 0; i < n; i++) {
		scanf("%d", &v[i]);
	}


	do {
		ok = 1;


		for (i = 0; i < n - 1; i++) {
			if (v[i] > v[i + 1]) {
				int aux = v[i];
				v[i] = v[i + 1];
				v[i + 1] = aux;
				ok = 0;
			 }
		}


	} while (ok == 0);


	for (i = 0; i < n; i++) {
		printf("%d ", v[i]);
	}
	*/

	//ex.6 (Selection Sort)
/*
int v[SIZE], n, i, j;
scanf("%d", &n);

for (i = 0; i < n; i++) {
	scanf("%d", &v[i]);
}

for (i = 0; i < n - 1; i++) {
	for (j = i + 1; j < n; j++) {
		if (v[i] > v[j]) {
			int aux = v[i];
			v[i] = v[j];
			v[j] = aux;
		}
	}
}

for (i = 0; i < n; i++) {
	printf("%d ", v[i]);
}
*/
	return 0;
}