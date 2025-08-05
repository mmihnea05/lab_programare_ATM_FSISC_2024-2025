#define _CRT_SECURE_NO_WARNINGS

#include<stdio.h>
#include<windows.h>
#include<time.h>
#include<string.h>


int main() {
/*
    pe 32 de biti (x86), tipul de date pointer ocupa 4 octeti
    
    double d, * pd;

    printf("%lu\n", sizeof(d));
    printf("%lu", sizeof(pd));



    int a = 1, b = 2;
    float x;
    x = a / *&b;
    x = (float) (a / b);

    printf("%.2f", x);
*/

  /*
    const int x = 2, y = 3;
    *(int *)&x = 8; // schimba valoarea lui x in memorie
    printf("%d", x);

*/

    /*
    int x = 0b10110010;
    char mask = 0b00000010;
    char mask1 = 0b00111111;

    mask = mask & x;
    mask = mask >> 1;

    mask1 = mask1 & x;
    
    x = x >> 6;
    x = x ^ mask;
    x = x << 6;
    x = x ^ mask1;

    printf("0x%x", x);
   
 
 
    int x, a = 10;
   srand(time(NULL));
    while (a) {
 
        x = rand() % (10 + 1 - 5) + 5;
     
        printf("%d\n", x);
        a--;

 }
 
    //[5,10]
    
 */ 
    /*

    int x = 0x12345678;

    char* octet = (char*)&x;
    char mask = 0b0;

   

    mask = mask ^ *octet;
    
    mask = mask >> 4;
    *octet = *octet << 4;

    *octet = *octet ^ mask;

    printf("0x%x", x);
    */

    /*
    char a, b = 'p';

    scanf("%c", &a);
    
    char* pb = &b;
 
    pb = pb - (32 / sizeof(char));
   
    *pb = 'l';

    const char * p = &a;

    p = &b;

    printf("0x%x,", p);

    */

    // modificare variabila a fara sa accesez variabila a sau adresa variabilei a
    /*
    int a = 10;
    int b = 2;

    int* p = &a;
    int* q = &b;
   
    
    q = q - (32/ sizeof(int));

    *q = 0xAAAA;

    printf("0x%x\n", p);
    printf("0x%x", q);
    */

char s[6] = "Mihnea";

char* p;
p = &s[6];

while (p != &s[0]) {

    *(p) = *(p - 1);
    p = p - 1;
}

	return 0;
}

/*
 
 7 = 0111
 8 = 1000

  
 0111 1000 --- > 1000 0111

 0000 0000

 mask = 0111 0000

 0000 0111

 octet = 1000 0000


*/ 