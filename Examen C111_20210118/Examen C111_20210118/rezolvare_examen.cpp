#define _CRT_SECURE_NO_WARNINGS

#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include"structs.h"
#include<stdbool.h>


void see_rooms(rooms** camere, FILE* fptr, int* nr_camere);
void order_rooms(rooms** camere, int nr_camere);
void pozitionare_automata(rooms* camere, int nr_camere, int stanga, int dreapta, int fata, int spate);
void modificare_harta(FILE* fptr, rooms** camere, int nr_camere);
void aproximare(rooms* camere, int nr_camere);


int main(int argc, char **argv) {

	int stanga, dreapta, fata, spate;

	stanga = atof(argv[1]);
	dreapta = atof(argv[2]);
	fata = atof(argv[3]);
	spate = atof(argv[4]);

	rooms* camere;
	int nr_camere = 0;
	int i;

	FILE* fptr = fopen("parter.txt", "r");
	if (fptr == NULL) {
		printf("Eroare la deschiderea fisierului.");
		exit(0);
	}

	see_rooms(&camere, fptr, &nr_camere);

	printf("CERINTA 1: \n");

	for (i = 0; i < nr_camere; i++) {
		printf("%s %.2lf %.2lf\n", camere[i].nume, camere[i].lungime, camere[i].latime);
	}

	printf("\n\n");
	printf("CERINTA 2: \n");

	order_rooms(&camere, nr_camere);
	for (i = 0; i < nr_camere; i++) {
		printf("%s %.2lf %.2lf\n", camere[i].nume, camere[i].lungime, camere[i].latime);
	}

	printf("\n\n");
	printf("CERINTA 3: \n");

	pozitionare_automata(camere, nr_camere, stanga, dreapta, fata, spate);

	printf("CERINTA 4: \n");
	
	modificare_harta(fptr, &camere, nr_camere);

	printf("CERINTA 5: \n");

	aproximare(camere, nr_camere);

	free(camere);

	return 0;
}


void see_rooms(rooms** camere, FILE *fptr, int* nr_camere) {

	char ch;
	int i;

	while ((ch = getc(fptr)) != EOF) {
		if (ch == '\n') {
			(*nr_camere)++;
		}
	}

	rewind(fptr);

	
	*camere = (rooms*)malloc((*nr_camere) * sizeof(rooms));
	if (*camere == NULL) {
		printf("Eroare la alocarea dinamica.");
		exit(0);
	}

	for (i = 0; i < *nr_camere; i++) {
		fscanf(fptr, "%s %lf %lf %s", (*camere)[i].nume, &((*camere)[i].lungime), &((*camere)[i].latime), (*camere)[i].mod_curatare);
	}

	fclose(fptr);
}

void order_rooms(rooms** camere, int nr_camere) {

	int i, j;
	rooms aux;

	for (i = 0; i < nr_camere - 1; i++) {
		for (j = i + 1; j < nr_camere; j++) {
			if ((*camere)[i].lungime * (*camere)[i].latime < (*camere)[j].lungime * (*camere)[j].latime) {
				aux = (*camere)[i];
				(*camere)[i] = (*camere)[j];
				(*camere)[j] = aux;
			}
		}
	}

}

void pozitionare_automata(rooms* camere, int nr_camere, int stanga, int dreapta, int fata, int spate) {

	int i;
	double raza_robot = 0.15;
	char camera[20];
	bool ok = false;

	camera[0] = '\0';

	for (i = 0; i < nr_camere && ok == false; i++) {

		if (stanga + dreapta + 2 * raza_robot <= camere[i].lungime && fata + spate + 2 * raza_robot <= camere[i].latime) {
			strcpy(camera, camere[i].nume);
			ok = true;
			break;
		}

		if (stanga + dreapta + 2 * raza_robot <= camere[i].latime && fata + spate + 2 * raza_robot <= camere[i].lungime) {
			strcpy(camera, camere[i].nume);
			ok = true;
			break;
		}

	}

	if (ok == true) {
		printf("Camera in care se afla robotul este: %s", camera);
	}
	else {
		printf("Eroare, nu am putut determina camera in care se afla robotul.");
	}

	printf("\n\n");
}

void modificare_harta(FILE* fptr, rooms** camere, int nr_camere) {

	char nume_camera[20];
	nume_camera[0] = '\0';
	int numar = 0;
	int i;

	printf("Introduceti numele camerei: ");
	scanf("%s", nume_camera);

	printf("Ce caracteristica a camerei doriti sa modificati? \n");
	printf("1. Lungimea\n");
	printf("2. Latimea\n");
	printf("3. Modul de curatare\n");
	printf("Introduceti numarul corespunzator caracteristicii pe care doriti sa o modificati: ");
	scanf("%d", &numar);

	if (numar < 1 || numar > 3) {
		printf("Eroare la introducerea numarului.");
		exit(0);
	}

	if (numar == 1) {
		double lungime_noua = 0.0;
		printf("Introduceti noua lungime a camerei %s: ", nume_camera);
		scanf("%lf", &lungime_noua);

		for (i = 0; i < nr_camere; i++) {
			if (strcmp(nume_camera, (*camere)[i].nume) == 0) {
				(*camere)[i].lungime = lungime_noua;
				break;
			}
		}
	}

	if (numar == 2) {
		double latime_noua = 0.0;
		printf("Introduceti noua latime a camerei %s: ", nume_camera);
		scanf("%lf", &latime_noua);

		for (i = 0; i < nr_camere; i++) {
			if (strcmp(nume_camera, (*camere)[i].nume) == 0) {
				(*camere)[i].latime = latime_noua;
				break;
			}
		}
	}

	if (numar == 3) {
		char mod_curatare_nou[10];
		mod_curatare_nou[0] = '\0';
		printf("Introduceti noul mod de curatare a camerei %s: ", nume_camera);
		scanf("%s", mod_curatare_nou);

		for (i = 0; i < nr_camere; i++) {
			if (strcmp(nume_camera, (*camere)[i].nume) == 0) {
				strcpy((*camere)[i].mod_curatare, mod_curatare_nou);
				break;
			}
		}

	}

	fptr = fopen("parter.txt", "w");
	if (fptr == NULL) {
		printf("Eroare la deschiderea fisierului.");
		exit(0);
	}

	for (i = 0; i < nr_camere; i++) {
		fprintf(fptr, "%s %.2lf %.2lf %s\n", (*camere)[i].nume, (*camere)[i].lungime, (*camere)[i].latime, (*camere)[i].mod_curatare);
	}

	fclose(fptr);
}

void aproximare(rooms* camere, int nr_camere) {

	double procent_baterie = 100;
	double timp = 0.0; // in minute
	double suprafata_camera = 0.0;
	int i, j, k;

	for (i = 0; i < nr_camere; i++) {
		suprafata_camera = camere[i].lungime * camere[i].latime;
		for (j = 0; j < suprafata_camera; j++) {
			
			if (strcmp(camere[i].mod_curatare, "Mop") == 0) {
				procent_baterie = procent_baterie - 0.015 * procent_baterie;
				timp = timp + 1.0;
			}

			if (strcmp(camere[i].mod_curatare, "Aspirare") == 0) {
				procent_baterie = procent_baterie - 0.01 * procent_baterie;
				timp = timp + 0.5;
			}

			if (strcmp(camere[i].mod_curatare, "Complet") == 0) {
				procent_baterie = procent_baterie - 0.02 * procent_baterie;
				timp = timp + 2.0;
			}

			if (procent_baterie <= 20) {
				for (k = procent_baterie; k <= 80; k++) {
					timp += 5;
				}
				procent_baterie = 80;
			}
			
		}
	}

	printf("Timpul total necesar pentru curatarea parterului este de %.2lf minute.", timp);

	printf("\n\n");

}