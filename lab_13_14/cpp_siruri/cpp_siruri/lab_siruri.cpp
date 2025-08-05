#define _CRT_SECURE_NO_WARNINGS
/****************************
Bob si colegii lui de clasa au primit o tema la limba romana care presupune analiza unui text. In aceste conditii,
Bob se gandeste sa isi ajute colegii printr-un program in C care sa rezolve cerintele temei, indiferent de textul
analizat. Ajutati-l pe Bob sa dezvolte programul!
****************************/
#include <iostream>
using namespace std;
#include <stdlib.h>
#include <conio.h>
#include <string.h>

/****************************
	1. Bob vrea ca fiecare coleg sa isi scrie la tastatura textul ce trebuie analizat pentru tema.
	To do: Scrieti o functie cu prototipul void read_text(char mytext[]) care citeste de la tastatura in variabila
	mytext un sir de caractere avand maximum 200 de caractere.
****************************/

void read_text(char mytext[])
{

	printf("Introduceti textul: ");
	
	fgets(mytext, 200, stdin);
	mytext[strlen(mytext) - 1] = { 0 };

}

/****************************
	2. Prima cerinta a temei presupune ordonarea alfabetica a tuturor cuvintelor. Pentru a rezolva aceasta cerinta
	Bob trebuie mai intai sa imparta intreg textul in cuvinte pe care apoi sa le sorteze.
****************************/


void text_2_words(char mytext[], char* words[50], int* n)
{
	int i;
	*n = 0;

	for (i = 0; i < 50; i++) {

		words[i] = (char*)malloc(200 * sizeof(char));
		
		if (words[i] == NULL) {
			free(words[i]);
			words[i] = NULL;
			printf("Eroare la alocarea dinamica.");
			exit(1);
		}

	}

	char* p = strtok(mytext, " ");

	while (p) {

		strcpy(words[*n], p);
		*n = *n + 1;
		p = strtok(NULL, " ");

	}

}

void print_words(char** words, int n)
{
	printf("Vectorul de cuvinte este:\n");
	for (int i = 0; i < n; i++) {
		printf("%s\n", words[i]);
	}

}

void sort(char** words, int n)
{
	char* temp = (char*)malloc(n * sizeof(char));

	if (temp == NULL) {
		free(temp);

		for (int i = 0; i < 50; i++) {
			free(words[i]);
		}

		temp = NULL;
		printf("Eroare la alocarea dinamica.");
		exit(1);
	}

	temp[0] = '\0';

	int i, j;

	for (i = 0; i < n - 1; i++) {
		for (j =  i + 1; j < n; j++) {
			if (strcmp(words[i], words[j]) > 0) {
				strcpy(temp, words[i]);
				strcpy(words[i], words[j]);
				strcpy(words[j], temp);
			}
		}
	}

}

void trei_consoane(char** cuvinte, int n) {

	int c = 0;
	int i, j;

	printf("Cuvintele care contin cel putin 3 consoane sunt: \n");

	for (i = 0; i < n; i++) {
		for (j = 0; j < strlen(cuvinte[i]); j++) {
			if (strchr("bcdfghjklmnpqrstvwxyzBCDFGHJKLMNPQRSTVWXYZ", cuvinte[i][j])) {
				c++;
			}
		}

		if (c >= 3) {
			printf("%s\n", cuvinte[i]);
		}
		c = 0;
	}


}

/****************************
	4. Ulitmul enunt din tema propune un joc de cuvinte. Bob si colegii lui trebuie sa  creeze noi cuvinte,
	adaugand cuvantul "elev" in cadrul fiecarui cuvant din text, dupa aparitia literei 'a'.
****************************/
//To do: Creati o functie care adauga subsirul "elev" dupa fiecare aparitie a literei a dintr-un cuvant. 
//Afisati apoi cuvintele astfel formate


void create_words(char** words, int n)
{
	int i, m = 0, j;
	char* cuv;
	
	for (i = 0; i < n; i++) {

		cuv = (char*)malloc((strlen(words[i])) * sizeof(char));

		if (cuv == NULL) {

			free(cuv);
			cuv = NULL;

			for (int i = 0; i < 50; i++) {
				free(words[i]);
			}

			printf("Eroare la alocarea dinamica.");
			exit(1);

		}

		for (j = 0; j < strlen(words[i]); j++) {
			if (words[i][j] == 'a') {

				char* temp = (char*)realloc(cuv, (strlen(cuv) + 6) * sizeof(char));
				if (temp) {
					cuv = temp;
				}
				else {
					free(temp);
					free(cuv);
					for (int i = 0; i < 50; i++) {
						free(words[i]);
					}
					printf("Eroare la alocarea dinamica.");
					exit(1);
				}

				cuv[m] = 'a';
				m++;
				cuv[m] = '\0';
				strcat(cuv, "elev");
				m = strlen(cuv);
			}
			else {
				cuv[m] = words[i][j];
				m++;
				cuv[m + 1] = '\0';
			}
		}

		cuv[m] = '\0';
		strcpy(words[i], cuv);
		m = 0;
		cuv[0] = '\0';
		
	}

	cuv = NULL;
	free(cuv);

}

//Functia principala a programului:
void main()
{
	int x;
	char text[200];
	char* W[50];
	int n; //numarul de cuvinte din text
	read_text(text);
	text_2_words(text, W, &n);
	print_words(W, n);
	printf("\nCuvintele sortate:\n");
	sort(W, n);
	print_words(W, n);
	trei_consoane(W, n);
	create_words(W, n);
	print_words(W, n);

	for (int i = 0; i < 50; i++) {
		free(W[i]);
	}
	

	printf("\nApasa o tasta pentru a iesi...");
	_getch();
}