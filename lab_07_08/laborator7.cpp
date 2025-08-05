#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <Windows.h>
#include <WinBase.h>
#include <conio.h>


/* Fiind nostalgic, Bob vrea sa readuca la viata jocul 'Snake'.
Pentru aceasta, trebuie sa-l ajutati pe Bob, ca pornind de la acest */
//dimensiunile chenarului
#define DIM_X 10
#define DIM_Y 20

#define CHR_STANGA_SUS 201
#define CHR_STANGA_JOS 200
#define CHR_DREAPTA_SUS 187
#define CHR_DREAPTA_JOS 188
#define CHR_BARA_VERTICALA 186
#define CHR_BARA_ORIZONTALA 205

#define CHR_CORP_SARPE '*'

#define for_i for(int i=0;i<DIM_X;i++)
#define for_j for(int j=0;j<DIM_Y;j++)

char scena[DIM_X][DIM_Y];

int lungime_sarpe;
int sarpe_x[20];
int sarpe_y[20];
int viteza_x = 0;
int viteza_y = 1;
int prag_viteza = 1;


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

void initializeaza_scena()
{
	//to do 0: initializeaza matricea cu ' '(spatiu)

	//seteaza barele orizontale (sus si jos)
	for_j
		scena[0][j] = scena[DIM_X-1][j] = CHR_BARA_ORIZONTALA;


	//seteaza barele verticale (stanga si dreapta)
	for_i
		scena[i][0] = scena[i][DIM_Y-1] = CHR_BARA_VERTICALA;


	//seteaza colturile chenarului
	scena[0][0] = CHR_STANGA_SUS;
	scena[0][DIM_Y-1] = CHR_DREAPTA_SUS;
	scena[DIM_X-1][0] = CHR_STANGA_JOS ;
	scena[DIM_X-1][DIM_Y-1] = CHR_DREAPTA_JOS;	

}

void afiseaza_scena()
{
	system("cls");

	//To do 1: afiseaza scena impreuna cu sarpele
		
}

void pozitioneaza_sarpe()
{
	for (int i = 0; i < lungime_sarpe; i++)
		scena[sarpe_x[i]][sarpe_y[i]] = CHR_CORP_SARPE;
}

void curata_scena()
{
	//To do 2: 'curata' tot chenarul
	//Acest lucru se realizeaza prin completarea cu ' '(spatiu) in interiorul matricii
	
}

void initializeaza_joc()
{
	//aceasta functie seteaza lungimea sarpelui
	//si ii initializeaza pozitia
	lungime_sarpe = 3;

	sarpe_x[0] = DIM_X / 2;
	sarpe_y[0] = DIM_Y / 2;

	sarpe_x[1] = DIM_X / 2;
	sarpe_y[1] = DIM_Y / 2 - 1;

	sarpe_x[2] = DIM_X / 2;
	sarpe_y[2] = DIM_Y / 2 - 2;
}

void calculeaza_pozitia_sarpelui(int x, int y)
{
	//aceasta functie calculeaza unde ar trebui sa fie localizate noile puncte ale sarpelui
	//atentie, nu le si deseneaza pe ecran.
	//Modificarile vor fi salvate in cei doi vectori, sarpe_x si sarpe_y
	for (int i = lungime_sarpe-1 ; i>0 ; i-- )
	{
		sarpe_x[i] = sarpe_x[i - 1];
		sarpe_y[i] = sarpe_y[i - 1];
	}

	sarpe_x[0] += x;
	sarpe_y[0] += y;

}

bool joc_pierdut()
{
	//To do 3: verifica daca jocul a fost pierdut
	return false;
}

void verifica_tastele()
{
	char ch;
	if (_kbhit())
	{
		ch = _getch();
		switch (ch)
		{
		case 'a':
			viteza_x = 0;
			viteza_y = -1;
			break;
		case 'd':
			viteza_x = 0;
			viteza_y = 1;
			break;
		case 'w':
			viteza_x = -1;
			viteza_y = 0;
			break;
		case 's':
			viteza_x = 1;
			viteza_y = 0;
			break;
		}
	}
}

void main()
{
	/* To do 4:
	Verificati functionalitatea jocului si aduceti corectari unde considerati necesar.
	Modificati portiuni de cod/valori de variabile si intelegeti impactul acestora 
	*/

	hidecursor();
	initializeaza_scena();
	initializeaza_joc();

	while (!joc_pierdut())
	{
		curata_scena();
		pozitioneaza_sarpe();
		calculeaza_pozitia_sarpelui(viteza_x, viteza_y);
		afiseaza_scena();
		
		for (int i = 0; i < 10000/prag_viteza; i++)
		{
			verifica_tastele();//daca sunt apasate tastele wasd se modifica directia de deplasare a sarpelui
			Sleep(0.1);
		}
	}//sfarsitul buclei principale a programului


	//Afisarea mesajului de final in cazul pierderii jocului.
	curata_scena();
	afiseaza_scena();

	gotoXY(DIM_X/3,DIM_Y/4);//se deplaseaza cursorul pentru afisarea mesajului
	printf("Joc pierdut!");

	_getch();


	/* To do 5-7: adaugati pe rand urmatorele functionalitati
	5) prin apasarea unor taste, sarpele isi va schimba viteza
	
	6) sarpele poate trece prin pereti - in acesta caz jocul
	este pierdut doar daca sarpele "se mananca singur".
	Atentie la desenarea chenarului.

	7) in chenar apare si un fruct, pe care sarpele il poate manca.
	Atunci cand mananca un fruct, sarpele creste cu o unitate.
	*/
}

