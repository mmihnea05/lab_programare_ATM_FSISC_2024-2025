#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <Windows.h>
#include <WinBase.h>
#include <conio.h>
#include <time.h>

//dimensiunile chenarului
#define DIM_X 20
#define DIM_Y 10

#define CHR_STANGA_SUS 201
#define CHR_STANGA_JOS 200
#define CHR_DREAPTA_SUS 187
#define CHR_DREPTA_JOS 188
#define CHR_BARA_VERTICALA 186
#define CHR_BARA_ORIZONTALA 205

int viteza_x = 0, viteza_y = 1;
int x_nou = 15, x_vechi = 15;
int y_nou = 5, y_vechi = 5;



//Functie folosita pentru a ascunde cursorul. Acesta deranjeaza vizual in timpul jocului.
void hidecursor()
{
	HANDLE consoleHandle = GetStdHandle(STD_OUTPUT_HANDLE);
	CONSOLE_CURSOR_INFO info;
	info.dwSize = 100;
	info.bVisible = FALSE;
	SetConsoleCursorInfo(consoleHandle, &info);
}


//Functie care muta cursorul la pozitia x,y in consola
void gotoXY(int x, int y)
{
	COORD coord = { x, y };

	SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}


//afiseaza chenarul initial
void afiseaza_chenar()
{
	//system va executa o comanda ( cmd )
	//comanada cls va curata ecranul
	system("cls");


	//aici incepe efectiv afisarea ecranului
	printf("%c", CHR_STANGA_SUS);//coltul din stanga-sus
	for (int i = 0; i < DIM_X; i++) //afiseaza latura de sus
		printf("%c", CHR_BARA_ORIZONTALA);
	printf("%c\n", CHR_DREAPTA_SUS);//coltul din dreapta sus


	//To do 1a: afisati barele din stanga si din dreapta
	for (int i = 0; i < DIM_Y; i++) {
		printf("%c", CHR_BARA_VERTICALA); // Bara din stânga
		for (int j = 0; j < DIM_X; j++)
			printf(" "); // Spațiu gol între bare
		printf("%c\n", CHR_BARA_VERTICALA); // Bara din dreapta
	}
	printf("%c", CHR_STANGA_JOS);//coltul stanga jos


	for (int i = 0; i < DIM_X; i++) //afiseaza latura de jos
		printf("%c", CHR_BARA_ORIZONTALA);

	//To do 1b: afisati coltul din dreapta jos
	printf("%c", CHR_DREPTA_JOS);
	
	
}

//verifica daca a fost pierdut jocul
bool joc_pierdut(int x, int y)
{

	if (x < 1 || x > DIM_X)
		return true;

	if (y < 1 || y > DIM_Y)
		return true;

	return false;
}


void verificari()
{
	//To do 3: implementati o solutie prin care bila sa nu iasa din chenar.

	int ok = 0;

	srand(time(NULL));

	if (x_nou < 1 || x_nou > DIM_X) {

		x_nou = rand() % 20;
		y_nou = rand() % 10;
		
		while (x_nou == 0) {
			x_nou = rand() % 20;
		}

		while (y_nou == 0) {
			y_nou = rand() % 10;
		}
	}

	if (y_nou < 1 || y_nou > DIM_Y) {
		x_nou = rand() % 19;
	    y_nou = rand() % 9;

		while (x_nou == 0) {
			x_nou = rand() % 19;
		}

		while (y_nou == 0) {
			y_nou = rand() % 9;
		}

	}


}

void meniu_initial()
{
	printf("Buna ziua. Va rugam sa introduceti valorile pentru vectorul de miscare.\n");
	printf("Valorile sunt fac parte din {-1,0,1}.\n");
	printf("Formatul este urmatorul: Axa_OX Axa_OY\n");
	scanf("%d %d", &viteza_x, &viteza_y);
}

void main()
{
	meniu_initial();

	//vezi functia afiseaza_chenar pentru To do 1
	afiseaza_chenar();
	hidecursor();

	while (!joc_pierdut(x_nou, y_nou))
	{
		//To do 2: Decomentati sectiunea de mai jos

		

		x_nou = x_vechi + viteza_x;
		y_nou = y_vechi + viteza_y;

		verificari();

		gotoXY(x_vechi, y_vechi);
		printf(" ");

		gotoXY(x_nou, y_nou);
		printf("o");

		x_vechi = x_nou;
		y_vechi = y_nou;

		Sleep(100);
	}

	gotoXY(x_vechi, y_vechi);//sterge bila
	printf(" ");

	gotoXY(DIM_X / 2 - 6, DIM_Y / 2);//se deplaseaza cursorul pentru afisarea mesajului
	printf("Joc pierdut!");

	_getch();
}