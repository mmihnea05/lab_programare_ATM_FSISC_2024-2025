#define _CRT_SECURE_NO_WARNINGS

#include<stdio.h>
#include<stdlib.h>
#include<string.h>

void ex1() {

	FILE* fptr;

	fptr = fopen("prbl1.txt", "r");
	if (fptr == NULL) {
		printf("Eroare la alocarea dinamica.");
		exit(0);
	}

	int m;
	printf("Introduceti lungimea sirului de cautare: ");
	scanf("%d", &m);

	char* sir_cautare = (char*)malloc((m + 1) * sizeof(char));
	if (sir_cautare == NULL) {
		printf("Eroare la deschiderea fisierului.");
		exit(1);
	}

	printf("Introduceti sirul de cautare: ");
	scanf("%s", sir_cautare);

	int n;
	printf("Introduceti lungimea sirului de inlocuire: ");
	scanf("%d", &n);

	char* sir_inlocuire = (char*)malloc((n + 1) * sizeof(char));
	if (sir_inlocuire == NULL) {
		printf("Eroare la alocarea dinamica.");
		exit(2);
	}

	printf("Introduceti sirul de inlocuire: ");
	scanf("%s", sir_inlocuire);

	if (strlen(sir_cautare) == strlen(sir_inlocuire)) {
		printf("Sirurile trebuie sa fie de lungime diferita!");
		exit(EXIT_FAILURE);
	}


	// prelucram sirul din fisier

	fseek(fptr, 0, 2);
	int lungime = ftell(fptr);
	rewind(fptr);

	char* sir_f = (char*)malloc((lungime + 2) * sizeof(char));
	if (sir_f == NULL) {
		printf("Eroare la alocarea dinamica.");
		exit(3);
	}

	// alocam suplimentar memorie pentru sirul nou (pentru a evita memory leak - ul
	char* sir_nou = (char*)malloc(n * lungime * sizeof(char));
	if (sir_nou == NULL) {
		printf("Eroare la alocarea dinamica.");
		exit(4);
	}

	sir_nou[0] = '\0';
	fgets(sir_f, lungime + 1, fptr);
	int i;
	char* p = strtok(sir_f, " ");

	while (p != NULL) {

		if (strcmp(p, sir_cautare) == 0) {
			strcat(sir_nou, sir_inlocuire);
			strcat(sir_nou, " ");
		}
		else {
			strcat(sir_nou, p);
			strcat(sir_nou, " ");
		}

		p = strtok(NULL, " ");
	}

	sir_nou[strlen(sir_nou) - 1] = '\0';
	
	fptr = NULL;
	fptr = fopen("prbl1.$$$", "w");

	if (fptr == NULL) {
		printf("Eroare la deschiderea fisierului.");
		exit(4);
	}

	fprintf(fptr, "%s", sir_nou);
	rename("prbl1.txt", "prbl1.BAK");


	fclose(fptr);
	fptr = NULL;
	free(sir_cautare);
	free(sir_inlocuire);
	free(sir_f);
	free(sir_nou);

}


void main() {

	ex1();


}






















/*
void main(int argc, char *argv[]) {

	char linie[200], * p;
	const char *sep = "\t \r \n";

	FILE* f;
	int nl = 0, nc = 0;

	if (argc < 2) {
		printf("Lipseste numele fisierului din comanda\n");
		return;
	}
	
	if ((f = fopen(argv[1], "r")) == NULL) {
		printf("fisier negasit \n");
		return;
	}

	while (fgets(linie, 200, f) != NULL) {
		nl++;
		p = linie;

		while ((p = strtok(p, sep)) != NULL) {
			++nc;
			p = p + strlen(p) + 1;
		}
	}

	printf("\n %d linii %d cuvinte", nl, nc);

	fclose(f);

}
*/


