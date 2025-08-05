/*
 -------------------------------------------------------------------

   transformarea unui numar fractionar din baza 10 in baza 2
   virgula fixa : b7 b6 b5 b4 b3 b2 . b1 b0
   la partea intreaga se ia de jos in sus
   la partea fractionara se ia de sus in jos


   ex: numarul 2.5

   2.5 = 2.0 + 0.5

   2 : 2  = 1 , r = 0
   1 : 2 = 0  , r = 1

   0.5 * 2 = 1 , parte intreaga = 1, parte fractionara = 0 
   0 * 2 = 0 ,  parte intreaga = 0, parte fractionara = 0 


   deci 2.5 in b = 10 este 000010,10 in b = 2.
   
   transformarea unui numar fractionar reprez. in b = 2 in baza 10

   000010,10 = 1 * 2^1 + 1 * 2^-1 = 2 + 1/2 = 5/2 = 2.5 

   -----------------------------------------------------------------
 
   CC2(Cod Complement față de 2) - format pentru a reprezenta numerele negative

  pasul 1 : 3 in b = 10 este 00000011 in b = 2

  pasul 2 :**complementul lui 00000011 este 11111100

  pasul 3 : 11111100 + 1 = 11111101

  In concluzie, 11111101 este reprezentarea în CC2 a valorii -3.
   
   -----------------------------------------------------------------

   specificatori de format (format specifiers)

   %o - baza 8
   %x - baza 16
   %e, %E - tip float afisat in format exponential

   ------------------------------------------------------------------

   Exercitii:

 1) 110(2) = 1 * 2^2 + 1 * 2^1 + 0 * 2^0 = 4 + 2 = 6(10)
    6(10) = 6(16)

    11110110(2) = 2^7 + 2^6 + 2^5 +2^4 + 2^3 + 2^2 = 252(10)
    11110110(2) = 1111 0110 = F6(16)

   //1111(2) = 2^3 + 2^2 + 2^1 + 2^0 = 8 + 4  + 2 + 1 = 15(10)
   //0110(2) = 4 + 2 = 6

    15(10) = 1111(2) = F(16)

    15 : 2 = 7, r = 1
    7 : 2 = 3, r = 1
    3 : 2 = 1, r = 1
    1 : 2 = 0, r = 1

    125(10) = 1111101(2) = 7D(16)

    125 : 2 = 62, r = 1
    62 : 2 = 31, r = 0
    31 : 2 = 15, r = 1
    15 : 2 = 7, r = 1
    7 : 2 = 3, r = 1
    3 : 2 = 1, r = 1
    1 : 2 = 0, r = 1

    1111101(2) = 01111101(2) = 0111 1101 = 7D(16)

    10(16) = 1 * 16 + 0 = 16(10) = 10000(2)

    16 : 2 = 8, r = 0
    8 : 2 = 4, r = 0
    4 : 2 = 2, r = 0
    2 : 2 = 1, r = 0
    1 : 2 = 0, r = 1

    12A(16) = 12 * 16 + 10 * 16^0 = 202(10) = 11001010(2)

    202 : 2 = 101, r = 0
    101 : 2 = 50, r = 1
    50 : 2 = 25, r = 0 
    25 : 2 = 12, r = 1
    12 : 2 = 6, r = 0
    6 : 2 = 3, r = 0
    3 : 2 = 1, r = 1
    1 : 2 = 0, r = 1



   2)  3.75 = 3.00 + 0.75

    3 : 2 = 1, r = 1
    1 : 2 = 0, r = 1
    
    0.75 * 2 = 1.5 , partea intreaga = 1
    0.5 * 2 = 1, partea intreaga = 1
    0 * 2 = 0, partea intreaga = 0

    3.75(10) = 11.110(2)

    15.0625 = 15 + 0.0625

    15 : 2 = 7 , r = 1
    7 : 2 = 3, r = 1
    3 : 2 = 1, r = 1
    1 : 2 = 0 , r = 1

    0.0625 * 2 = 0,125, partea intreaga = 0
    0,125 * 2 = 0,25, partea intreaga = 0
    0,25 * 2 = 0,50, partea intreaga = 0
    0,5 * 2 = 1, partea intreaga = 1
    0 * 2 = 0, partea intreaga = 0

    15.0625(10) = 1111.00010(2)

    3) -5 in baza 2 (cu ajutorul metodei complementului fata de 2)

     5 : 2 = 2  r = 1
     2 : 2 = 1, r = 0
     1 : 2 = 0, r = 1

     5(10) = 00000101(2)

     complementul lui 00000101 este 11111010

     11111010 + 1 = 11111011 (raspuns final)

     -114 in baza 2
     114 : 2 = 57, r = 0
     57 : 2 = 28, r = 1
     28 : 2 = 14, r = 0
     14 : 2 = 7, r = 0
     7 : 2 = 3, r = 1
     3 : 2 = 1, r = 1
     1 : 2 = 0, r = 1

     114(10) = 01110010(2)

     complementul lui 01110010 este 10001101

     10001101 + 1 = 10001110 (raspuns final)


   ?? 4) formula virgula mobila : 
     (-1)^sign * 2^exponent * mantisa
    
       rasp chat gpt : 1.4 * 10^(-45)

      

     5) #include<stdio.h>

    int main() {

    int b_2, b_8, b_10, b_16;
    
    b_2 = 0b1010;
    b_8 = 012;
    b_10 = 10;
    b_16 = 0xA;

    printf("Valoare baza 2 : %d\n", b_2);
    printf("Valoare baza 8 : %d\n", b_8);
    printf("Valoare baza 10 : %d\n", b_10);
    printf("Valoare baza 16 : %d", b_16);
   


    return 0;
}

  6) #include<stdio.h>

int main() {

  //a
    int x, y, z, t;
    double e1, e2, e3;
    scanf("%d %d %d %d %lf %lf %lf", &x, &y, &z, &t, &e1, &e2, &e3);


//b
    float p;
    scanf("%f", &p);
    printf("%.2f\n%.3f", p, p);

//c

    int a, b, c;
    scanf("%d %d %d", &a, &b, &c);
    printf("   %d\n  %d\n %d ", a, b, c);


//d
     int b_10;
     scanf("%d", &b_10);

    printf("%d %o %x", b_10, b_10, b_10);
   
    return 0;
}

  7) #include<stdio.h>

    int main() {

    int a, b, c;
    scanf("%d %d %d", &a, &b, &c);

    printf("Baza 10 Baza 8  Baza 16\n");
    printf("%d\t%o\t%x\n", a, a, a);
    printf("%d\t%o\t%x\n", b, b, b);
    printf("%d\t%o\t%x", c, c, c);


    return 0;
}
  8) #include<stdio.h>

    int main() {

    int h, m, s;
    scanf("%d %d %d", &h, &m, &s);
    printf("%02d:%02d:%02d", h, m, s);


    return 0;
}



   9)#include<stdio.h>

    int main() {

    int x;
    scanf("%d", &x);

    printf("  %d\n", x / 100 % 10); 
    printf(" %d%d%d\n", x / 1000 % 10, x / 100 % 10, x / 10 % 10);
    printf(  "%d", x);
    return 0;
}



   10)  radian = radian * (180 grade / pi)

   #include<stdio.h>
   #define pi 3.1415926535

   int main() {

    float x;
    scanf("%f", &x);

    x = x * (float)(180 / pi);

    printf("%.3f", x);

    return 0;
}


   */


// #define for_i for(int i = 0; i < n; i ++) - se inlocuieste cu exact ce scrie dupa
/*
   #define SUM 2+8


*/

/* #include<stdio.h>
#define for_i for(int i = 0; i < n; i ++){printf("salut\n");}

int main() {

    int n;
    scanf("%d", &n);
    for_i;

    return 0;
}

*/















#include <stdio.h>
#include <conio.h>
#include <Windows.h>


/*********************************
Povestea acestui laborator este despre Bob.
Aceasta ajunge in mai multe situatii problematice, iar noi trebuie sa-l ajutam.
Tot ceea ce trebuie sa faceti este sa cititi comentariile din dreptul fiecarei functii si sa rezolvati cerintele.
*********************************/

//	DECLARATII DE MACRODEFINITII
#define PI 3.1415926535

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
    int val1_b10, val2_b10;
    int val1_b8, val2_b8;
    int val1_b16, val2_b16;

    //aici trebuie sa implementati citirea valorilor

    scanf("%d %d", &val1_b10, &val2_b10);
    scanf("%o %o", &val1_b8, &val2_b8);
    scanf("%x %x", &val1_b16, &val2_b16);

    //aici trebuie sa implementati afisarea tabelei de conversie

    printf("Baza 8\tBaza10\tBaza16\n");
    printf("0%o\t%d\t0x%02x\n", val1_b8, val1_b10, val1_b16);
    printf("0%o\t%d\t0x%02x\n", val2_b8, val2_b10, val2_b16);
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

    scanf("%f", &numar_real);
    scanf("%lf", &numar_precis);

    //aici implementati afisarea statisticilor

    printf("Primul numar:\n");
    printf("Partea intreaga:\t%d\n", (int)numar_real);
    printf("Format real:\t\t%.2f\n", numar_real);
    printf("Format stiintific:\t%e\n", numar_real);
    printf("Format scurt:\t\t%.1f\n\n", numar_real);

    printf("Al doilea numar:\n");
    printf("Partea intreaga:\t%d\n", (int)numar_precis);
    printf("Format real:\t\t%.2lf\n", numar_precis);
    printf("Format stiintific:\t%e\n", numar_precis);
    printf("Format scurt:\t\t%.1lf\n", numar_precis);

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
    int nr_produse = 0, rest = 0;

    //To do:

    //declaratii de variabile
    int banane, mere, napolitane, piersici;
    int pret_cumparaturi = 0b0001000100110100, bani = 0x1234;


    //citirea informatiilor sau 'hardcodarea' acestora
    banane = 15;
    mere = 0b100;
    napolitane = 0x1f;
    piersici = 045;


    //calcularea celor doi parametri ( nr_produse si rest )
    nr_produse = nr_produse + banane + mere + napolitane + piersici;
    rest = bani - pret_cumparaturi;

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
    int grade = 0, minute = 0, secunde = 0;
    float part_frac_grade, part_frac_minute;
    

    printf("Cati radiani trebuie sa converteasca Bob? ");
    scanf_s("%f", &radiani);

    //aici trebuie sa completati cu rezolvarea
    grade = (int)(radiani * (180.0 / PI));
    part_frac_grade = (float)(radiani * 180.0 / PI) - grade;

    minute = (int)(part_frac_grade * 60);
    part_frac_minute = (float)(part_frac_grade * 60) - minute;

    secunde = (int)(part_frac_minute * 60);
    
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


