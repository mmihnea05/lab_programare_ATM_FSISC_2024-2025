#define _CRT_SECURE_NO_WARNINGS


#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#include<string.h>

// EOF - end of file !!!
// file.txt / file_inward.txt / file1.txt - ex1

void ex1() {

	FILE* fptr;
	char ch;
	int contor = 0;

	fptr = fopen("file.txt", "r");

	if (fptr == NULL) {
		printf("Eroare la deschiderea fisierului");
		exit(1);
	}

	while ((ch = getc(fptr))!= EOF) {
		if (ch == '\n') {
			contor++;
		}
	}

	if (contor > 0) {
		contor++;
	}

	printf("Numarul de linii din fisier este: %d\n", contor);

	fclose(fptr);

	// getc(*ptr) - citeste caracter cu caracter din fisier

	FILE* ptr;
	FILE* ptrf2;
	int i = 0, j = 0, lungime = 0, n = 0;
	int antl = 0;
	char** mat = (char**)malloc(contor * sizeof(char*));
	ch = '\0';

	if (mat == NULL) {
		printf("Eroare la alocarea dinamica.");
		exit(2);
	}

	fptr = fopen("file.txt", "a+");

	while ((ch = getc(fptr)) != EOF) {
		if (ch == '\n') {
			antl = ftell(fptr);
			break;
		}
	}

	mat[n] = (char*)malloc(antl * sizeof(char));
	
	if (mat[n] == NULL) {
		free(mat);
		printf("Eroare la alocarea dinamica.");
		exit(4);
	}

	rewind(fptr);
	fgets(mat[n], antl, fptr);
	fseek(fptr, antl, 0);
	strtok(mat[n], "\n");
	n++;
	
	while ((ch = getc(fptr)) != EOF) {

		if (ch == '\n') {
			
			lungime = ftell(fptr) - antl;
			int var = antl;
			antl = ftell(fptr);
			fseek(fptr, var, 0);
			

			mat[n] = (char*)malloc((lungime + 1) * sizeof(char));
			if (mat[n] == NULL) {
				free(mat);
				printf("Eroare la alocarea dinamica.");
				exit(5);
			}

			fgets(mat[n], lungime + 1, fptr);
			strtok(mat[n], "\n");
			n++;

		}
		
	}

	    lungime = ftell(fptr) - antl;
	    int var = antl;
	    antl = ftell(fptr);
	    fseek(fptr, var, 0);
		mat[n] = (char*)malloc((lungime + 1) * sizeof(char));
		
		if (mat[n] == NULL) {
			free(mat);
			printf("Eroare la alocarea dinamica.");
			exit(5);
		}

		fgets(mat[n], lungime + 1, fptr);
		strtok(mat[n], "\n");
		n++;


	ptr = fopen("file_inward.txt", "w");

	if (ptr == NULL) {
		printf("Eroare la citirea fisierului.");
		exit(6);
	}
    
	for (i = n - 1; i >= 0; i--) {
		fprintf(ptr, "%s\n", mat[i]);
	}


	ptrf2 = fopen("file1.txt", "w");
	
	if (ptrf2 == NULL) {
		printf("Eroare la citirea fisierului.");
		exit(7);
	}

	for (i = 0; i < n; i++) {
		fprintf(ptrf2,"%s\n%d\n", mat[i], strlen(mat[i]));
	}

	for (i = 0; i < n; i++) {
		free(mat[i]);
	}

	free(mat);

	fclose(fptr);

}

void ex2() {

	FILE* ptr;
	int n = 0, m = 0, i = 0;
	char ch;

	printf("Introduceti dimensiunea cuvantului: ");
	scanf("%d", &n);

	char* cuvant = (char*)malloc((n + 1) * sizeof(char));

	if (cuvant == NULL) {
		printf("Eroare la alocarea dinamica.");
		exit(1);
	}

	printf("Introduceti dimensiunea numelui fisierului: ");
	scanf("%d", &n);

	char* nume_fisier = (char*)malloc((n + 1) * sizeof(char));

	if (nume_fisier == NULL) {
		free(cuvant);
		printf("Eroare la alocarea dinamica.");
		exit(2);
	}

	printf("Introduceti cuvantul: ");
	scanf("%s", cuvant);

	printf("Introduceti numele fisierului: ");
	scanf("%s", nume_fisier);

	ptr = fopen(nume_fisier, "r");

	if (ptr == NULL) {
		free(cuvant);
		free(nume_fisier);
		printf("Eroare la deschiderea fisierului.");
		exit(3);
	}

	n = 0;

	while ((ch = getc(ptr)) != EOF) {
		n++;
	}

	rewind(ptr);

	while ((ch = getc(ptr)) != EOF) {
		if (ch == '\n' || ch == ' ') {
			m++;
		}
	}
	m++;

	rewind(ptr);

	char* cuv = (char*)malloc(n * sizeof(char));
	
	if (cuv == NULL) {
		free(cuvant);
		free(nume_fisier);
		printf("Eroare la alocarea dinamica.");
		exit(4);
	}

	char** mat = (char**)malloc((m + 1) * sizeof(char *));

	if (mat == NULL) {
		free(cuvant);
		free(nume_fisier);
		free(cuv);
		printf("Eroare la alocarea dinamica.");
		exit(5);
	}

	
	while (fscanf(ptr, "%s", cuv) != EOF) {
     
		mat[i] = (char*)malloc((strlen(cuv) + 1) * sizeof(char));
		
		if (mat[i] == NULL) {
			printf("Eroare la alocarea dinamica.");
			exit(6);
		}

		if (strcmp(cuv, cuvant)) {
			strcpy(mat[i], cuv);
			i++;
		}

	}
	
	m = i;
	
		fclose(ptr);

		ptr = fopen(nume_fisier, "w+");

		if (ptr == NULL) {
			free(cuvant);
			free(cuv);
			free(nume_fisier);
			for (i = 0; i < m; i++) {
				free(mat[i]);
			}
			free(mat);
			printf("Eroare la deschiderea fisierului.");
			exit(7);
		}

		for (i = 0; i < m; i++) {
			fprintf(ptr, "%s ", mat[i]);
		}
	
	fclose(ptr);
	
	
	for (i = 0; i < m; i++) {
		free(mat[i]);
   }
	free(mat);
	free(cuv);
	free(cuvant);
	free(nume_fisier);
	
}

void ex3() {

	int n, numar;
	int dim;

	printf("Introduceti lungimea sirului: ");
	scanf("%d", &dim);

	char* nume_fisier = (char*)malloc((dim + 1) * sizeof(char));

	if (nume_fisier == NULL) {
		printf("Eroare la citirea fisierului.");
		exit(1);
	}
	printf("Introduceti numele fisierului: ");
	scanf("%s", nume_fisier);

	FILE* fptr;
	fptr = fopen(nume_fisier, "wb");

	printf("Introduceti numarul n: ");
	scanf("%d", &n);

	srand(time(NULL));

	while (n) {

		numar = rand();
		printf("%d\n", numar);
		fwrite(&numar, sizeof(int), 1, fptr);
		n--;
	}


	fclose(fptr);
	free(nume_fisier);
}

void ex4() {

	FILE* fptr;
	fptr = fopen("in.txt", "r");

	if (fptr == NULL) {
		printf("Eroare la deschiderea fisierului.");
		exit(1);
	}

    int ch = 0;
	int nr_linii = 0;

// + determinam numarul de linii de cuvinte
// + determinam lungimea maxima a unei linii de cuvinte

	int l = 0, lmax = 0;
	
	while ((ch = getc(fptr)) != EOF) {
		printf("%c", ch);
		l++;
		if (ch == '\n') {
			nr_linii++;
			if (l > lmax) {
				lmax = l;
			}
			l = 0;
		}

	}

	if (l > lmax) {
		lmax = l;
	}

	lmax ++;
	nr_linii++;

	fclose(fptr);

	fptr = fopen("in.txt", "r");
	char*** cuv = (char***)malloc((nr_linii + 1) * sizeof(char **));
	int i, j = 0, c = 0;

	if (cuv == NULL) {
		printf("Eroare la alocarea dinamica.");
		exit(2);
	}
	
	for (i = 0; i < nr_linii; i++) {
		
		cuv[i] = (char**)calloc(lmax * nr_linii, sizeof(char*));
		if (cuv[i] == NULL) {
			printf("Eroare la alocarea dinamica.");
			free(cuv);
			exit(3);
		}

	}

	char* propozitie = (char*)malloc((lmax + 1) * sizeof(char));

	if (propozitie == NULL) {
		printf("Eroare la alocarea dinamica.");
		for (i = 0; i < lmax; i++) {
			free(cuv[i]);
		}
		free(cuv);
		exit(4);
	}
	
	i = 0, j = 0;
	l = 0;
	int nr_cuv = 0;

	while (c < nr_linii) {
		
		fgets(propozitie, lmax, fptr);
		char* p = strtok(propozitie, " ");

		while (p != NULL) {

			l++;

			cuv[i][j] = (char*)calloc(strlen(p) + 1, sizeof(char));
			if (cuv[i][j] == NULL) {
				free(propozitie);
				for (i = 0; i < lmax; i++) {
					free(cuv[i]);
				}
				free(cuv);
				printf("Eroare la alocarea dinamica.");
				exit(5);
			}
			strcpy(cuv[i][j], p);
			j++;
			p = strtok(NULL, " ");
		}
		
		if (l > nr_cuv) {
			nr_cuv = l;
		}

		l = 0;
		i++;
		j = 0;
		c++;
		propozitie[0] = '\0';
	}
	

	printf("\n\n");
	printf("Primul si ultimul cuvant de pe fiecare linie a fisierului este: \n");

	for (i = 0; i < nr_linii; i++) {
		
		// afisam primul cuv de pe linia i
		printf("%s ", cuv[i][0]);
		
		//afisam ultimul cuv de pe linia i
		for (j = nr_cuv - 1; j >=0 ; j--) {
			if (cuv[i][j] != NULL) {
				printf("%s", cuv[i][j]);
				break;
			}
		}
	}

	// dezalocari
	
	for (i = 0; i < lmax * nr_linii; i++) {
		if (cuv[i][j]) {
			for (j = 0; j < strlen(cuv[i][j]); j++) {
					free(cuv[i][j]);
			}
		}
		free(cuv[i]);
	}
	free(cuv);

	free(propozitie);
	
	fclose(fptr);
	
}

void main() {

	//ex1();
	//ex2();
	//ex3();
	ex4();
}