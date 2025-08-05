#include <stdio.h>
#include <conio.h>
#include <Windows.h>


/*********************************
Povestea acestui laborator este despre Bob. 
Aceasta ajunge in mai multe situatii problematice, iar noi trebuie sa-l ajutam. 
Tot ceea ce trebuie sa faceti este sa cititi comentariile din dreptul fiecarei functii si sa rezolvati cerintele.
*********************************/

//	DECLARATII DE MACRODEFINITII
#define PI 3.14

//	DECLARATII DE FUNCTII
void baze_de_numeratie();
void format_stiintific();
void cumparaturi();
void convertor_radiani_grade();
void print_menu();

// FUNCTIA PRINCIPALA A PROGRAMULUI - nu aveti nimic de facut in aceasta functie
void main()
{
	char option = 0;

	do 
	{
		print_menu();
		option = _getch();
		printf("\n\n");
		switch (option)
		{
		case '0':
			exit(0);
			break;
		case '1':
			printf("********Baze de numeratie*******\n\n");
			baze_de_numeratie();
			break;
		case '2':
			printf("********Format stiintific*******\n\n");
			format_stiintific();
			break;
		case '3':
			printf("********Cumparaturi*******\n\n");
			cumparaturi();
			break;
		case '4':
			printf("********Convertor*******\n\n");
			convertor_radiani_grade();
			break;
		}

		printf("\n\nApasa spatiu pentru a continua:");
		while (_getch() != ' ') {}

	} while (option != '0');

}


/******************************
Bob are nevoie de ajutor pentru a obtine rapid informatii
legate de conversii in diferite baze de numeratie

Pentru aceasta, vor fi introduse de la tastatura 6 numere, astfel:
	2 in baza 10, 2 in baza 8 si 2 in baza 16
Acestea vor fi afisate in toate cele trei baze de numeratie, aliniate astfel:

Baza 8		Baza 10		Baza 16
06			6			0x06
010			8			0x08
02			2			0x02
017			15			0x0F

*******************************/
void baze_de_numeratie()
{
	int val1_b10,	val2_b10;
	int val1_b8 ,	val2_b8 ;
	int val1_b16,	val2_b16 ;

	//aici trebuie sa implementati citirea valorilor


	//aici trebuie sa implementati afisarea tabelei de conversie

}

/***********************
Pentru a rezolva mai usor problemele de fizica, Bob are nevoie
de un program care sa il ajute sa converteasca numerele reale in diferite formate.

Programul functioneaza astfel:
Primul numar va fi citit in format obisnuit ( [parte intreaga].[parte fractionara] ) - ex. 2.7
Al doilea numar va fi citit in format stiintific (mantisa/exponent)	- ex. 3.92e+2

Dupa citire vor fi afisate o serie de statistici, astfel:
Primul numar:
Partea intreaga:	6
Format real:		6.10	(cu strict 2 zecimale exacte)
Format stiintific:	6.100000e+00
Formatul scurt:		6.1

Al doilea numar:
Partea intreaga:	6
Format real:		6.10	(cu strict 2 zecimale exacte)
Format stiintific:	6.100000e+00
Formatul scurt:		6.1
***********************/

void format_stiintific()
{
	float  numar_real;
	double numar_precis;

	//aici implementati citirea numerelor

	//aici implementati afisarea statisticilor

}

/******************************
Bob este trimis la cumparaturi de tatal lui, care ii lasa 0x1234h lei.
Lista de cumparaturi este urmatoarea: (prin y/x vom nota y in  baza x)
	15/10 banane	(15 in baza 10)
	100/2 mere		(100 in baza 2)
	1f/16 napolitane
	45/8  piersici

Vanzatorul ii spune lui Bob ca toate cumparaturile lui costa 0001000100110100/2 lei

To do:
Dupa cumpararea produselor, Bob trebuie sa stie 2 lucuri pentru a verifica tranzatia:
	1. Numarul total de produse pe care trebuie sa pe primeasca
	2. Care este restul pe care trebui sa-l primeasca

*******************************/
void cumparaturi()
{
	int nr_produse=0, rest=0;
	
	//To do:

	//declaratii de variabile

	//citirea informatiilor sau 'hardcodarea' acestora

	//calcularea celor doi parametri ( nr_produse si rest )

	printf("Bob trebuie sa primeasca %d produse si %d lei rest.\n", nr_produse, rest);
}

/*******************************
Bob este un copil dinamic, deci prin urmare ii place foarte mult sa iasa in parc. Din acest motiv,
el nu vrea sa petreaca prea mult timp facandu-si temele de la matematica.
Pentru a termina mai repede, Bob isi propune implementarea unui convertor radiani-grade.
What we have:
	putem citi valoarea in radiani
	formula pentru conversie radiani - grade ( 1rad = 180/PI => x rad = x * 180/PI )
	1g = 60 min
	1min = 60 sec

To do:
	Aplicati formula astfel incat sa obtineti conversia din radiani, in grade,minute si secunde

*******************************/
void convertor_radiani_grade()
{
	float radiani;
	int grade=0, minute=0, secunde=0;

	printf("Cati radiani trebuie sa converteasca Bob? ");
	scanf_s("%f", &radiani);

	//aici trebuie sa completati cu rezolvarea

	printf("Bob a aflat ca %.2f radiani inseamna %do %d' %d\"", radiani, grade, minute, secunde);
}

void print_menu()
{
	system("cls");
	
	printf("0. Exit\n");
	printf("1. Declaratii de variabile - baze de numeratie\n");
	printf("2. Convertor format stiintific\n");
	printf("3. Bob face cumparaturi\n");
	printf("4. Bob automatizeaza temele - Convertor radiani-grade\n");
	printf("Introduceti optiunea dorita:");
}