#define _CRT_SECURE_NO_WARNINGS

#include<stdio.h>
#include<stdlib.h>
#include<string.h>

void citeste_fisier(FILE* fptr, char ***sir, int lungime, int nr_linii);
void scrie_fisier(FILE* fptr, char** sir, int nr_linii);
void inlocuire_sir(char*** sir, int nr_linii, char* sir1, char* sir2, int lungime);
void numar_linii(FILE* fptr);
void numar_cuvinte(FILE* fptr);
int get_lines_from_file(FILE* fptr);
int get_max_string_from_file(FILE* fptr);
void rime_imperecheate(char** sir, int nr_linii);
void rime_imbratisate(char** sir, int nr_linii);
void read_key(char** cheie, int lungime_cheie, FILE* fptr);
void print_crypted_text(FILE* fptr, char **mat, char* cheie, int lungime_cheie, int lmax);

int main(int argc, char **argv) {

	char *nume_fisier = _strdup(argv[2]);
	char *functie = _strdup(argv[1]);
	
	int i;
	
	if (argc < 4) {
		printf("Eroare, numarul de parametri trebuie sa fie minim 3.");
		exit(0);
	}

	if (strcmp(functie, "cp") && strcmp(functie, "rp") && strcmp(functie, "stats") && strcmp(functie, "rimes")) {
		printf("Eroare la parametrul utilitar.");
		exit(0);
	}
	
	if (strcmp(functie, "cp") == 0) {

		FILE* fptr;
		fptr = fopen(nume_fisier, "r");
		if (fptr == NULL) {
			printf("Eroare la deschiderea fisierului.");
			exit(0);
		}

		fseek(fptr, 0, SEEK_END);
		int lungime = ftell(fptr);
		rewind(fptr);

		int nr_linii = 0;
		char ch;

		while ((ch = getc(fptr)) != EOF) {
			if (ch == '\n') {
				nr_linii++;
			}
		}
		rewind(fptr);

		char** sir = (char**)malloc(nr_linii * sizeof(char*));
		if (sir == NULL) {
			printf("Eroare la alocarea dinamica.");
			exit(0);
		}

		for (i = 0; i < nr_linii; i++) {
			sir[i] = (char*)malloc(lungime * sizeof(char));
			if (sir[i] == NULL) {
				printf("Eroare la alocarea dinamica.");
				exit(0);
			}
		}


		citeste_fisier(fptr, &sir, lungime, nr_linii);

		for (i = 3; i < argc; i++) {
			fptr = fopen(argv[i], "r");
			if (fptr == NULL) {
				printf("Eroare la deschiderea fisierului %s.\n", argv[i]);
			}
			else {
				fclose(fptr);
				fptr = fopen(argv[i], "w");
				scrie_fisier(fptr, sir, nr_linii);
			}

		}

		#pragma region dezalocari
		for (i = 0; i < nr_linii; i++) {
			free(sir[i]);
		}
		free(sir);
#pragma endregion

	}
	else if (strcmp(functie, "rp") == 0) {
		
		if (argc != 6) {
			printf("Eroare la parametri.");
			exit(0);
		}
		

		FILE* fptr;
		fptr = fopen(argv[2], "r");

		char *sir1 = _strdup(argv[4]);
		char *sir2 = _strdup(argv[5]);
		
		char ch;
		int nr_linii = 0;
		int lungime = 0;

		while ((ch = getc(fptr)) != EOF) {
			if (ch == '\n') {
				nr_linii++;
			}
		}
		rewind(fptr);

		fseek(fptr, 0, 2);
		lungime = ftell(fptr);
		rewind(fptr);

		char** sir = (char**)malloc(nr_linii * sizeof(char*));
		if (sir == NULL) {
			printf("Eroare la alocarea dinamica.");
			exit(0);
		}

		for (i = 0; i < nr_linii; i++) {
			sir[i] = (char*)malloc(lungime * sizeof(char));
			if (sir[i] == NULL) {
				printf("Eroare la alocarea dinamica.");
				exit(0);
			}
		}

		citeste_fisier(fptr, &sir, lungime, nr_linii);
		inlocuire_sir(&sir, nr_linii, sir1, sir2, lungime);
		fptr = fopen(argv[3], "r");
		if (fptr == NULL) {
			printf("Eroare la deschiderea fisierului.");
			exit(0);
		}
		fclose(fptr);
		fptr = fopen(argv[3], "w");
		scrie_fisier(fptr, sir, nr_linii);
		#pragma region dezalocari
		for (i = 0; i < nr_linii; i++) {
			free(sir[i]);
		}
		free(sir);
		free(sir1);
		free(sir2);
#pragma endregion
	}
	else if (strcmp(functie, "stats") == 0) {

		if (strcmp(argv[2], "-l") == 0) {

			FILE* fptr;
			fptr = fopen(argv[3], "r");
			if (fptr == NULL) {
				printf("Eroare la deschiderea fisierului.");
				exit(0);
			}

			numar_linii(fptr);
			

		}
		else if (strcmp(argv[2], "-c") == 0) {

			FILE* fptr = fopen(argv[3], "r");
			if (fptr == NULL) {
				printf("Eroare la deschiderea fisierului.");
				exit(0);
			}
			numar_cuvinte(fptr);
		}
		else if (strcmp(argv[2] + strlen(argv[2]) - 4, ".txt") == 0 && strcmp(argv[3] + strlen(argv[3]) - 4, ".bin") == 0) {
			
			int lungime_cheie = 0;
			int lmax = 0;
			char* cheie;

			FILE* fptr = fopen(argv[2], "r");
			if (fptr == NULL) {
				printf("Eroare la deschiderea fisierului.");
				exit(0);
			}
			
			lungime_cheie = get_lines_from_file(fptr);

			cheie = (char*)malloc(lungime_cheie * sizeof(char));
			if (cheie == NULL) {
				printf("Eroare la alocarea dinamica.");
				exit(0);
			}

			fptr = fopen(argv[2], "r");
			read_key(&cheie, lungime_cheie, fptr);

			fptr = fopen(argv[2], "r");
			lmax = get_max_string_from_file(fptr);

			char** mat = (char**)malloc(lungime_cheie * sizeof(char*));
			if (mat == NULL) {
				printf("Eroare la alocarea dinamica.");
				exit(0);
			}

			for (i = 0; i < lungime_cheie; i++) {
				mat[i] = (char*)malloc((lmax + 2) * sizeof(char));
			}
			
			fptr = fopen(argv[2], "r");
			citeste_fisier(fptr, &mat, lmax + 2, lungime_cheie);


			fptr = fopen(argv[3], "wb");
			if (fptr == NULL) {
				printf("Eroare la deschiderea fisierului.");
				exit(0);
			}
			print_crypted_text(fptr, mat, cheie, lungime_cheie, lmax);

			#pragma region dezalocari
			free(cheie);
			for (i = 0; i < lungime_cheie; i++) {
				free(mat[i]);
			}
			free(mat);
#pragma endregion

		}
		else {
			printf("Eroare la parametri.");
			exit(0);
		}

	} 
	else if (strcmp(functie, "rimes") == 0) {

		if (strcmp(argv[3], "imperecheata") == 0) {

			FILE* fptr;
			int nr_linii = 0;
			int lmax = 0;
			int i;

			fptr = fopen(argv[2], "r");
			if (fptr == NULL) {
				printf("Eroare la deschiderea fisierului.");
				exit(0);
			}

			nr_linii = get_lines_from_file(fptr);

			fptr = fopen(argv[2], "r");

			if (fptr == NULL) {
				printf("Eroare la deschiderea fisierului.");
				exit(0);
			}

			lmax = get_max_string_from_file(fptr);

			char** mat = (char**)malloc(nr_linii * sizeof(char*));
			if (mat == NULL) {
				printf("Eroare la alocarea dinamica.");
				exit(0);
			}

			for (i = 0; i < nr_linii; i++) {
				mat[i] = (char*)malloc((lmax + 2) * sizeof(char));
				if (mat[i] == NULL) {
					printf("Eroare la alocarea dinamica.");
					exit(0);
				}
			}

			fptr = fopen(argv[2], "r");
			if (fptr == NULL) {
				printf("Eroare la deschiderea fisierului.");
				exit(0);
			}

			citeste_fisier(fptr, &mat, lmax + 2, nr_linii);
			rime_imperecheate(mat, nr_linii);


		#pragma region dezalocari
			for (i = 0; i < nr_linii; i++) {
				free(mat[i]);
			}
			free(mat);
#pragma endregion


		}
		else if (strcmp(argv[3], "imbratisata") == 0) {
			FILE* fptr;
			int nr_linii = 0;
			int lmax = 0;
			int i;

			fptr = fopen(argv[2], "r");
			if (fptr == NULL) {
				printf("Eroare la deschiderea fisierului.");
				exit(0);
			}

			nr_linii = get_lines_from_file(fptr);

			fptr = fopen(argv[2], "r");

			if (fptr == NULL) {
				printf("Eroare la deschiderea fisierului.");
				exit(0);
			}

			lmax = get_max_string_from_file(fptr);

			char** mat = (char**)malloc(nr_linii * sizeof(char*));
			if (mat == NULL) {
				printf("Eroare la alocarea dinamica.");
				exit(0);
			}

			for (i = 0; i < nr_linii; i++) {
				mat[i] = (char*)malloc((lmax + 2) * sizeof(char));
				if (mat[i] == NULL) {
					printf("Eroare la alocarea dinamica.");
					exit(0);
				}
			}

			fptr = fopen(argv[2], "r");
			if (fptr == NULL) {
				printf("Eroare la deschiderea fisierului.");
				exit(0);
			}

			citeste_fisier(fptr, &mat, lmax + 2, nr_linii);
			rime_imbratisate(mat, nr_linii);

			#pragma region dezalocari
			for (i = 0; i < nr_linii; i++) {
				free(mat[i]);
			}
			free(mat);
#pragma endregion

		}
		
		else {
			printf("Eroare la parametri.");
			exit(0);
		}
		
	}

	free(nume_fisier);
	free(functie);
	
	return 0;
}

void citeste_fisier(FILE* fptr, char ***sir, int lungime, int nr_linii) {

	int i;
	for(i = 0; i < nr_linii; i ++){
		fgets((*sir)[i], lungime, fptr);
		(*sir)[i][strlen((*sir)[i]) - 1] = '\0';
	}

	fclose(fptr);

}

void scrie_fisier(FILE* fptr, char** sir, int nr_linii) {

	int i;
	for (i = 0; i < nr_linii; i++) {
		fprintf(fptr, "%s\n", sir[i]);
	}

	fclose(fptr);

}

void inlocuire_sir(char*** sir, int nr_linii, char *sir1, char *sir2, int lungime) {

	int i, j = 0, k = 0;
	int cont = 0;
	int l;

	char* aux;
	aux = (char*)malloc(lungime * strlen(sir2) * sizeof(char));

	for (i = 0; i < nr_linii; i++) {
		char* temp = (char*)realloc((*sir)[i], strlen((*sir)[i]) * strlen(sir2) * sizeof(char));
		if (temp) {
			(*sir)[i] = temp;
		}

		while (j < strlen((*sir)[i])) {
			if ((*sir)[i][j] == sir1[k]) {
				cont = j;
				while ((*sir)[i][cont] == sir1[k] && k < strlen(sir1)) {
					k++;
					cont++;
				}
				if (k == strlen(sir1)) {
					cont = cont - k;
					
					if (aux == NULL) {
						printf("Eroare la alocarea dinamica.");
						exit(0);
					}

					aux[0] = '\0';
					for (l = 0; l < cont; l++) {
						aux[l] = (*sir)[i][l];
					}
					aux[l] = '\0';
					strcat(aux, sir2);
					strcat(aux, (*sir)[i] + cont + strlen(sir1));
					(*sir)[i][0] = '\0';
					strcpy((*sir)[i], aux);
					aux[0] = '\0';
					j = j + strlen(sir2) - 1;
				}
				k = 0;
			}
			j++;
		}
		j = 0;
		k = 0;
	}
	free(aux);
}

void numar_linii(FILE* fptr) {

	int nr_linii = 0;
	char ch;

	while ((ch = getc(fptr)) != EOF) {
		if (ch == '\n') {
			nr_linii = nr_linii + 1;
		}
	}

	printf("Numarul de linii al fisierului este: %d\n", nr_linii);
	fclose(fptr);
}

void numar_cuvinte(FILE* fptr) {

	int i;
	char ch;
	int l = 0, lmax = 0;
	int nr_linii = 0;

	while ((ch = getc(fptr)) != EOF) {
		l++;
		if (ch == '\n') {
			nr_linii++;
			if (l > lmax) {
				lmax = l;
			}
			l = 0;
		}
	}
	rewind(fptr);
	printf("%d %d\n", nr_linii, lmax);

	char** sir = (char**)malloc(nr_linii * sizeof(char*));
	if (sir == NULL) {
		printf("Eroare la alocaea dinamica.");
		exit(0);
	}

	for (i = 0; i < nr_linii; i++) {
		sir[i] = (char*)malloc(lmax * sizeof(char));
	}

	int nr_cuvinte = 0;
	
	for (i = 0; i < nr_linii; i++) {
		fgets(sir[i], lmax + 3, fptr);
		sir[i][strlen(sir[i]) - 1] = '\0';
	}

	for (i = 0; i < nr_linii; i++) {
		char* p = strtok(sir[i], " .!?,");
		while (p != NULL) {
			nr_cuvinte++;
			p = strtok(NULL, " .!?,");
		}
	}

	printf("Numarul de cuvinte din fisier este : %d\n", nr_cuvinte);

#pragma region dezalocari
	for (i = 0; i < nr_linii; i++) {
		free(sir[i]);
	}
	free(sir);
#pragma endregion

}

int get_lines_from_file(FILE* fptr) {

	char ch;
	int nr_linii = 0;

	while ((ch = getc(fptr)) != EOF) {
		if (ch == '\n') {
			nr_linii++;
		}
	}


	fclose(fptr);
	return nr_linii;
}

int get_max_string_from_file(FILE* fptr) {

	char ch;
	int l = 0, lmax = 0;

	while ((ch = getc(fptr)) != EOF) {
		l++;
		if (ch == '\n') {
			if (l > lmax) {
				lmax = l;
			}
			l = 0;
		}
	}


	fclose(fptr);
	return lmax;
}

void rime_imperecheate(char** sir, int nr_linii) {

	int i;

	printf("Rimele imperecheate sunt: \n");
	for (i = 0; i < nr_linii - 1; i+=2) {
		if (strcmp(sir[i] + strlen(sir[i]) - 3, sir[i + 1] + strlen(sir[i + 1]) - 3) == 0) {
			printf("%s\n%s", sir[i], sir[i + 1]);
		}
	}

}

void rime_imbratisate(char** sir, int nr_linii) {

	int i = 0, j = nr_linii - 1;

	printf("Rimele imbratisate sunt: \n");
		while (i < nr_linii / 2 & j >= nr_linii / 2) {
			if (strcmp(sir[i] + strlen(sir[i]) - 3, sir[j] + strlen(sir[j]) - 3) == 0) {
				printf("%s\n%s\n", sir[i], sir[j]);
			}
			j--;
			i++;
		}
	

}

void read_key(char** cheie, int lungime_cheie, FILE* fptr) {

	char ch;
	int index = 0;

	ch = getc(fptr);
	(*cheie)[index] = ch;
	index++;
	while ((ch = getc(fptr)) != EOF) {
		if (ch == '\n') {
			ch = getc(fptr);
			(*cheie)[index] = ch;
			index++;
		}
	}
	(*cheie)[index] = '\0';

	fclose(fptr);
}

void print_crypted_text(FILE* fptr, char **mat, char *cheie, int lungime_cheie, int lmax) {
	
	int i, j;
	char *octet_criptat;
	int nr_octeti = 0;

	octet_criptat = (char*)malloc(lungime_cheie * lmax * sizeof(char*));
	if (octet_criptat == NULL) {
		printf("Eroare la alocarea dinamica.");
		exit(0);
	}


	for (i = 0; i < lungime_cheie; i++) {
		for (j = 0; j < strlen(mat[i]); j++) {
			octet_criptat[nr_octeti] = mat[i][j] ^ cheie[nr_octeti % lungime_cheie];
			nr_octeti++;
		}
	}

	fwrite(octet_criptat, 1, nr_octeti, fptr);

	free(octet_criptat);
	fclose(fptr);
}
