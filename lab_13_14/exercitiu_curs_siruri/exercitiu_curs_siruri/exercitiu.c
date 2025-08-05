#define _CRT_SECURE_NO_WARNINGS

// afisam cuvintele unei fraze cu ajutorul unei matrice alocata dinamic
// matrice de cuvinte alocata dinamic

#include<stdio.h>
#include<string.h>
#include<stdlib.h>

char** split(char* sir, char* delim, int* n) {

	char** propsaucuv = (char**)malloc(sizeof(char*));
	*n = 0;
	int i;
	char* p;

	if (propsaucuv == NULL) {
		printf("Eroare la alocarea dinamica.");
		exit(1);
	}

	p = strtok(sir, delim);

	while (p) {
		
		propsaucuv = (char**)realloc(propsaucuv, (*n + 1) * sizeof(char*));

		if (propsaucuv == NULL) {
			printf("Eroare la alocarea dinamica.\n");
			exit(1);
		}
		propsaucuv[*n] = (char*)malloc((strlen(p) + 1) * sizeof(char));

		if (propsaucuv[*n] == NULL) {
			printf("Eroare la alocarea dinamica.");
			exit(1);
		}

		strcpy(propsaucuv[*n], p);
		*n = *n + 1;
		

		p = strtok(NULL, delim);
	}

	return propsaucuv;
}

void main() {

	char fraza[200] = "Am dat partial. A fost foarte bine!";
	int nr_propozitii = 0, i, j;
	char** propozitii = split(fraza, ".?!", &nr_propozitii);

	if (propozitii == NULL) {
		printf("Eroare la alocarea dinamica.");
		exit(1);
	}

	int* nr_cuvinte = (int*)malloc(nr_propozitii * sizeof(int));

	if (nr_cuvinte == NULL) {
		printf("Eroare la alocarea dinamica");
		exit(1);
	}

	char*** cuvinte = (char***)malloc(nr_propozitii * sizeof(char **));
	
	if (cuvinte == NULL) {
		printf("Eroare la alocarea dinamia.");
		exit(1);
	}

	for (i = 0; i < nr_propozitii; i++) {
		cuvinte[i] = split(propozitii[i], " ", &nr_cuvinte[i]);
	}
  
	for (i = 0; i < nr_propozitii; i++) {
		for (j = 0; j < nr_cuvinte[i]; j++) {
			printf("%s ", cuvinte[i][j]);
		}
		printf("\n");
	}

#pragma region dezalocari

	free(nr_cuvinte);
	
	for (i = 0; i < nr_propozitii; i++) {
		for (j = 0; j < nr_cuvinte[i]; j++) {
			free(cuvinte[i][j]);
		}
		free(cuvinte[i]);
	}
	free(cuvinte);

	for (i = 0; i < nr_propozitii; i++) {
		free(propozitii[i]);
	}
	free(propozitii);

#pragma endregion

}