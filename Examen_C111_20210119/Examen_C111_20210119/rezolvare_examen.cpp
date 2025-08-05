#define _CRT_SECURE_NO_WARNINGS

#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include"structs.h"

void afiseaza_interventii(FILE* fptr, int *nr_interventii);
void corecteaza_inregistrari(FILE* fptr, fisier_interventii** interventii, int* nr_interventii, char *nume_fisier);
void cate_masini(fisier_interventii* interventii, char *nume_client, int* numar_masini, int nr_interventii);
float cost_lucrare(FILE* fptr);
float calculeaza_adaos(FILE* fptr);
void calculeaza_profit(fisier_interventii* interventii, float* profit_service, int nr_interventii);
float calculeaza_tva(FILE* fptr);
void suma_catre_autoritati(fisier_interventii* interventii, float* total_TVA, int nr_interventii);
void fidelitate_clienti(fisier_interventii* interventii, clienti** client, int nr_interventii, int* nr_clienti);
void ordoneaza_clienti(clienti** client, int nr_clienti);

unsigned int binaryToGray(unsigned int num);
unsigned int rotateLeft(unsigned int value, unsigned int shift);
void encodeFile(FILE* in, FILE* out);
void decodeFile(FILE* in, FILE* out);

int main(int argc, char** argv) {
	
		char* nume_fisier_interventii = _strdup(argv[1]);
		if (nume_fisier_interventii == NULL) {
			printf("Eroare la alocarea dinamica.");
			exit(0);
		}
	
	//char nume_fisier_interventii[] = "service.txt";

	FILE* fptr = fopen(nume_fisier_interventii, "r");
	if (fptr == NULL) {
		printf("Eroare la deschiderea fisierului.");
		exit(1);
	}

	int nr_interventii = 0, i;
	afiseaza_interventii(fptr, &nr_interventii);

	fisier_interventii* interventii = (fisier_interventii*)malloc(nr_interventii * sizeof(fisier_interventii));
	if (interventii == NULL) {
		printf("Eroare la alocarea dinamica.");
		exit(2);
	}

	corecteaza_inregistrari(fptr, &interventii, &nr_interventii, nume_fisier_interventii);

	fclose(fptr);

	fptr = fopen(nume_fisier_interventii, "w");
	if (fptr == NULL) {
		printf("Eroare la deschiderea fisierului.");
		exit(3);
	}

	fisier_interventii* temp = (fisier_interventii*)realloc(interventii, nr_interventii * sizeof(fisier_interventii));
	if (temp) {
		interventii = temp;
	}

	for (i = 0; i < nr_interventii; i++) {
		fprintf(fptr, "%s\t%s\t%s\t%s\n", interventii[i].nume_client, interventii[i].marca_autoturism, interventii[i].numar_inmatriculare, interventii[i].nume_fisier_lucrare);
	}

	fclose(fptr);

	printf("CERINTA 3: \n");
	char nume_client[50];
	int numar_masini = 0;
	nume_client[0] = '\0';
	
	printf("Introduceti numele unui client: ");
	scanf("%s", nume_client);
	cate_masini(interventii, nume_client, &numar_masini, nr_interventii);
	printf("Numarul de autoturisme pe care il detine clientul %s este: %d\n\n", nume_client, numar_masini);
	
	printf("Cerinta 4: \n");
	char denumire_fisier[25];
	float cost_total = 0.0;
	denumire_fisier[0] = '\0';
	printf("Introduceti denumirea unui fisier de lucrari: ");
	scanf("%s", denumire_fisier);

	fptr = NULL;
	fptr = fopen(denumire_fisier, "r");
	if (fptr == NULL) {
		printf("Eroare la alocarea dinamica.");
		exit(4);
	}

	cost_total = cost_lucrare(fptr);
	printf("Costul total al lucrarii este: %.2f lei\n\n", cost_total);

	printf("Cerinta 5: \n");
	float profit_service = 0.0;
	calculeaza_profit(interventii, &profit_service, nr_interventii);
	printf("Profitul service-ului este: %.2f lei\n\n", profit_service);

	printf("CERINTA 1, PARTEA A II-A: \n");
	float total_TVA = 0.0;
	suma_catre_autoritati(interventii, &total_TVA, nr_interventii);
	printf("Totalul TVA-ului pe care service-ul trebuie sa il returneze autoritatilor este: %.2f lei\n\n", total_TVA);


	//Cerinta 2, PARTEA A II-A
	clienti* client;
	int nr_clienti = 0;
	
	fidelitate_clienti(interventii, &client, nr_interventii, &nr_clienti);
	ordoneaza_clienti(&client, nr_clienti);

	fptr = NULL;
	fptr = fopen("fidelity.txt", "w");
	if (fptr == NULL) {
		printf("Eroare la deschiderea fisierului.");
		exit(5);
	}
	for (i = 0; i < nr_clienti; i++) {
		fprintf(fptr, "Nume client: %s\tSuma platita: %.2f lei\n\n", client[i].nume_clienti, client[i].suma_platita);
	}

	fclose(fptr);
	fptr = NULL;


	//CERINTA 3, PARTEA A II-A

	FILE* in = fopen("in.bin", "rb");
	if (in == NULL) {
		printf("Eroare la deschiderea fisierului.");
		exit(6);
	}

	FILE* out = fopen("out.bin", "wb");
	if (out == NULL) {
		printf("Eroare la deschiderea fisierului.");
		exit(7);
	}

	encodeFile(in, out);
	decodeFile(in, out);

	free(interventii);
	free(client);
	free(nume_fisier_interventii);

	return 0;
}


void afiseaza_interventii(FILE* fptr, int *nr_interventii) {

	char ch;
	printf("CERINTA 1: \n");
	while ((ch = getc(fptr)) != EOF) {
		printf("%c", ch);
		if (ch == '\n') {
			(*nr_interventii)++;
		}
	}

	printf("\n");
	rewind(fptr);

}

void corecteaza_inregistrari(FILE* fptr, fisier_interventii **interventii, int *nr_interventii, char *nume_fisier) {

	char nume_client[50];
	char marca_autoturism[50];
	char numar_inmatriculare[10];
	char nume_fisier_lucrare[25];

	int nr = 0, i;
	
	for (i = 0; i < *nr_interventii; i++) {
		
		fscanf(fptr, "%s %s %s %s", nume_client, marca_autoturism, numar_inmatriculare, nume_fisier_lucrare);

		FILE* fp = fopen(nume_fisier_lucrare, "r");
		if (fp != NULL) {
			strcpy((*interventii)[nr].nume_client, nume_client);
			strcpy((*interventii)[nr].marca_autoturism, marca_autoturism);
			strcpy((*interventii)[nr].numar_inmatriculare, numar_inmatriculare);
			strcpy((*interventii)[nr].nume_fisier_lucrare, nume_fisier_lucrare);
			nr++;
			fclose(fp);
		}
		fp = NULL;
	}

	*nr_interventii = nr;
}

void cate_masini(fisier_interventii* interventii, char *nume_client, int *numar_masini, int nr_interventii) {

	char** masini = (char**)malloc(nr_interventii * sizeof(char*));
	if (masini == NULL) {
		printf("Eroare la alocarea dinamica.");
		exit(0);
	}

	int i, j;
	bool exista = false;

	for (i = 0; i < nr_interventii; i++) {
		masini[i] = (char*)malloc(11 * sizeof(char));
		if (masini[i] == NULL) {
			printf("Eroare la alocarea dinamica.");
			exit(1);
		}
	}

	for (i = 0; i < nr_interventii; i++) {
		if (strcmp(interventii[i].nume_client, nume_client) == 0) {
			for (j = 0; j < *numar_masini && exista == false; j++) {
				if (strcmp(interventii[i].numar_inmatriculare, masini[j]) == 0) {
					exista = true;
				}
			}
			if (exista == false) {
				strcpy(masini[*numar_masini], interventii[i].numar_inmatriculare);
				(*numar_masini)++;
			}
		}
		exista = false;
	}


#pragma region dezalocari

	for (i = 0; i < nr_interventii; i++) {
		free(masini[i]);
	}
	free(masini);

#pragma endregion


}

float cost_lucrare(FILE* fptr) {

	float cost_lucrare = 0.0;
	float cost = 0.0;
	char probleme[50];
	probleme[0] = '\0';

	char ch;
	int nr_probleme = 0;
	int i;

	while ((ch = getc(fptr)) != EOF) {
		if (ch == '\n') {
			nr_probleme++;
		}
	}
	rewind(fptr);

	for (i = 0; i < nr_probleme; i++) {
		fscanf(fptr, "%s %f", probleme, &cost);
		cost_lucrare += cost;
	}

	cost_lucrare = cost_lucrare + 0.1 * cost_lucrare;

	fclose(fptr);

	return cost_lucrare;

}

float calculeaza_adaos(FILE* fptr) {

	float cost_adaos = 0.0;
	float cost = 0.0;
	char probleme[50];
	probleme[0] = '\0';

	char ch;
	int nr_probleme = 0;
	int i;

	while ((ch = getc(fptr)) != EOF) {
		if (ch == '\n') {
			nr_probleme++;
		}
	}
	rewind(fptr);

	for (i = 0; i < nr_probleme; i++) {
		fscanf(fptr, "%s %f", probleme, &cost);
		cost_adaos += cost;
	}
	rewind(fptr);

	cost_adaos = 0.1 * cost_adaos;

	return cost_adaos;

}

void calculeaza_profit(fisier_interventii* interventii, float *profit_service, int nr_interventii) {

	int i;
	float profit = 0.0;
	float adaos = 0.0;
	float adaos_lucrari = 0.0;
	FILE* fp;

	for (i = 0; i < nr_interventii; i++) {
	
		fp = fopen(interventii[i].nume_fisier_lucrare, "r");
		if (fp == NULL) {
			printf("Eroare la deschiderea fisierului.");
			exit(0);
		}

		adaos = calculeaza_adaos(fp);
		profit = cost_lucrare(fp);

		*profit_service = *profit_service + profit;
		adaos_lucrari = adaos_lucrari + adaos;

		profit = 0.0;
		adaos = 0.0;

		fclose(fp);
		fp = NULL;

	}

	*profit_service = *profit_service - 0.12 * adaos_lucrari;

}

float calculeaza_tva(FILE* fptr) {

	float cost_TVA = 0.0;
	float cost = 0.0;
	char probleme[50];
	probleme[0] = '\0';

	char ch;
	int nr_probleme = 0;
	int i;

	while ((ch = getc(fptr)) != EOF) {
		if (ch == '\n') {
			nr_probleme++;
		}
	}
	rewind(fptr);

	for (i = 0; i < nr_probleme; i++) {
		fscanf(fptr, "%s %f", probleme, &cost);
		cost_TVA = cost_TVA + 0.19 * cost;
	}

	fclose(fptr);

	return cost_TVA;

}

void suma_catre_autoritati(fisier_interventii* interventii, float* total_TVA, int nr_interventii) {

	float cost_pe_lucrari = 0.0;
	int i;
	FILE* fp;

	for (i = 0; i < nr_interventii; i++) {

		fp = fopen(interventii[i].nume_fisier_lucrare, "r");
		if (fp == NULL) {
			printf("Eroare la alocarea dinamica.");
			exit(0);
		}

		cost_pe_lucrari = calculeaza_tva(fp);
		(*total_TVA) += cost_pe_lucrari;

		fclose(fp);
		fp = NULL;

	}

}

void fidelitate_clienti(fisier_interventii* interventii, clienti** client, int nr_interventii, int* nr_clienti) {

	*client = (clienti*)malloc(nr_interventii * sizeof(clienti));
	if (*client == NULL) {
		printf("Eroare la alocarea dinamica.");
		exit(0);
	}

	int i, j;
	float suma_platita = 0.0, suma = 0.0;
	bool exista = false;

	for (i = 0; i < nr_interventii; i++) {
		for (j = 0; j < *nr_clienti && exista == false; j++) {
			if (strcmp(interventii[i].nume_client, (*client)[j].nume_clienti) == 0) {
				exista = true;
			}
		}
		if (exista == false) {
			strcpy((*client)[*nr_clienti].nume_clienti, interventii[i].nume_client);
			(*nr_clienti)++;
		}
		exista = false;
	}

#pragma region realocare

	clienti* temp = (clienti*)realloc(*client, (*nr_clienti) * sizeof(clienti));
	if (temp != NULL) {
		*client = temp;
	}

#pragma endregion

	FILE* fp;

	for (i = 0; i < *nr_clienti; i++) {
		(*client)[i].suma_platita = 0.0;
	}

	for (i = 0; i < *nr_clienti; i++) {
		for (j = 0; j < nr_interventii; j++) {
			if (strcmp((*client)[i].nume_clienti, interventii[j].nume_client) == 0) {

				fp = fopen(interventii[j].nume_fisier_lucrare, "r");
				if (fp == NULL) {
					printf("Eroare la deschiderea fisierului.");
					exit(1);
				}

				suma = cost_lucrare(fp);
				suma_platita = suma_platita + suma;
				suma = 0.0;
				fclose(fp);
				fp = NULL;
			}
		}
		(*client)[i].suma_platita = suma_platita;
		suma_platita = 0.0;
	}

}

void ordoneaza_clienti(clienti** client, int nr_clienti) {

	int i, j;
	clienti aux;

	for (i = 0; i < nr_clienti - 1; i++) {
		for (j = i + 1; j < nr_clienti; j++) {
			if ((*client)[i].suma_platita < (*client)[j].suma_platita) {
				aux = (*client)[i];
				(*client)[i] = (*client)[j];
				(*client)[j] = aux;
			}
		}
	}


}



unsigned int binaryToGray(unsigned int num) {
	return num ^ (num >> 1);
}

unsigned int rotateLeft(unsigned int value, unsigned int shift) {
	shift = shift % 8;
	return (value << shift) | (value >> (8 - shift));
}

void encodeFile(FILE* in, FILE* out) {

	unsigned int prev = 0, current;
	unsigned int bytesRead;

	if ((bytesRead = fread(&prev, 1, 1, in)) == 1){
		
		int gray = binaryToGray(prev);
		fwrite(&gray, 1, 1, out);

		while ((bytesRead = fread(&current, 1, 1, in)) == 1) {
			unsigned int gray = binaryToGray(current);
			unsigned int rotated = rotateLeft(gray, prev % 8);
			fwrite(&rotated, 1, 1, out);
			prev = gray;
		}

	}

	fclose(in);
	fclose(out);

}

unsigned int grayToBinary(unsigned int gray) {
	
	int binary = gray;

	while (gray >>= 1) {
		binary ^= gray;
	}

	return binary;
}

unsigned int rotateRight(unsigned int value, unsigned int shift) {
	shift = shift % 8;
	return (value >> shift) | (value << (8 - shift));
}

void decodeFile(FILE* in, FILE* out) {

	in = fopen("in.bin", "rb");
	out = fopen("out.bin", "wb");

	if (in == NULL || out == NULL) {
		printf("Eroare la deschiderea fisierului.");
		exit(0);
	}

	unsigned int prev = 0, current;
	unsigned int bytesRead;

	if ((bytesRead = fread(&prev, 1, 1, in)) == 1) {
		unsigned int binary = grayToBinary(prev);
		fwrite(&binary, 1, 1, out);
	}

	while ((bytesRead = fread(&current, 1, 1, in)) == 1) {
		unsigned int rotated = rotateRight(current, prev % 8);
		unsigned int binary = grayToBinary(rotated);
		fwrite(&binary, 1, 1, out);
		prev = rotated;
	}

	fclose(in);
	fclose(out);
}
