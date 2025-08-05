#define _CRT_SECURE_NO_WARNINGS

#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include"structs.h"


// functii cerinta I

void citire_fisier(FILE* fptr, char*** prop, int nr_linii, int lmax);
void prelucrare_mat(char*** prop, int nr_linii, char* sir_inlocuit, char* sir_de_inlocuit);
void scrie_fisier(FILE* fptr, char** prop, int nr_linii);
void count_sentence(int nr_linii, int lmax, char** mat);

// functie cerinta II

void count_words(FILE* fptr, int nr_cuvinte, int lmax, char *temp);


int main(int argc, char **argv) {

	// Cerinta 1 : Inlocuire
/*
	char* nume_comanda = _strdup(argv[1]);
	if (nume_comanda == NULL) {
		printf("Eroare la alocarea dinamica.");
		exit(0);
	}

	char* sir_inlocuit = _strdup(argv[3]);
	if (sir_inlocuit == NULL) {
		printf("Eroare la alocarea dinamica.");
		exit(1);
	}

	char* sir_de_inlocuit = _strdup(argv[5]);
	if (sir_de_inlocuit == NULL) {
		printf("Eroare la alocarea dinamica.");
		exit(2);
	}

	char* nume_fisier = _strdup(argv[7]);
	if (nume_fisier == NULL) {
		printf("Eroare la alocarea dinamica.");
		exit(3);
	}

	if (strcmp(nume_comanda, "replace") == 0) {
		
		FILE* fptr = fopen(nume_fisier, "r");
		if (fptr == NULL) {
			printf("Eroare la deschiderea fisierului.");
			exit(4);
		}

		char ch;
		int nr_linii = 0;
		int l = 0, lmax = 0;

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
		
		char** prop = NULL;
		citire_fisier(fptr, &prop, nr_linii, lmax);
		prelucrare_mat(&prop, nr_linii, sir_inlocuit, sir_de_inlocuit);
		scrie_fisier(fptr, prop, nr_linii);
		for (int i = 0; i < nr_linii; i++) {
			free(prop[i]);
		}
		free(prop);
	}

	free(nume_comanda);
	free(sir_inlocuit);
	free(sir_de_inlocuit);
	free(nume_fisier);
	
	*/

	// Cerinta 2 : Count

	char* nume_comanda = _strdup(argv[1]);
	if (nume_comanda == NULL) {
		printf("Eroare la alocarea dinamica.");
		exit(0);
	}

	char* arg = _strdup(argv[2]);
	if (arg == NULL) {
		printf("Eroare la alocarea dinamica.");
		exit(1);
	}

	char* nume_fisier = _strdup(argv[4]);
	if (nume_fisier == NULL) {
		printf("Eroare la alocarea dinamica.");
		exit(2);
	}



	if (strcmp(nume_comanda, "count") == 0) {

		FILE* fptr = fopen(nume_fisier, "r");
		if (fptr == NULL) {
			printf("Eroare la alocarea dinamica.");
			exit(3);
		}

		if (strcmp(arg, "word") == 0) {

			char ch;
			int nr_linii = 0;
			int l = 0, lmax = 0;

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

			char* cuv = (char*)malloc((lmax + 1) * sizeof(char));
			if (cuv == NULL) {
				printf("Eroare la alocarea dinamica.");
				exit(0);
			}

			cuv[0] = '\0';

			int nr_cuvinte = 0;
			while (fscanf(fptr, "%s", cuv) != EOF) {
				nr_cuvinte++;
			}
			rewind(fptr);

			count_words(fptr, nr_cuvinte, lmax, cuv);
			free(cuv);
		}


		if (strcmp(arg, "sentence") == 0) {

			char ch;
			int nr_linii = 0;
			int l = 0, lmax = 0;
			int i;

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
			nr_linii++;
			rewind(fptr);

			char** mat = (char**)malloc((nr_linii) * sizeof(char*));
			if (mat == NULL) {
				printf("Eroare la alocarea dinamica.");
				exit(4);
			}

			for (i = 0; i < nr_linii; i++) {
				mat[i] = (char*)malloc((lmax + 1) * sizeof(char));
				if (mat[i] == NULL) {
					printf("Eroare la alocarea dinamica.");
					exit(5);
				}
				fgets(mat[i], lmax + 1, fptr);
				mat[i][strlen(mat[i]) - 1] = '\0';
			}
			rewind(fptr);
			count_sentence(nr_linii, lmax, mat);

			for (i = 0; i < nr_linii - 1; i++) {
				free(mat[i]);
			}
			free(mat);
		}


	}
	

	
	return 0;
}




void citire_fisier(FILE* fptr, char*** prop, int nr_linii, int lmax) {

	char** mat = (char**)malloc((nr_linii + 1) * sizeof(char*));
	int i;
	if (mat == NULL) {
		printf("Eroare la alocarea dinamica.");
		exit(0);
	}

	for (i = 0; i < nr_linii; i++) {
		mat[i] = (char*)malloc((lmax + 2) * sizeof(char));
		if (mat[i] == NULL) {
			printf("Eroare la alocarea dinamica.");
			exit(1);
		}
	}

	for (i = 0; i < nr_linii; i++) {
		fgets(mat[i], lmax + 2, fptr);
		mat[i][strlen(mat[i]) - 1] = '\0';
	}


	*prop = mat;
	fclose(fptr);
}

void prelucrare_mat(char*** prop, int nr_linii, char* sir_inlocuit, char* sir_de_inlocuit) {

	char** mat = NULL;
	int i, j;
	int lungime_inlocuit = strlen(sir_de_inlocuit);
	mat = *prop;
	
	if (lungime_inlocuit > strlen(sir_inlocuit)) {
		for (i = 0; i < nr_linii; i++) {
			char* temp = (char*)realloc(mat[i], strlen(mat[i]) * lungime_inlocuit * 2);
			if (temp) {
				mat[i] = temp;
			}
		}
	}

	for (i = 0; i < nr_linii; i++) {
		
		char* p = strstr(mat[i], sir_inlocuit);

		while (p != NULL) {
			
			if (lungime_inlocuit <= strlen(sir_inlocuit)) {

				for (j = 0; j < lungime_inlocuit; j++) {
					p[j] = sir_de_inlocuit[j];
				}

				int aux = j;
				int k = aux;
				for (j = aux; k < strlen(sir_inlocuit);k ++) {
					strcpy(p + j, p + j + 1);
				}


			}
     		else {

				char* temp = (char*)malloc((strlen(p) + lungime_inlocuit + 1) * sizeof(char));
				if (temp == NULL) {
					printf("Eroare la alocarea dinamica.");
					exit(1);
				}

				strcpy(temp, p);
//            
				int l = lungime_inlocuit - strlen(sir_inlocuit);
				for (j = strlen(temp) + l; j >= strlen(sir_inlocuit); j--) {
					temp[j] = temp[j - l];
				}
				//
				for (j = 0; j < lungime_inlocuit; j++) {
					temp[j] = sir_de_inlocuit[j];
				}

				strcpy(p, temp);
				free(temp);
		    }


			p = strstr(p + 1, sir_inlocuit);
		}


	}

	*prop = mat;
}

void scrie_fisier(FILE* fptr, char** prop, int nr_linii) {

	int i;

	fptr = fopen("file1.txt", "w");
	if (fptr == NULL) {
		printf("Eroare la alocarea dinamica.");
		exit(0);
	}

	for (i = 0; i < nr_linii; i++) {
		fprintf(fptr, "%s\n", prop[i]);
	}

	fclose(fptr);
}

void count_sentence(int nr_linii, int lmax, char **mat) {

	count* sentence;
	int i, j, n = 0;

	sentence = (count*)malloc((nr_linii + 1) * sizeof(count));
	if (sentence == NULL) {
		printf("Eroare la alocarea dinamica.");
		exit(0);
	}

	for (i = 0; i < nr_linii; i++) {
		sentence[i].propozitie = (char*)malloc((lmax + 1) * sizeof(char));
		if (sentence[i].propozitie == NULL) {
			printf("Eroare la alocarea dinamica.");
			exit(1);
		}
	}


	for (i = 0; i < nr_linii; i++) {
		sentence[i].count = 0;
	}

	for (i = 0; i < nr_linii - 1; i++) {
		for (j = i + 1; j < nr_linii; j++) {
			if (strcmp(mat[i], mat[j]) > 0) {
				char* temp = (char*)malloc((lmax + 1) * sizeof(char));
				if (temp == NULL) {
					printf("Eroare la alocarea dinamica.");
					exit(2);
				}
				strcpy(temp, mat[i]);
				strcpy(mat[i], mat[j]);
				strcpy(mat[j], temp);
				free(temp);

			}
		}
	}

	strcpy(sentence[0].propozitie, mat[0]);
	n = 0;

	for (i = 1; i < nr_linii; i++) {
		if (strcmp(sentence[n].propozitie, mat[i])) {
			n++;
			strcpy(sentence[n].propozitie, mat[i]);
		}
	}
	
	for (i = 0; i < n; i++) {
		for (j = 0; j < nr_linii; j++) {
			if (strcmp(sentence[i].propozitie, mat[j]) == 0) {
				sentence[i].count++;
			}
		}
	}

	for (i = 0; i < n; i++) {
		printf("Nr_aparitii: %d  Propozitie: %s\n", sentence[i].count, sentence[i].propozitie);
		free(sentence[i].propozitie);
	}

	free(sentence);

}



void count_words(FILE* fptr, int nr_cuvinte, int lmax, char *temp) {

	count_word *words_temp;
	count_word* words;
	int i, j;

	words = (count_word*)malloc((nr_cuvinte + 1) * sizeof(count_word));
	if (words == NULL) {
		printf("Eroare la alocarea dinamica.");
		exit(0);
	}
	words_temp = (count_word*)malloc((nr_cuvinte + 1) * sizeof(count_word));
	if (words_temp == NULL) {
		printf("Eroare la alocarea dinamica.");
		exit(1);
	}

	for (i = 0; i < nr_cuvinte; i++) {

		words[i].cuvant = (char*)malloc((lmax + 1) * sizeof(char));
		words_temp[i].cuvant = (char*)malloc((lmax + 1) * sizeof(char));

		fscanf(fptr, "%s", words_temp[i].cuvant);

		if (words[i].cuvant == NULL) {
			printf("Eroare la alocarea dinamica.");
			exit(2);
		}

		if (words_temp[i].cuvant == NULL) {
			printf("Eroare la alocarea dinamica.");
			exit(3);
		}

	}

	fclose(fptr);

	for (i = 0; i < nr_cuvinte - 1; i++) {
		for (j = i + 1; j < nr_cuvinte; j++) {
			if (strcmp(words_temp[i].cuvant, words_temp[j].cuvant) > 0) {
				strcpy(temp, words_temp[i].cuvant);
				strcpy(words_temp[i].cuvant, words_temp[j].cuvant);
				strcpy(words_temp[j].cuvant, temp);
			}
		}
	}

	int n = 0;
	strcpy(words[0].cuvant, words_temp[0].cuvant);

	for (i = 0; i < nr_cuvinte; i++) {
		if (strcmp(words[n].cuvant, words_temp[i].cuvant)) {
			n++;
			strcpy(words[n].cuvant, words_temp[i].cuvant);
		}
	}

	for (i = 0; i < nr_cuvinte; i++) {
		words[i].count = 0;
	}

	for (i = 0; i <= n; i++) {
		for (j = 0; j < nr_cuvinte; j++) {
			if (strcmp(words[i].cuvant, words_temp[j].cuvant) == 0) {
				words[i].count++;
			}
		}
	}

	for (i = 0; i <= n; i++) {
		printf("Nr_aparitii: %d  Cuvant: %s\n", words[i].count, words[i].cuvant);
	}

	for (i = 0; i < nr_cuvinte; i++) {
		free(words[i].cuvant);
		free(words_temp[i].cuvant);
	}

	free(words_temp);
	free(words);
}
