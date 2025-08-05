#define _CRT_SECURE_NO_WARNINGS


/*
ex. 1
#include<stdio.h>
#include<math.h>

int main () {
    


	unsigned int x, n;
	scanf("%d %d", &x, &n);

	x = x << n;

	printf("%d", x);
	
	return 0;
}
// x = 3 -- > 00000011  n = 2   --- > x dupa shiftare este 12
*/



/*

ex.2
#include<stdio.h>

int main() {

	unsigned int x, n;
	scanf("%d %d", &x, &n);

	x = x >> n;

	printf("%d", x);

	return 0;
}
*/



/*


	unsigned char x = 010;
	//reprezentat in binar, x este 0b00001000
	
	
	if (x % 1 == 0) {
		printf("numarul este par");
	}

	//daca LSB este 1 atunci numarul este impar
	//daca LSB este 0 atunci numarul este par

	x = x << 7;
	x = x >> 7;
	if (x == 0) {
		printf("numarul este par");
	}


*/


#include<stdio.h>
#include<math.h>

void ex1(unsigned int x, unsigned int n) {
	x = x << n;
	printf("%d\n", x);

}

void ex2(unsigned int x, unsigned int n) {
	x = x >> n;
	printf("%d\n", x);
}

void ex3(unsigned int x) {
	if (x & 1) {
		printf("numarul este impar\n");
	}
	else {
		printf("numarul este par\n");
	}
}

void ex4(unsigned int x, unsigned int n) {

	int rezultat = (x & (1 << n));
	if (rezultat == 0) {
		printf("%d\n", rezultat);
	}
	else {
		printf("bitul n nu este 0\n");
	}
//	00001000
//	00001001
}

void ex5(unsigned int x, unsigned int n) {
	x = x & ~(1 << n);
	printf("%d\n", x);
}
//00001001
//11110111
//x = 00000001

void ex6(unsigned int x, unsigned int n) {

	x = x | (1 << n);
	printf("%d\n", x);

}
/*
   vr sa fac 1 bitul 4, deci n = 4
   x = 00000101 - 5 in baza 10
   1 << n - 000010000
   x = x | (1 << n)
   x = 00010101

*/

void ex7(unsigned int x, unsigned int n) {
	x = x ^ (1 << n);
	printf("%d\n", x);
}

/*
   fie n = 2, n = 3
        x = 00000101 - 5 in baza 10
   1 << 3 - 00001000
   x = x ^ (1 << n)
   x = 00001101
       10000000

*/

void ex8_met1(unsigned int x) {
	
	int y;
	y = ~x;
	printf("%d\n", y);


}

void ex8_met2(unsigned int x) {
	int y = x ^ 0xFFFF;  // Inversăm toți biții din x
	printf("%d\n", y);   // Afișăm rezultatul lui y, nu x
}




/*
 F = 15 = 1111 in baza 2
*/

int main() {

	unsigned int x, n;
	scanf("%d %d", &x, &n);

	ex1(x, n);
	ex2(x, n);
	ex3(x);
	ex4(x, n);
	ex5(x, n);
	ex6(x, n);
	ex7(x, n);
	ex8_met1(x);
	ex8_met2(x);

	return 0;
}