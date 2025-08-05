#define _CRT_SECURE_NO_WARNINGS

#include<stdio.h>
#include<stdlib.h>
#include<string.h>

void ex1() {

	int numar = 1, n = 1;
	int* p = (int*)malloc(n * sizeof(int));
	int i;

	if (p == NULL) {
		printf("Eroare la alocarea dinamica!\n");
		exit(1);
	}

	while (numar) {

		printf("Introduceti un numar: ");
		scanf("%d", &numar);
		p[n - 1] = numar;
		n++;

		int *temp = (int*)realloc(p, n * sizeof(int));
		if (temp != NULL) {
			p = temp;
		}
		else {
			printf("Eroare la alocarea dinamica!\n");
			free(temp);
			free(p);
			temp = NULL;
			exit(1);
		}
		

	}

	printf("Afisarea inversa a numerelor este: ");
	for (i = n - 2; i >= 0; i--) {
		printf("%d ", p[i]);
	}
	printf("\n");
	free(p);

}

void ex2() {

	unsigned int n, m;
	unsigned int nr_p = 1;
	int i, ok = 0;

	char* p = (char*)malloc(nr_p * sizeof(char));

	if (p == NULL) {
		printf("Eroare la alocarea dinamica!\n");
		exit(1);
	}


	printf("Introduceti numarul n: ");
	scanf("%d", &n);

	if (n == 1) {

		printf("Introduceti numarul de caractere al cuvantului: ");
		scanf("%d", &m);

		char* cuv = (char*)malloc(m * sizeof(char));

		if (cuv == NULL) {
			printf("Eroare la alocarea dinamica!\n");
			exit(1);
		}

		printf("Introduceti cuvantul: ");
		scanf("%s", cuv);

		char* temp = (char*)realloc(p, m * sizeof(char));

		if (temp != NULL) {
			p = temp;
		}
		else {
			free(temp);
			temp = NULL;
		}

		printf("Sirul construit este: ");
		for (i = 0; i < m; i++) {
			p[i] = cuv[i];
			printf("%c", p[i]);
		}
		ok = 1;
		free(p);
		printf("\n");
	}

	


	while (n && ok == 0) {

		printf("Introduceti numarul de caractere al cuvantului: ");
		scanf("%d", &m);

		char* cuv = (char*)malloc(m * sizeof(char));

		if (cuv == NULL) {
			printf("Eroare la alocarea dinamica!\n");
			exit(1);
		}

		printf("Introduceti cuvantul: ");
		scanf("%s", cuv);

		if (nr_p == 1) {

			char* temp = (char*)realloc(p, (nr_p + m) * sizeof(char));

			if (temp != NULL) {
				temp = cuv;
				p = temp;
				nr_p = nr_p + m;
			}
			else {
				printf("Eroare la alocarea dinamica!\n");
				free(temp);
				temp = NULL;
				free(p);
				exit(1);
			}

		}
		else if (nr_p != 1 && p[nr_p - 2] == cuv[1] && p[nr_p - 3] == cuv[0]) {
		
			char* temp = (char*)realloc(p, (nr_p + m + 1) * sizeof(char));
			int contor = 0;

			temp[nr_p - 1] = '-';
			for (i = nr_p; i <= nr_p + m - 1; i++) {
				temp[i] = cuv[contor];
				contor++;
			}
			
			contor = 0;
			if (temp != NULL) {
				p = temp;
				nr_p = nr_p + m + 1;
			}
			else {
				printf("Eroare la alocarea dinamica!\n");
				free(temp);
				temp = NULL;
				free(p);
				exit(1);
			}

		}
		n--;
	}

	     if(ok == 0){

		// afisare
		//lungime = nr_p;
		int lungime = nr_p;

		p[lungime - 1] = '\0';

		// mai realocam o tura pentru a eficientiza memoria alocata

		char* temp = (char*)realloc(p, lungime * sizeof(char));

		if (temp != NULL) {
			p = temp;
		}
		else {
			printf("Eroare la alocarea dinamica!");
			free(temp);
			temp = NULL;
			free(p);
			exit(1);
		}

		printf("Sirul construit este: ");
		for (i = 0; i < lungime; i++) {
			printf("%c", p[i]);
		}

		free(p);
		printf("\n");
	
		}
}

void ex3() {

	unsigned int n;
	int i, j, k;

	printf("Introduceti numarul n: ");
	scanf("%d", &n);

	int** mat1 = (int**)malloc(n * sizeof(int*));

	if (mat1 == NULL) {
		printf("Eroare la alocarea dinamica!");
		free(mat1);
		mat1 = NULL;
		exit(1);
	}

	int** mat2 = (int**)malloc(n * sizeof(int*));

	if (mat2 == NULL) {
		printf("Eroare la alocarea dinamica!");
		free(mat2);
		free(mat1);
		mat2 = NULL;
		exit(1);
	}

	// alocam matricea inferior triunghiulara si cea superior triunghiulara

	for (i = 0; i < n; i++) {

		mat1[i] = (int*)malloc((i + 1) * sizeof(int));

		if (mat1[i] == NULL) {
			printf("Eroare la alocarea dinamica!");
			free(mat1[i]);
			mat1[i] = NULL;
			exit(1);
		}

		mat2[i] = (int*)malloc((n - i) * sizeof(int));

		if (mat2[i] == NULL) {
			printf("Eroare la alocarea dinamica!");
			free(mat2[i]);
			mat2[i] = NULL;
			exit(1);
		}

	}

	// citim elementele matricei inferior triunghiulare

	printf("Introduceti elementele matricei inferior triunghiulare: ");

    for (i = 0; i < n; i++) {
		for (j = 0; i >= j; j++) {
			scanf("%d", &mat1[i][j]);
		}
	}

	printf("Introduceti elementele matricei superior triunghiulare: ");

	for (i = 0; i < n; i++) {
		for (j = i; j < n; j++) {
			scanf("%d", &mat2[i][j]);
		}
	}

	// declaram matricea noua alocata dinamic

	int** mat = (int**)calloc(n, sizeof(int));
/*
	if (mat == NULL) {
		printf("Eroare la alocarea dinamica!");
		free(mat);
		mat = NULL;
		free(mat1);
		free(mat2);
		exit(1);
	}
	*/
	for (i = 0; i < n; i++) {
		mat[i] = (int*)calloc(n, sizeof(int));
	}


	// efectuam inmultirea matricelor

	for (i = 0; i < n; i++) {
		for (j = 0; j < n; j++) {
			for (k = 0; k < n; k++) {
				if (i >= k && k <= j) {
					mat[i][j] = mat[i][j] + mat1[i][k] * mat2[k][j];
				}
		    }
		}
	}


	// afisare matrice noua

	for (i = 0; i < n; i++) {
		for (j = 0; j < n; j++) {
			printf("%d ", mat[i][j]);
		}
		printf("\n");
	}


    // dezalocarea matricelor

	for (i = 0; i < n; i++) {
		free(mat[i]);
		/*
		free(mat1[i]);
		free(mat2[i]);
		*/
	}
/*
	free(mat);
	free(mat1);
	free(mat2);
  */  
}

int main() {

	ex1();
	ex2();
	ex3();

	return 0;
}

// niciodata nu dam free la realocare la temp (se distruge zona noua de memorie realocata) !!!!!!