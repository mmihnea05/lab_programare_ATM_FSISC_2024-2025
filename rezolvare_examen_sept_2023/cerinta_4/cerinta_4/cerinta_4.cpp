#define _CRT_SECURE_NO_WARNINGS
#define MAX_WORD_DIM 70


#include <stdio.h>
#include<stdlib.h>
#include<string.h>

char* concat(char str[][MAX_WORD_DIM], int n) {

    char* dest = (char*)malloc((n * MAX_WORD_DIM + 1) * sizeof(char));
    int i;
    if (dest == NULL) {
        printf("Eroare la alocarea dinamica.");
        exit(0);
    }
    dest[0] = '\0';
    
    for (i = 0; i < n; i++) {
        strcat(dest, str[i]);
        strcat(dest, " ");
    }

    return dest;
}


void main() {

    char v[][MAX_WORD_DIM] = { "Can you imagine yourself in 10 years",
        "if instead of avoiding the things you know you should do,",
        "you would actually did them every single day -",
        "that's powerful.",
        " - Jordan B. Peterson" };

    char* s = concat(v, sizeof(v) / sizeof(v[0]));
    printf("\n%s\n", s);
    free(s);
    

}


/*
   comentariu problema:

   - alocarea gresita a vectorului dinamic dest (trebuie sa alocam memoria corespunzatoare : MAX_WORD_DIM * n)
   - greseala in antetul functiei concat (transmitem prin valoare matricea de siruri de caractere str)
   - indexul i va fi de la zero pentru a - mi putea concatena in sirul de caractere dest si prima propozitie din str


*/