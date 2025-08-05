
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <conio.h>


typedef struct {

	int numar_locuri;
	int puterea;
	char* marca;
	char* culoarea;
	int anul_fabricatiei;

}automob;

void aloca(automob** autos, int n)
{
	*autos = (automob*)malloc(n * sizeof(automob));

	if (*autos == NULL) {
		printf("Eroare la alocarea dinamica.");
		exit(0);
	}
}

void read_autos(const char* filename, automob** A, int *n)
{
	FILE* fptr;
	fptr = fopen(filename, "r");

	if (fptr == NULL) {
		printf("Eroare la deschiderea fisierului.");
		exit(0);
	}

	fscanf(fptr, "%d", n);

	int i;
	int lungime;
	
	fseek(fptr, 0, 2);
	lungime = ftell(fptr);
	rewind(fptr);

	char* marca = (char*)malloc(lungime * sizeof(char));
	char* culoarea = (char*)malloc(lungime * sizeof(char));


	if (marca == NULL) {
		printf("Eroare la alocarea dinamica.");
		exit(0);
	}
    
	if (culoarea == NULL) {
		printf("Eroare la alocarea dinamica.");
		exit(1);
	}
	
	marca[0] = '\0';
	culoarea[0] = '\0';
	fseek(fptr, 3, 0);
	
	
	for (i = 0; i < *n; i++) {

		fscanf(fptr, "%d %d %s %s %d", &(*A)[i].numar_locuri, &(*A)[i].puterea, marca, culoarea, &(*A)[i].anul_fabricatiei);
		
		(*A)[i].marca = (char*)malloc((strlen(marca) + 1) * sizeof(char));
		if ((*A)[i].marca == NULL) {
			printf("Eroare la alocarea dinamica.");
			exit(1);
		}

		(*A)[i].culoarea = (char*)malloc((strlen(culoarea) + 1) * sizeof(char));
		if ((*A)[i].culoarea == NULL) {
			printf("Eroare la alocarea dinamica.");
			exit(2);
		}

		strcpy((*A)[i].marca, marca);
		strcpy((*A)[i].culoarea, culoarea);
		
	}

	free(marca);
	marca = NULL;
	free(culoarea);
	culoarea = NULL;
	fclose(fptr);
}

void five_seats(automob* A, int n) {

	int i;

	printf("Automobilele cu 5 locuri au marca urmatoare: ");
	for (i = 0; i < n; i++) {
		if (A[i].numar_locuri == 5) {
			printf("%s ", A[i].marca);
		}
	}
	printf("\n");
}

void order_by_horsepower(automob** A, int n) {

	int i, j;
	int aux_nr_locuri;
	int aux_puterea;
	char* auxmarca;
	char* auxculoarea;
	int aux_anul_fabricatiei;

	auxmarca = NULL;
	auxculoarea = NULL;

	int lmarca = 0, lculoare = 0;

	for (i = 0; i < n; i++) {
		if (strlen((*A)[i].marca) > lmarca) {
			lmarca = strlen((*A)[i].marca);
		}
		if (strlen((*A)[i].culoarea) > lculoare) {
			lculoare = strlen((*A)[i].culoarea);
		}
	}

	// realocam memoria pentru a putea efectua interschimbarile (fara memory leak!!!)

	for (i = 0; i < n; i++) {
		char* temp = (char*)realloc((*A)[i].marca, lmarca + 1);
		if (temp) {
			(*A)[i].marca = temp;
		}
	}

	for (i = 0; i < n; i++) {
		char* temp = (char*)realloc((*A)[i].culoarea, lculoare + 1);
		if (temp) {
			(*A)[i].culoarea = temp;
		}
	}


	for (i = 0; i < n - 1; i++) {
		for (j = i + 1; j < n; j++) {
			if ((*A)[i].puterea < (*A)[j].puterea) {

				aux_puterea = (*A)[i].puterea;
				(*A)[i].puterea = (*A)[j].puterea;
				(*A)[j].puterea = aux_puterea;

				aux_nr_locuri = (*A)[i].numar_locuri;
				(*A)[i].numar_locuri = (*A)[j].numar_locuri;
				(*A)[j].numar_locuri = aux_nr_locuri;

				aux_anul_fabricatiei = (*A)[i].anul_fabricatiei;
				(*A)[i].anul_fabricatiei = (*A)[j].anul_fabricatiei;
				(*A)[j].anul_fabricatiei = aux_anul_fabricatiei;

				auxmarca = (char*)malloc(strlen(((*A)[i].marca) + 1) * sizeof(char));
				if (auxmarca == NULL) {
					printf("Eroare la alocarea dinamica.");
					exit(0);
				}

				strcpy(auxmarca, (*A)[i].marca);
				strcpy(((*A)[i].marca), (*A)[j].marca);
				strcpy((*A)[j].marca, auxmarca);

				auxmarca = NULL;

				auxculoarea = (char*)malloc(strlen(((*A)[i].culoarea) + 1) * sizeof(char));
				if (auxculoarea == NULL) {
					printf("Eroare la alocarea dinamica.");
					exit(0);
				}

				strcpy(auxculoarea, (*A)[i].culoarea);
				strcpy(((*A)[i].culoarea), (*A)[j].culoarea);
				strcpy((*A)[j].culoarea, auxculoarea);

				auxculoarea = NULL;

			}
		}
	}

	free(auxmarca);
	free(auxculoarea);

}

void print_autos(automob* A, int n)
{
	int i;

	printf("Lista automobilelor este: \n");
	for (i = 0; i < n; i++) {
		printf("%s %d %d %s %d\n", A[i].marca, A[i].numar_locuri, A[i].puterea, A[i].culoarea, A[i].anul_fabricatiei);
	}

}

void free_autos(automob* A, int n) {

	int i;

	for (i = 0; i < n; i++) {
		free(A[i].marca);
		free(A[i].culoarea);
	}
	
	free(A);
}

void main()
{
	int n = 5;
	automob* A;
	
	aloca(&A, n);
	read_autos("autos.in", &A, &n);
	five_seats(A, n);
	order_by_horsepower(&A, n);
 	print_autos(A, n);
	free_autos(A, n);

	printf("\nPress any key to continue...");
	_getch();

}




