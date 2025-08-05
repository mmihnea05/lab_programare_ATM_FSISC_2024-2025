/***********************
Bob tocmai si-a gasit un job nou in cadrul unui parc auto. Misiunea lui este sa 
administreze toate automobilele din cadrul parcului. Pentru a face o prima impresie buna
Bob vrea sa dezvolte un program care sa usureze procesul de administrare al parcului auto. 
Ajutati-l pe Bob sa dezvolte aplicatia. 
***********************/
#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
using namespace std;
#include <string.h>
#include <stdlib.h>
#include <conio.h>
/***********************
	Pentru fiecare automobil trebuie specificat: numarul de locuri, puterea (CP), marca, culoarea,
	anul fabricatiei.
***********************/
	//To do: declarati  o structura cu denumirea "automob" care sa defineasca specificatiile automobilului

/***********************
	In cadrul parcului auto se regasesc n automobile. Pentru a putea stoca informatiile despre cele n 
	automobile Bob trebuie sa aloce spatiu pentru n pozitii de tip auto in memorie. 
***********************/
	//To do: construiti o functie pentru alocarea a n pozitii la adresa indicata de un pointer de tip 
	//"automob*". 

void aloca(automob **autos, int n)
{
	//Corpul functiei de alocare

}

/***********************
	Toate specificatiile celor n automobile se regasesc in fisierul "autos.in". Pe prima linie a fisierului este
	scris numarul de automobile regasite in parc. Apoi, pe fiecare linie, se regasesc detaliile fiecarui 
	automobil in parte, separate prin spatii (locuri, puterea, marca, culoare, an_fabricatie). 
***********************/

	//To do: scrieti o functie care citeste dintr-un fisier numarul de automobile din parc, aloca spatiu pentru
	//n automobile si citeste apoi, pentru fiecare automobil in parte, specificatiile. 
void read_autos(char* filename, automob **A, int *n)
{
	//Corpul functiei de citire a datelor din fisier

}

/**********************
	Conform unor statistici interne, cele mai cerute automobile sunt cele cu 5 locuri. 
**********************/
	//To do: construiti o functie care afiseaza marca automobilelor cu 5 locuri

/**********************
	Bob are nevoie sa evalueze automobilele in functie de puterea motorului. Pentru aceasta 
	el se gandeste sa ordoneze descrescator automobilele inregistrate in parcul auto in functie
	de puterea motorului.
**********************/
	//To do: implementati o functie care sa ordoneze descrescator automobilele in functie de 
	//puterea motorului

	//To do: completati corpul functiei de afisare a tuturor informatiilor cu privire la automobilele
	//din parcul auto. Pentru fiecare automobil se vor afisa pe o linie specificatiile acestuia.
void print_autos(automob *A, int n)
{

}

void main()
{
	int n;
	automob *A;

	read_autos("autos.in", &A, &n);
	//To do: apelul functiei care afiseaza marca automobilelor cu 5 locuri

	//To do: apelul functiei de sortare a automobilelor
	
	print_autos(A, n);
	printf("\nPress any ke to continue...");
	_getch();

}




