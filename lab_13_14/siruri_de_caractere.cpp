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
	//Corpul functiei de citire a textului de la tastatura
}

/****************************
	2. Prima cerinta a temei presupune ordonarea alfabetica a tuturor cuvintelor. Pentru a rezolva aceasta cerinta 
	Bob trebuie mai intai sa imparta intreg textul in cuvinte pe care apoi sa le sorteze.
****************************/

	// To do: Implementati o functie care sparge textul citit in cuvinte si le pastreaza intr-un vector de cuvinte.
	//Functia va lua ca parametru vectorul de cuvinte. Acesta este declarat in functia principala a programului.
void text_2_words(char mytext[], char* words[50], int *n)
{

}
	//To do: Scrieti o functie cu prototipul void print_words(char** words, int n); care afiseaza un vector de n cuvinte
void print_words(char** words, int n)
{

}
	//To do: Implementati functia void sort(char** words) care ordoneaza alfabetic cuvintele din vectorul de cuvinte.
	//Afisati apoi vectorul ordonat. 
void sort(char **words, int n)
{

}

/****************************
	3. O alta cerinta care apare in tema de la limba romana consta in a determina doar cuvintele care contin cel putin 3 
	consoane. Bob are nevoie, asadar, ca programul sa caute in vectorul ordonat de cuvinte acele cuvinte care contin 3
	sau mai multe consoane.
****************************/
	//To do: Scrieti functiile necesare pentru a afisa cuvintele cu 3 sau mai multe consoane. 

/****************************
	4. Ulitmul enunt din tema propune un joc de cuvinte. Bob si colegii lui trebuie sa  creeze noi cuvinte, 
	adaugand cuvantul "elev" in cadrul fiecarui cuvant din text, dupa aparitia literei 'a'. 
****************************/
	//To do: Creati o functie care adauga subsirul "elev" dupa fiecare aparitie a literei a dintr-un cuvant. 
	//Afisati apoi cuvintele astfel formate
void create_words(char** words, int n)
{
	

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
	//Se adauga apeluri de functii necesare rezolvarii intregului program

	printf("\nApasa o tasta pentru a iesi...");
	_getch();
} 