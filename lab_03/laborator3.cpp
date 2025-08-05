#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

/*
De aceasta data, Bob doreste sa implementeze un joc.
Primul la care se gandeste este "Ghiceste numarul".
Regulile sunt urmatoarele:
	La rularea programului, va fi generat un numar din intervalul [0,100]
	Acest numar nu este cunoscut de catre utilizator.
	Acesta va trebui sa introduca un numar de la tastatura.
	Dupa aceasta actiune, programul va raspunde cu una dintre variantele:
		1) Felicitari! Ai ghicit numarul!
		2) Numarul introdus este MAI MARE. Mai incearca.
		3) Numarul introdus este MAI MIC. Mai incearca.

	Parcurgeti programul si implementati functionalitatile specificate prin //To do:

	Dupa implementarea jocului, rezolvati exercitiile mentionate in laborator.
*/

#define MSG_FOUND "Felicitari! Ai ghicit numarul!"


void main()
{
	int numar_ascuns = 45;
	int numar_introdus;

	//To do 5: Realizati generarea aleatorie a numarului ascuns

	//To do 6: Asigurati-va ca numarul introdus este cuprins in intervalul [0,100]

	/*To do 7: Introduceti o noua functionalitate:
	Utilizatorul va avea dreptul sa introduca maximum 10 numere.
	In cazul in care acesta nu reuseste sa ghiceasca numarul dupa 10 incercari, jocul se va incheia.
	*/

	do 
	{
		printf("\nNumarul incercat:");

		//To do 1: citirea numarului introdus

		if (numar_ascuns > numar_introdus)
			//To do 2: afisarea sirului aferent
		
		if (numar_ascuns < numar_introdus)
			//To do 3: afisarea sirului aferent

	} while (numar_ascuns!=numar_introdus);

	//To do 4: afisarea mesajului de felicitare
}

/*

To do 8: Modificati programul astfel incat sa specifice care este primul bit eronat.
Numarul este considerat ca avand o lungime de 8 biti.

Exemplu: Numarul ascuns este 5 (0000 0101)

Daca numarul introdus ar fi  6 (0000 0110)
Ar fi afisat mesajul: Bitul eronat este 0 (adica al 0-lea bit)

Apoi este introdus 7(0000 0111)
Va fi afisat: Bitul eronat este 1 (adica bitul cu ordinul 1)

In final, va fi introdusa valoarea 5.
Va fi afisat: Felicitari! Ai ghicit numarul!

*/


5 : 2 = 2, r = 1
2 : 2 = 1, r = 0
1 : 2 = 0, r = 1

6 : 2 = 3, r = 0
3 : 2 = 1, r = 1
1 : 2 = 0, r = 1

5(10) = 101(2)
6(10) = 110(2)