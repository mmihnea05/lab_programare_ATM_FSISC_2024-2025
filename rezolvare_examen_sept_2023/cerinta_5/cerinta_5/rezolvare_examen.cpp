#define _CRT_SECURE_NO_WARNINGS

#include<stdio.h>
#include<stdlib.h>
#include<string.h>

void alocare_sir(char** sir_initial, FILE* fptr, int* nr_linii, int* lmax);
void base32(char* sir_initial, char** sir_codificat);

void main() {


	FILE* fptr = fopen("input.txt", "r");
	if (fptr == NULL) {
		printf("Eroare la deschiderea fisierului.");
		exit(0);
	}

	char* sir_initial;
	int nr_linii = 0;
	int lmax = 0;

	alocare_sir(&sir_initial, fptr, &nr_linii, &lmax);

	char* sir_codificat;
	base32(sir_initial, &sir_codificat);

	printf("Sirul initial: %s\n", sir_initial);
	printf("Sirul codificat: %s", sir_codificat);

}



void alocare_sir(char** sir_initial, FILE *fptr, int *nr_linii, int *lmax) {

	char ch;
	int l = 0;
	int i;

	while ((ch = getc(fptr)) != EOF) {
		l++;
		if (ch == '\n') {
			*nr_linii = *nr_linii + 1;
			if (l > (*lmax)) {
				*lmax = l;
			}
			l = 0;
		}
	}

		*nr_linii = *nr_linii + 1;
		if (l > (*lmax)) {
			*lmax = l;
		}
		l = 0;


	rewind(fptr);

	*sir_initial = (char*)malloc(((*lmax) + 2) * sizeof(char));
	if (*sir_initial == NULL) {
		printf("Eroare la alocarea dinamica.");
		exit(0);
	}

	char* temp = (char*)malloc(((*lmax) + 2) * sizeof(char));
	if (temp == NULL) {
		printf("Eroare la alocarea dinamica.");
		exit(1);
	}

	i = 0;
	(*sir_initial)[0] = '\0';

	while (i < *nr_linii) {
		fgets(temp, *lmax + 2, fptr);
		strcat(*sir_initial, temp);
		temp[0] = '\0';
		i++;
	}

	fclose(fptr);
}

void base32(char* sir_initial, char** sir_codificat) {


	int lungime_codif = strlen(sir_initial) * 8 / 5;

	(*sir_codificat) = (char*)malloc(lungime_codif * sizeof(char));
	if (*sir_codificat == NULL) {
		printf("Eroare la alocarea dinamica.");
		exit(0);
	}




	char tabela32[] = "234567ABCDEFGHIJKLMNOPQRSTUVWXY =";

	int buffer = 0;
	int bits_left = 0;
	int n = 0;
	int i;
	int lungime = strlen(sir_initial);

	for (i = 0; i < lungime; i++) {
		buffer = (buffer << 8) | sir_initial[i];
		bits_left += 8;
	}

	while (bits_left >= 5) {
		int index = (buffer >> (bits_left - 5)) & 0x1F;
		(*sir_codificat)[n++] = tabela32[index];
		bits_left -= 5;
	}
	
	if (bits_left > 0) {
		int index = (buffer << (5 - bits_left)) & 0x1F;
		(*sir_codificat)[n++] = tabela32[index];
	}

	while (n % 8) {
		(*sir_codificat)[n++] = '+';
	}

	(*sir_codificat)[n] = '\0';

}


// + decodificare??


