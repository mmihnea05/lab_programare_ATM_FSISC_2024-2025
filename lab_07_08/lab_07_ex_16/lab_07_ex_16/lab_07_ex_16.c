#define _CRT_SECURE_NO_WARNINGS
#define SIZE 101

#include<stdio.h>

void citire_matrice(int a[SIZE][SIZE], int n, int m) {

	int i, j;

	for (i = 0; i < n; i++) {
		for (j = 0; j < m; j++) {
			scanf("%d", &a[i][j]);
		}
	}

	printf("\n");

}


void afisare_matrice(int a[SIZE][SIZE], int n, int m) {

	int i, j;

	printf("Matricea afisata este:\n");

	for (i = 0; i < n; i++) {
		for (j = 0; j < m; j++) {
			printf("%d ", a[i][j]);
		}
		printf("\n");
	}

	printf("\n");

}

void sort_l_cresc_sub_diag_sec(int a[SIZE][SIZE], int n, int m) {

	int i, j;
	int l, p;

	/* (metoda I)
	for (i = 0; i < n; i++) {
		for (j = 0; j < m; j++) {

			if (i + j > n - 1) {

				for (l = j; l < m - 1; l++) {
					for (p = l + 1; p < m; p++) {
						if (a[i][l] > a[i][p]) {
							int aux = a[i][l];
							a[i][l] = a[i][p];
							a[i][p] = aux;
						}
					}
				}
			}
		}
	}
	*/


	// metoda II (mai eficienta)
	
	for (i = 0; i < n; i++) {
		for (j = m - i - 1; j < m; j++) {
			for (l = j; l < m - 1; l++) {
				for (p = l + 1; p < m; p++) {
		
					if (a[i][l] > a[i][p]) {

						int aux = a[i][l];
						a[i][l] = a[i][p];
						a[i][p] = aux;

					}

				}
			}
		}
	}

}


void rotire_matrice(int a[SIZE][SIZE], int n, int m, int k) {

	int a_trans[SIZE][SIZE] = { 0 };
	int i, j;
	int aux, ok = 0, cpyk = k;

	

	while (cpyk != 0) {

		for (i = 0; i < m; i++) {
			for (j = 0; j < n; j++) {
				a_trans[i][j] = a[j][i];
			}
		}
      
			aux = n;
			n = m;
			m = aux;
	   

		for (i = 0; i < n; i++) {
			for (j = 0; j < n / 2; j++) {
				aux = a_trans[i][j];
				a_trans[i][j] = a_trans[i][m - j - 1];
				a_trans[i][m - j - 1] = aux;
			}
		}

       for (i = 0; i < n; i++) {
		for (j = 0; j < m; j++) {
		
			a[i][j] = a_trans[i][j];
		   
		   }
	     }
	    
		cpyk--;
		
	}


}


void afisare_matrice_rotita(int a[SIZE][SIZE], int n, int m, int k) {

	int i, j;
	
	printf("Matricea afisata este:\n");

	for (i = 0; i < m; i++) {
		for (j = 0; j < n; j++) {
			printf("%d ", a[i][j]);
		}
		printf("\n");
	}


}


void suma_elem(int b[SIZE][SIZE], int n, int m) {

	int i;
	int k = 1, cpyk = 0, sum = 0, contor = 0;
	int st = 0, dr = 0;

	for (i = 0; i < n && k <= m; i++) {

		st = m / 2 - 1;
		dr = m / 2 + 1;


		while (contor < cpyk) {

			sum = sum + b[i][st] + b[i][dr];
			st--;
			dr++;
			contor++;

		}

		sum += b[i][m / 2];
		k += 2;
		cpyk++;
		contor = 0;
	}

	

	printf("\nSuma elementelor din multimea generata este: %d\n", sum);

}


void lung_lat_triunghi(int b[SIZE][SIZE], int n, int m) {

	int i, j;
	int l1 = 0, l2 = 0, baza = 0;
	int contor = 1, linie = 0;
	int st, dr, sum = 0, cpyk = 0, k = 1;

	while (contor < m) {
		
		linie++;
		contor += 2;

	}
	
	for (j = 0; j < m; j++) {
		baza += b[linie][j];
	}

	for (i = 0; i < n && k <= m && i != linie; i++) {

		st = m / 2 - 1;
		dr = m / 2 + 1;


		while (contor < cpyk && i != linie) {

			l1 = l1 + b[i][st];
			l2 = l2 + b[i][dr];

			st--;
			dr++;
			contor++;

		}

		
	   	k += 2;
		cpyk++;
		contor = 0;
	}

	l1 = l1 + b[linie][0];
	l2 = l2 + b[linie][m - 1];

	printf("\nSumele laturilor triunghiului sunt: %d, %d, %d", l1, l2, baza);

}

int main() {

	unsigned int n, m;
	int a[SIZE][SIZE] = { 0 }, b[SIZE][SIZE] = { 0 };
	int i, j;
	int l, p;
	int k;

	printf("Introduceti valoarea n: ");
	scanf("%d", &n);
	printf("Introduceti valoarea m: ");
	scanf("%d", &m);
	printf("Introduceti valoarea k: ");
	scanf("%d ", &k);
	
	// elementele de sub diagonala secundara : i + j > n - 1

	citire_matrice(a, n, m);

	for (i = 0; i < n; i++) {
		for (j = 0; j < m; j++) {
			b[i][j] = a[i][j];
		}
	}

	afisare_matrice(a, n, m);
	sort_l_cresc_sub_diag_sec(a, n, m);
	afisare_matrice(a, n, m);
	rotire_matrice(a, n, m, k);

	//pentru subpunctele 4, 5 lucram cu matricea initiala
	suma_elem(b, n, m);
	lung_lat_triunghi(b, n, m);
	return 0;
}

