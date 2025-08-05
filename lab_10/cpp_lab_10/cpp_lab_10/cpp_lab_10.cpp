#define _CRT_SECURE_NO_WARNINGS
#include<iostream>
using namespace std;
#include <conio.h>

/*********************************
1.	Bob verifica planurile unui apartament si este interesat sa afle suprafata totala
utila a apartamentului. Pentru a calcula mai rapid, el incearca sa dezvolte un program
modular in C ce cuprinde o functie care returneaza suprafata unei incaperi si o functie
care calculeaza suprafata totala a apartamentului. Ajutati-l pe Bob sa isi construiasca
aceste functii si sa afle valoarea suprafetei utile a apartamentului.
*********************************/
float room_area(float L, float l)
{
	//Functia returneaza suprafata unei camere cunoscand lungimea si latimea
	//To do: calcularea si returnarea ariei unei camere

	return L * l;

}

float total_area(int n)
{
	//To do: cititi dimensiunile fiecarei camere in parte,  calculati suprafata camerei folosind functia room_area si adaugati rezultatul la suprafata totala. 
	//Functia returneaza la final suprafata totala

	float L, l, supraf_totala = 0.0;
	int i = 1;

	while (i <= n) {

		printf("Introduceti lungimea si latimea camerei %d: ", i);
		scanf("%f", &L);
		scanf("%f", &l);
		
		supraf_totala += room_area(L, l);

		i++;
	}

	return supraf_totala;

}

void print_surfaces(float s[], int nof)
{
	//To do: implementati o functie care sa afiseze suprafetele apartamentelor prietenilor lui Bob.
	
	int i;
	for (i = 1; i <= nof; i++) {
		printf("Suprafata prietenului %d este: %f\n", i, s[i]);
	}


}

void suprafata_cu_balcon(float *area) {

	float supraf_balcon = 0.0;

	printf("Introduceti valoarea suprafetei balconului: ");
	scanf("%f", &supraf_balcon);

	*area = *area + supraf_balcon;

}

void supraf_medie(float* s, int nof) {

	int i, nr_camere;
	float sup_medie = s[0];

	printf("Numarul de prieteni ai lui Bob este: ");
	scanf("%d", &nof);

	for (i = 1; i <= nof; i++) {
		
		printf("Introduceti numarul de camere al apartamentului %d: ", i);
		scanf("%d", &nr_camere);

		s[i] = total_area(nr_camere);
		sup_medie += s[i];

	}

	printf("Suprafata medie a tuturor apartamentelor este: %.2f\n", sup_medie / (float)(nof + 1));

}

int codif_numar_apart(int numar_apartament) {

	if (numar_apartament) {
		return numar_apartament % 10 + codif_numar_apart(numar_apartament / 10);
	}
	else {
		return 0;
	}

}

int main()
{  
	int number_of_rooms;
	float area;
	printf("Cate incaperi sunt in apartament? ");
	scanf("%d", &number_of_rooms);
	area = total_area(number_of_rooms);
	printf("Suprafata utila este: %.2f \n", area);

	/*********************************
	2.	Studiind planurile apartamentului, Bob observa ca suprafata balconului nu
	este inclusa in suprafata utila totala a apartamentului.
		To do:  implementati o functie care ia ca parametru suprafata apartamentului calculata pana
			la acest punct ( float area), citeste valoarea suprafetei balconului si modifica
			valoarea suprafetei utile totale a apartamentului. Apelati functia din cadrul functiei main.
			In functia main se va afisa apoi noua valoarea suprafetei.
	*********************************/

	suprafata_cu_balcon(&area);
	printf("Suprafata utila cu balcon este: %.2f \n", area);

	/*********************************
	3.	Prietenii lui Bob afla de solutia implementata de Bob si ii propun sa calculeze si suprafetele
	apartamentelor lor si sa afle care este suprafata medie a tuturor locuintelor. Bob primeste de la prietenii
	lui planurile apartamentelor, avand notate, la fel ca si la el, doar dimensiunile lungimilor si latimilor pentru
	fiecare camera. Folosindu-se de functiile create anterior, Bob construieste un vector aferent fiecarui apartament,
	elementele din vector inregistrand valorile sprafetelor utile totale pentru fiecare apartament. Vectorul de
	suprafete si numarul de apartamente (prieteni) este deja declarat in functia main, mai jos.
		To do: implementati o functie care ia ca parametru vectorul de suprafete si numarul elementelor din vector
			   si calculeaza pentru fiecare element in parte valoarea suprafetei utile totale.
	*********************************/
	float s[100];
	int nof = 0; //numarul de prieteni (apartamente)
	s[0] = area;
	
	supraf_medie(s, nof);

	/********************************
		To do: implementati o functie cu prototipul void print_surfaces(float s[], int nof); care sa afiseze suprafetele
			   apartamentelor prietenilor lui Bob.
	*********************************/

	print_surfaces(s, nof);

	/********************************
	4.	Bob doreste sa isi codifice numarul apartamentului altfel fata de vecinii lui. El se gandeste sa transforme numarul
	apartamentului astfel: calculeaza suma tuturor cifrelor numarului curent al apartamentului, rezultatul obtinut devenind
	noul numar al apartamentului.
		To do: Implementati o functie recursiva care sa calculeze si sa returneze suma cifrelor unui numar natural primit ca parametru.
	*********************************/

	unsigned int numar_apartament;

	printf("Introduceti numarul apartamentului: ");
	scanf("%u", &numar_apartament);

	numar_apartament = codif_numar_apart(numar_apartament);

	printf("Numarul apartamentului codificat este: %u\n", numar_apartament);

	printf("Press any key to continue...");
	_getch();
	return 0;

}
