#define _CRT_SECURE_NO_WARNINGS

#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<stdbool.h>

void mutare_sir(char*** cuvant, int* lungime, int pos) {

	int i;
	*lungime = *lungime + 2;
	char* temp = (char*)realloc(**cuvant, (*lungime + 1) * sizeof(char));

	if (temp == NULL) {
		printf("Eroare la alocarea memoriei.\n");
		exit(1);
	}

	for (i = *lungime; i >= pos + 2; i-=2) {
		temp[i] = temp[i - 2];
		temp[i - 1] = temp[i - 3];
	}

	

	temp[pos] = 'p';
	temp[pos + 1] = temp[pos - 1];

	**cuvant = temp;
}

char* memSir(const char* s)
{
	char* p;
	if (s == NULL)
		return NULL;
	if ((p = (char*)malloc(strlen(s) + 1)) != 0)
	{
		strcpy(p, s);
		return p;
	}
	else
		return 0;
}

const char* denumire_luna(int n, const char **ptr, const char **tpdl) {

	if (n >= 1 && n <= 12) {
		*ptr = tpdl[n];
		return *ptr;
	}
	else if(n >= 13 || n <= 0) {
		*ptr = "luna ilegala";
		return *ptr;
	}

}

int** alocare_matrice(int m, int n) {

	int** mat = (int**)malloc(m * sizeof(int*)); // alocam "liniile"
	int i;

	if (mat == NULL) {
		printf("Eroare la alocarea memoriei.\n");
		return 0;
	}

	for (i = 0; i < m; i++) {

		// alocam "coloanele"
		mat[i] = (int*)malloc(n * sizeof(int));

		if (mat[i] == NULL) {
			printf("Eroare la alocarea memoriei.\n");
			return 0;
		}
	}

	return mat;

}

void citire_matrice(int** mat, int m, int n) {

	int i, j;

	printf("Introduceti elementele matricei:\n");

	for (i = 0; i < m; i++) {
		for (j = 0; j < n; j++) {
			scanf("%d", &mat[i][j]);
		}
	}
}

void afisare_matrice(int** mat, int m, int n) {

	int i, j;

	printf("\nMatricea alocata dinamica este:\n");

	for (i = 0; i < m; i++)
	{
		for (j = 0; j < n; j++) {
			printf("%d ", mat[i][j]);
		}
		printf("\n");
	}
}

void dezalocare_matrice(int** mat, int m) {

	// dezalocam fiecare linie

	for (int i = 0; i < m; i++) {
		free(mat[i]);
	}

	// dezalocam pointerii care pointeza catre liniile matricei  (coloanele)
	free(mat);
}

void data(char** data_calendaristica) {

	int zi = 0, luna = 0, an = 0;
	int lungime = 0;
	int i;
	bool bisect = false;
	
	for (i = 0; i < strlen(*data_calendaristica); i++) {
		if (strchr("1234567890", (*data_calendaristica)[i])) {
			lungime++;
		}
		else {
			free(*data_calendaristica);
			printf("Data citita nu este valida!");

			exit(1);
		}
	}

	if (lungime != 8) {

		free(*data_calendaristica);
		printf("Data citita nu este valida!");

		exit(1);
	}
	
	for (i = 0; i < 8; i++) {
		if (i < 2) {
			zi = zi * 10 + ((*data_calendaristica)[i] - '0');
		}
		else if (i >= 2 && i <= 3) {
			luna = luna * 10 + ((*data_calendaristica)[i] - '0');
		}
		else {
			an = an * 10 + ((*data_calendaristica)[i] - '0');
		}
	}

	// verificare an bisect

	if (an % 400 == 0 || (an % 4 == 0 && an % 100)) {
		bisect = true;
	}

	// eliminare cazuri nefavorabile

	if (bisect == true && luna == 2 && zi > 29) {

		free(*data_calendaristica);
		printf("Data citita nu este valida!");

		exit(1);
	}

	if (bisect == false) {

		if (luna == 2 && zi > 28) {
			free(*data_calendaristica);
			printf("Data citita nu este valida!");

			exit(1);
		}
		else if ((luna == 4 || luna == 6 || luna == 9 || luna == 11) && zi > 30) {
			free(*data_calendaristica);
			printf("Data citita nu este valida!");

			exit(1);
		}
		else if ((luna == 1 || luna == 3 || luna == 5 || luna == 7 || luna == 8 || luna == 10 || luna == 12) && zi > 31){
			free(*data_calendaristica);
			printf("Data citita nu este valida!");

			exit(1);
		}

	}

	if (luna <= 0 || luna > 12 || zi > 31 || zi < 1) {
		free(*data_calendaristica);
		printf("Data citita nu este valida!");

		exit(1);
	}

	printf("Data calendaristica este: ");
	
	if (zi < 10) {
		printf("0%d // ", zi);
	}
	else {
		printf("%d // ", zi);
	}

	if (luna < 10) {
		printf("0%d // ", luna);
	}
	else {
		printf("%d // ", luna);
	}

	if (an < 1000) {
		printf("0%d", an);
	}
	else {
		printf("%d", an);
	}
}

void codificare(char** cuvant) {
	
	int lungime = strlen(*cuvant);
	int i = 0;

	for (i = 0; i < lungime;) {
		if (strchr("aeiou", (*cuvant)[i])) {
			mutare_sir(&cuvant, &lungime, i + 1);
			i += 3;
		}
		else {
			i++;
		}
	}

	(*cuvant)[lungime] = '\0';

}

void interschimbare_matrice(int*** mat1, int *n, int *m, int*** mat2, int *p, int *q) {

	int** aux;

		aux = *mat1;
		*mat1 = *mat2;
		*mat2 = aux;
		
		*n = *n ^ *p;
		*p = *p ^ *n;
		*n = *n ^ *p;

		*m = *m ^ *q;
		*q = *q ^ *m;
		*m = *m ^ *q;

}

void afisare_sir_codif(char** cuvant) {
	
	printf("Sirul codificat este: %s", *cuvant);

}

int main() {
	
#pragma region ex.1

	printf("Exercitiul 1 : \n");

	const char* sir = "Mihnea, Maia";
	char* sir_copiat;

	sir_copiat = memSir(sir);

	if (sir_copiat != NULL) {

		printf("Sirul original este: %s\n", sir);
		printf("Sirul copiat este: %s\n", sir_copiat);

		free(sir_copiat);
	}
	else {
		printf("Eroare la alocarea memoriei.\n");
	}

	printf("\n\n");

#pragma endregion

#pragma region ex.2

	const char* tpdl[] =
	{
		"luna ilegala",
		"ianuarie",
		"februarie",
		"martie",
		"aprilie",
		"mai",
		"iunie",
		"iulie",
		"august",
		"septembrie",
		"octombrie",
		"noiembrie",
		"decembrie"
	};

	printf("Exercitiul 2: \n");

	int n1;
	const char* ptr;

	ptr = (const char*)malloc(13 * sizeof(const char));

	printf("Introduceti numarul n: ");
	scanf("%d", &n1);

	ptr = denumire_luna(n1, &ptr, tpdl);

	printf("Functia returneaza: %s", ptr);

	printf("\n\n");

#pragma endregion

#pragma region ex.3

	printf("Exercitiul 3: \n");

	int linii, coloane;

	printf("Introduceti numarul de linii: ");
	scanf("%d", &linii);

	printf("Introduceti numarul de coloane: ");
	scanf("%d", &coloane);

	int** mat = alocare_matrice(linii, coloane);
	
	citire_matrice(mat, linii, coloane);
	afisare_matrice(mat, linii, coloane);
	dezalocare_matrice(mat, linii);

	printf("\n\n");

#pragma endregion
	
#pragma region ex.4

	printf("Exercitiul 4: \n");
 
	char* data_calendaristica = (char*)malloc(9 * sizeof(char));

	if (data_calendaristica == NULL) {
		printf("Eroare la alocarea dinamica.");
		return 0;
	}

	printf("Introduceti data conform formatului zzllaaaa: ");
	
	
	 if (scanf("%s", data_calendaristica) == NULL) {
		printf("Eroare la citirea datei.\n");
		free(data_calendaristica);
		return 0;
	}
	
	data_calendaristica[strlen(data_calendaristica)] = '\0';
	data(&data_calendaristica);
	free(data_calendaristica);

#pragma endregion
	
#pragma region ex.5

	printf("\n\n");
	printf("Exercitiul 5: \n");

	char* cuvant = (char*)malloc(31 * sizeof(char));

	if (cuvant == NULL) {
		printf("Eroare la alocarea dinamica.\n");
		return 0;
	}

	printf("Introduceti cuvantul: ");
	scanf("%s", cuvant);
	cuvant[strlen(cuvant)] = '\0';

	codificare(&cuvant);
	afisare_sir_codif(&cuvant);
	free(cuvant);
#pragma endregion
	
#pragma region ex.6

printf("\n\n");
printf("Exercitiul 6: \n");

int n, m, p, q;
int i, j;

printf("Introduceti numarul de linii a primei matrice: ");
scanf("%d", &n);

printf("Introduceti numarul de coloane a primei matrice: ");
scanf("%d", &m);

int** mat1 = (int**)malloc(n * sizeof(int*));

for (i = 0; i < n; i++) {
	mat1[i] = (int*)malloc(m * sizeof(int));
}


printf("Introduceti elementelei matricei 1: \n");


for (i = 0; i < n; i++) {
	for (j = 0; j < m; j++) {
		scanf("%d", &mat1[i][j]);
	}
}

printf("Introduceti numarul de linii a celei de-a doua matrice: ");
scanf("%d", &p);

printf("Introduceti numarul de coloane a celei de-a doua matrice: ");
scanf("%d", &q);


int** mat2 = (int**)malloc(p * sizeof(int*));

for (i = 0; i < p; i++) {
	mat2[i] = (int*)malloc(q * sizeof(int));
}

printf("Introduceti elementele matricei 2: \n");

for (i = 0; i < p; i++) {
	for (j = 0; j < q; j++) {
		scanf("%d", &mat2[i][j]);
	}
}

interschimbare_matrice(&mat1, &n, &m, &mat2, &p, &q);
afisare_matrice(mat1, n, m);
afisare_matrice(mat2, p, q);
dezalocare_matrice(mat1, n);
dezalocare_matrice(mat2, p);

#pragma endregion



	return 0;
}