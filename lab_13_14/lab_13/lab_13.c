#define _CRT_SECURE_NO_WARNINGS
#define SIZE 101

/*
#include <stdio.h>
#include <string.h>

int main()
{
	char* sir1 = "ABC";
	char* sir2 = "abc";

	int i = -2;
	int j = -2;
	i = strcmp(sir1, sir2);
	j = _stricmp(sir1, sir2);
	printf("strcmp(sir1,sir2) : %d\n", i);
	printf("stricmp(sir1,sir2): %d\n", j);
	return 0;
}


#include <stdio.h>
#include <string.h>

int main()
{
	char sir[] = "Acesta este un sir";
	char* pch;
	printf("Caracterul 's' in \"%s\"...\n", sir);
	pch = strchr(sir, 's');
	while (pch != NULL)
	{
		printf("%d\n", pch - sir + 1);
		pch = strchr(pch + 1, 's');
	}

	return 0;
}





#include <stdio.h>
#include <string.h>

int main()
{
	char sir[] = "Acesta este un sir";

	printf("Sirul initial: %s\n", sir);
	printf("Sirul modificat: %s\n", _strlwr(sir));
	return 0;
}


#include <stdio.h>
#include <string.h>

int main()
{
	char str[] = "- Acesta, este un sir.";
	char* pch;
	pch = strtok(str, " ,.-");
	while (pch != NULL)
	{
		printf("%s\n", pch);
		pch = strtok(NULL, " ,.-");
	}
	return 0;
}

*/

#include<stdio.h>
#include<string.h>
#include<stdlib.h>

void afis_cuv_comune(char *s1, char *s2) {

	char mat1[SIZE][SIZE], mat2[SIZE][SIZE];
	char* p;

	p = strtok(s1, " ");
	int n = 0, m = 0;

	while (p) {
		strcpy(mat1[n], p);
		n++;
		p = strtok(NULL, " ");
	}

	p = NULL;
	p = strtok(s2, " ");

	while (p) {
		strcpy(mat2[m], p);
		m++;
		p = strtok(NULL, " ");
	}

	int i, j;

	printf("Cuvintele comune din cele doua siruri sunt: ");
	for (i = 0; i < n; i++) {
		for (j = 0; j < m; j++) {
			if (strcmp(mat1[i], mat2[j]) == 0) {
				printf("%s ", mat1[i]);
			}
		}
	}
	printf("\n");
}

void remove_substring(char* s, char* subsir) {

	char* p = strstr(s, subsir);

	while (p != NULL) {
		strcpy(p, p + strlen(subsir));
		p = strstr(p + 1, subsir);
	}

}

void ex1() {
	
	// subpunctul 1

	char s[SIZE];
	int i, lungime = strlen(s);
	int count = 0;

	printf("Introduceti sirul: ");
	fgets(s, 101, stdin);

	// numarul de aparitii caracter 'a'

	for (i = 0; i < strlen(s); i++) {
		if (strchr("a", s[i])) {
			count++;
		}
	}

	printf("Numarul de aparitii al caracterului a este: %d\n", count);

	// subpunctul 3

	char sir[SIZE];
	int nr_v = 0, nr_c = 0;

	printf("Introduceti sirul: ");
	fgets(sir, SIZE, stdin);
	sir[strlen(sir) - 1] = '\0';


	lungime = strlen(sir);

	for (i = 0; i < lungime; i++) {
		if (strchr("aeiouAEIOU", sir[i])) {
			nr_v++;
		}
		else if(strchr("bcdfghjklmnpqrstvwxyzBCDFGHJKLMNPQRSTVWXYZ", sir[i])){
			nr_c++;
		}
	}
	
	printf("Numarul de vocale este: %d\n", nr_v);
	printf("Numarul de consoane este: %d\n", nr_c);
	

	// subpunctul 4

	char sir1[SIZE], sir_inversat[SIZE];
	sir_inversat[0] = NULL;

	printf("Introduceti sirul: ");
	fgets(sir1, SIZE, stdin);
	
	sir1[strlen(sir1) - 1] = '\0';
	
	strcpy(sir_inversat, sir1);
	_strrev(sir_inversat);

	if (strcmp(sir1, sir_inversat) == 0) {
		printf("Sirul este palindrom.");
	}
	else {
		printf("Sirul nu este palindrom.");
	}

	printf("\n");

}

void subpunct2_ex1() {

	char sir[SIZE];
	char subsir[SIZE];

	printf("Introduceti sirul: ");
	fgets(sir, SIZE, stdin);

	sir[strlen(sir) - 1] = '\0';

	printf("Introduceti subsirul: ");
	fgets(subsir, SIZE, stdin);

	subsir[strlen(subsir) - 1] = '\0';

	remove_substring(sir, subsir);

 	printf("Sirul fara subsir este: %s\n", sir);

}

void ex2() {

	char s1[SIZE], s2[SIZE];

	printf("Introduceti primul sir: ");
	fgets(s1, SIZE, stdin);

	s1[strlen(s1) - 1] = '\0';

	printf("Introduceti al doilea sir: ");
	fgets(s2, SIZE, stdin);

	s2[strlen(s2) - 1] = '\0';

	afis_cuv_comune(s1, s2);
}

void ex3() {

	char cuvant[SIZE];

	printf("Introduceti cuvantul: ");
	scanf("%s", cuvant);

	int i, j;
	int lungime = strlen(cuvant);

	printf("Se afiseaza: \n");
	for (i = lungime - 1; i >= 0; i--) {
		for (j = 0; j < lungime; j++) {
			if (j >= i) {
				printf("%c", cuvant[j]);
			}
			else {
				printf(" ");
			}
		}
		printf("\n");
	}


}

void ex4() {

	char mat[SIZE][SIZE], aux[SIZE];
	int n;

	aux[0] = '\0';

	printf("Introduceti numarul n: ");
	scanf("%d", &n);

	int i, j;
    
	printf("Introduceti cele n cuvinte: \n");
	for (i = 0; i < n; i++) {
		scanf("%s", mat[i]);
	}

	printf("Sirul de cuvinte intial este: ");
	for (i = 0; i < n; i++) {
		printf("%s ", mat[i]);
	}

	for (i = 0; i < n - 1; i++) {
		for (j = i + 1; j < n; j++) {
			if (strlen(mat[i]) > strlen(mat[j])) {
				strcpy(aux, mat[i]);
				strcpy(mat[i], mat[j]);
				strcpy(mat[j], aux);
			 }
			aux[0] = '\0';
		}
	}

	printf("Ordinea cuvintelor dupa lungime este: ");

	for (i = 0; i < n; i++) {
		printf("%s ", mat[i]);
	}

	printf("\n");

	for (i = 0; i < n - 1; i++) {
		for (j = i + 1; j < n; j++) {
			if (strcmp(mat[i], mat[j]) > 0) {
				strcpy(aux, mat[i]);
				strcpy(mat[i], mat[j]);
				strcpy(mat[j], aux);
			}
			aux[0] = '\0';
		}
	}

	printf("Ordinea alfabetica a cuvintelor este: ");

	for (i = 0; i < n; i++) {
		printf("%s ", mat[i]);
	}
}

int main() {

 	ex1();
	subpunct2_ex1();
 	ex2();
	ex3();
	ex4();
	return 0;
}