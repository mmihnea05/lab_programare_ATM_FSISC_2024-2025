#define _CRT_SECURE_NO_WARNINGS

#include<stdio.h>
#include<stdlib.h>
#include<string.h>

void arhiveaza(int argc, char** argv) {

	FILE* fptr;
	int nr = 2;

	FILE* fb = fopen("arhivat.bin", "wb");

	if (fb == NULL) {
		printf("Eroare la deschiderea fisierului.");
		exit(3);
	}

	fclose(fb);


	while (nr < argc) {

		fptr = fopen(argv[nr], "r");

		if (fptr == NULL) {
			printf("Eroare la deschiderea fisierului.");
			exit(0);
		}

		char ch;
		int n = 0;
		int l = 0, lmax = 0;
		int i;
		

		while ((ch = getc(fptr)) != EOF) {
			l++;
			if (ch == '\n') {
				n++;
				if (l > lmax) {
					lmax = l;
				}
				l = 0;
			}
		}
		n++;

		rewind(fptr);

		char** mat = (char**)malloc(n * sizeof(char*));

		if (mat == NULL) {
			printf("Eroare la alocarea dinamica.");
			exit(1);
		}

		for (i = 0; i < n; i++) {
			mat[i] = (char*)malloc((lmax + 2) * sizeof(char));
			if (mat[i] == NULL) {
				printf("Eroare la alocarea dinamica.");
				exit(2);
			}
		}

		i = 0;
		while (fgets(mat[i], lmax + 2, fptr) != NULL) {
			i++;
		}

		fclose(fptr);

		fb = fopen("arhivat.bin", "ab");

		if (fb == NULL) {
			printf("Eroare la deschiderea fisierului.");
			exit(3);
		}

		for (i = 0; i < n; i++) {
			fwrite(mat[i], 1, strlen(mat[i]), fb);
			if (mat[i][strlen(mat[i]) - 1] != '\n') {  
				fwrite("\n", 1, 1, fb);
			}
		}
		


		for (i = 0; i < n; i++) {
			free(mat[i]);
		}
		free(mat);
		fclose(fb);
		fptr = NULL;
		nr++;
	}
}

void dezarhiveaza(int argc, char** argv) {
	
	FILE* fb;
	FILE* fptr;

	fb = fopen(argv[2], "rb");
	fptr = fopen("dezarhivare.txt", "w");

	if (fb == NULL) {
		printf("Eroare la deschiderea fisierului.");
		exit(0);
	}

	if (fptr == NULL) {
		printf("Eroare la deschiderea fisierului.");
		exit(1);
	}

	char ch;

	while ((ch = getc(fb)) != EOF) {
		if(ch != '\n'){
			fprintf(fptr, "%c", ch);
		}
	}

	fclose(fptr);
	fclose(fb);

}

int main(int argc, char **argv) {

	if (argc < 2) {
		printf("Structura : nume.cpp -zip / -unzip nume_fisier1 nume_fisier2 ...");
		exit(0);
	}

	if (strcmp(argv[1], "-zip") == 0) {
		arhiveaza(argc, argv);
	}
	else if (strcmp(argv[1], "-unzip") == 0) {
		dezarhiveaza(argc, argv);
	}
	else {
		printf("Parametrii incorecti, va rugam sa urmati structura.");
		exit(1);
	}

	return 0;
}