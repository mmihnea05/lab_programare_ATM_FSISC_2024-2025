#define _CRT_SECURE_NO_WARNINGS
#include<stdio.h>
#include<stdlib.h>
/*****
De data aceasta, Bob s-a hotarat sa dezvolte un program care sa il ajute sa efectueze operatii cu 
numere foarte mari (care au un numar mare de cifre). Pentru a putea prelucra numere oricat de mari
ce pot fi citite din diferite surse (fisiere externe, parametrii programului etc.),  Bob se gandeste
ca ar fi indicat sa considere fiecare numar  ca un sir lung de caractere, fiecare caracter reprezentand
o cifra a numarului. Ajutati-l pe Bob sa prelucreze numerele mari prin intermediul unor variabile 
alocate dinamic cu numarul de spatii de int necesar reprezentarii tuturor cifrelor din aceste numere.
Se vor dezvolta functii pentru adunarea a doua numere mari si pentru aflarea diferentei dintre doua
numere mari. 
*****/

void construct(int** bn, char s[], int size)
{

	/**bn = (int*)malloc(size * sizeof(int));

	for (int i = 0; i < size; i++)
	{
		(*bn)[i] = s[i] - '0';
	}*/
}

void printbn(int* bn, int size)
{
	
}


int main()
{
	char BN1[] = "30799";
	char BN2[] = "110811";
	int* bn1, * bn2, * bn3;
	int size1, size2, size3;
	size1 = sizeof(BN1) - 1;
	size2 = sizeof(BN2) - 1;
	//TO DO 1: 
		/*Considerand variabilele BN1 si BN2, scrieti corpul functiei 
		construct(int** bn, char s[], int size) prin intermediul careia
		sa se realizeze initializarea unui numar mare, reprezentat printr-o
		variabila de tip int* alocata dinamic, cu valorile regasite sub forma
		de caractere in variabila s. 
		*/
	construct(&bn1, BN1, size1);
	construct(&bn2, BN2, size2);
	//TO DO 2:
		/* Dezvoltati  functia printbn pentru afisarea unui numar mare, astfel incat
		sa puteti verifica functionalitatea programului.
		*/
	printbn(bn1, size1);
	printbn(bn2, size2);
	//TO DO 3: 
		/*Scrieti o functie care sa returneze rezultatul insumarii a doua numere mari transmise ca
		parametri in aceasta functie. Se vor lua in considerare in lista de parametrii a functiei
		si dimensiunile fiecarui numar mare. Atentie la dimensiunea alocata pentru rezultatul sumei
		a doua numere mari. In situatia in care considerati ca se depaseste spatiul initial alocat, 
		este recomandata realocarea memoriei cu spatiile exact necesare returnarii unui rezultat
		corect.

		Dupa ce finalizati de implementat functia pentru insumarea a doua numere mari, decomentati
		linia urmatoare pentru apelul functiei
		*/
	//bn3 = sum(bn1, size1, bn2, size2, &size3);
	printbn(bn3, size3);
	//TO DO 4:
		/*Realizati o functie care sa compare doua numere mari transmise ca parametri.
		Rezultatul compararii va fi urmatorul:
		 - daca primul numar din lista de parametri este mai mare, se va returna valoarea 1;
		 - daca cel de-al doilea nuamr este mai mare decat primul numar din lista de parametri,
		 se va returna valoarea -1;
		 - daca numerele sunt egale, se va returna 0.
		*/

	//TO DO 5:
		/*Folositi-va de functia de comparare a  doua numere mari si dezvoltati mai departe programul
		astfel incat sa returnati diferenta pozitiva dintre doua numere mari. Rezultatul va fi 
		pastrat tot sub forma unui numar mare (prototipul functiei poate fi asemanator cu cea pentru 
		insumarea a doua numere mari). 
		*/
	
	//TO DO 6:
		/* Modificati programul astfel incat numerele mari initiale sa fie preluate din parametri 
		programului (argumentele functiei main). 
		*/
	
	return 1;
}