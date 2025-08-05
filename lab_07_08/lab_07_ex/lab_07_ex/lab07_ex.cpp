#define _CRT_SECURE_NO_WARNINGS
#include<stdio.h>
#define SIZE 101


int main() {
	
	//ex.1
	/*
	int v[SIZE], sum = 0, i, n, cont = 0;
	scanf("%d", &n);

	for (i = 0; i < n; i++) {
		scanf("%d", &v[i]);

		if (v[i] > 0) {
			sum += v[i];
			cont++;
		}
	}

	printf("%.2f", ((float)sum / (float)cont));
	*/ 

	//ex.2

	/*
	int v[SIZE], n, i, j, ant, ok = 0;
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
		if (v[i] == v[i + 1]) {
			ok = 1;
		}
		else if (v[i] != v[i + 1] && ok == 0) {
			printf("%d ", v[i]);
		}
		else if (v[i] != v[i + 1] && ok == 1) {
			ok = 0;
		}
	}

	//verificam pentru ultimul numar din vector

	if (v[i] != v[i + 1] && ok == 0) {
		printf("%d", v[i]);
	}
	*/

	//ex.3

	/*
	int v[SIZE], n, x, i, j, k;
	scanf("%d %d", &n, &x);

	for (i = 0; i < n; i++) {
		scanf("%d", &v[i]);
	}

	for (i = 0; i < n; i++) {

		k = i + 1;

		for (j = 0; j < n; j++) {

			if (k == j) {
				printf("%d ", x);
			}
			printf("%d ", v[j]);
		}

		if (i == n - 1) {
			printf("%d", x);
		}

		printf("\n");
	}
	*/


	//ex.4
	/*

	unsigned int n, i, poz;
	scanf("%u", &n);

	float v[SIZE], medie_aritm = 0;

	for (i = 0; i < n; i++) {
		scanf("%f", &v[i]);
	}

	for (i = 0; i < n - 1; i += 2) {
		
		medie_aritm = ((float)v[i] + (float)v[i + 1])/2;

		for (poz = n + 1; poz >= i + 1; poz--) {
			v[poz] = v[poz - 1];
		}

		v[poz + 1] = medie_aritm;
		n++;

	}

	for (i = 0; i < n; i++) {
		printf("%.2f ", v[i]);
	}
	*/


//ex.5
/*

unsigned int n, p, i, poz;
scanf("%u %u", &n, &p);

poz = n + p;
i = n - 1;


int v[SIZE];

for (i = 0; i < n; i++) {
	scanf("%d", &v[i]);
}

while (poz >= p) {
    
	v[poz] = v[i];
	i--;
	poz--;

}



for (i = 0; i <= poz; i++) {
	v[i] = v[n + i];
}

for (i = 0; i < n; i++) {
	printf("%d ", v[i]);
}

*/


//ex.6
/*
int v1[SIZE], v2[SIZE], n, m, v3[SIZE];
int i, j, k = 0;
scanf("%d %d", &n, &m);

for (i = 0; i < n; i++) {
	scanf("%d", &v1[i]);
}

for (i = 0; i < m; i++) {
	scanf("%d", &v2[i]);
}

i = 0, j = 0;

while (i < n && j < m) {

	if (v1[i] < v2[j]) {
		v3[k] = v1[i];
		i ++;
	} else {
		v3[k] = v2[j];
		j++;
	}

	k++;
}

while (i < n) {
	v3[k] = v1[i];
	i++;
	k++;
}

while (j < m) {
	v3[k] = v2[j];
	j++;
	k++;
}



for (i = 0; i < (n + m); i++) {
	printf("%d ", v3[i]);
}
*/


//ex.7
/*
int n, m, ka;
scanf("%u %u", &n, &m);
int p;
scanf("%d %d", &p, &ka);

int a[SIZE][SIZE], i, j;

for (i = 0; i < n; i++) {
	for (j = 0; j < m; j++) {
		scanf("%d", &a[i][j]);
	}
}

printf("\nmatricea transpusa este:\n");

for (i = 0; i < n; i++) {
	for (j = 0; j < m; j++) {
		printf("%d ", a[j][i]);
	}
	printf("\n");
}

printf("\nelementele deasupra diagonalei secundare sunt:\n");
//n == m !!!
for (i = 0; i < n; i++) {
	for (j = 0; j < m; j++) {
		if (i + j < n - 1) {
			printf("%d ", a[i][j]);
		}
	}
}

printf("\n");

int ok = 1;
//n == m !!!
for (i = 0; i <= n && ok == 1; i++) {
	for (j = i + 1; i < j && j < m && ok == 1; j++) {
		if (a[i][j] != a[j][i]) {
			ok = 0;
		}
	}
}  

if (ok == 1) {
	printf("\nmatricea este simetrica fata de diagonala principala\n");
}
else {
	printf("\nmatricea nu este simetrica fata de diagonala principala\n");
}


printf("\ninmultirea matricei initiale cu cea transpusa:\n");

int matrice_transpusa[SIZE][SIZE], contor = 0;

for (i = 0; i < m; i++) {
	for (j = 0; j < n; j++) {
		matrice_transpusa[i][j] = a[j][i];
	}
}

for (i = 0; i < n; i++) {
	for (j = 0; j < m; j++) {
		for (int k = 0; k < m; k++) {
			contor = contor + a[i][k] * matrice_transpusa[k][j];
		}
		printf("%d ", contor);
		contor = 0;
	}
	printf("\n");
	
}

printf("\n");
//n == m !!!

printf("matricea initiala la puterea p este:\n");
contor = 0;
int matrice_inmultita[SIZE][SIZE] = {0}, index = 0, i1 = 0, j1 = 0, mat[SIZE][SIZE];

for (i = 0; i < n; i++) {
	for (j = 0; j < m; j++) {
		mat[i][j] = a[i][j];
	}
}

while (index < p - 1) {

	for (i = 0; i < n; i++) {
		for (j = 0; j < m; j++) {
			for (int k = 0; k < m; k++) {
				matrice_inmultita[i1][j1] = matrice_inmultita[i1][j1] + mat[i][k] * a[k][j];
			}
		
			j1++;

		}

		j1 = 0;
		i1++;

	}

	for (i = 0; i < n; i++) {
		for (j = 0; j < m; j++) {
			mat[i][j] = matrice_inmultita[i][j];
			matrice_inmultita[i][j] = 0;
		}
	}
	i1 = 0;
	j1 = 0;
	index ++;
}
printf("\n");

for (i = 0; i < n; i++) {
	for (j = 0; j < m; j++) {
		printf("%d ", mat[i][j]);
	}
	printf("\n");
}

printf("\nse va genera vectorul suma si ulterior afisa:\n");

int suma[SIZE];

for (i = 0; i < n; i++) {
	suma[i] = 0;
}

for (i = 0; i < n; i++) {
	suma[i] = a[i][i] + a[i][n - i - 1];
	printf("%d ", suma[i]);
}

printf("\n");
printf("inmultirea matricei cu vectorul de elemente corespunzator linii k a matricei:\n");

int rezultat[SIZE], c = 0;

for (i = 0; i < n; i++) {
	rezultat[i] = 0;
}


for (i = 0; i < m; i++) {
	for (j = 0; j < n; j++) {
		rezultat[c] = rezultat[c] + a[i][j] * a[ka][j];
	}
	c++;
}
for (i = 0; i < c; i++) {
	printf("%d ", rezultat[i]);

}

*/




	return 0;
}
