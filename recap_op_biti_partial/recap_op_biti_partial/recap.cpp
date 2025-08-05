#define _CRT_SECURE_NO_WARNINGS

#include<stdio.h>

/*
int inmultire(int a, int b) {

	int rezultat = 0;

	while (b) {

		if (b & 1) {
			rezultat = rezultat + a;
		}

		a = a << 1;
		b = b >> 1;
	}

	return rezultat;
}

int scadere(int a, int b) {

	b = ~b + 1;

	//efectuam adunarea lui a cu complementul lui b

	while (b) {

		int carry = (a & b) << 1;
		a = a ^ b;
		b = carry;

	}

	return a;

}

void ex1() {

	int x, e;

	printf("Introduceti numarul x: ");
	scanf("%d", &x);

	printf("Introduceti exponentul e: ");
	scanf("%d", &e);

	int rezultat = 1;


  while (e) {


	  if (e & 1) {
		  rezultat = inmultire(rezultat, x);
	  }
	  
	  x = inmultire(x, x);

	  e = e >> 1;

	}

	printf("Rezultatul este : %d", rezultat);
	printf("\n");
}

void ex2() {

	unsigned int n;
	int c = 0;

	printf("Introduceti numarul n: ");
	scanf("%d", &n);

	while (n && c <= 1) {

		if (n & 1) {
			c++;
		}

		n = n >> 1;

	}

	if (c == 1) {
		printf("Numarul este o putere a lui 2.\n");
	}
	else {
		printf("Numarul nu este o putere a lui 2.\n");
	}
}

void ex3() {

	int x, y;

	printf("Introduceti numarul x: ");
	scanf("%d", &x);

	printf("Introduceti numarul y: ");
	scanf("%d", &y);

	while (y) {

		int carry = (x & y) << 1;
		x = x ^ y;
		y = carry;

	}

	printf("Adunarea celor doua numere este: %d\n", x);

}

void ex4() {

    int a, b;

	printf("Introduceti numarul a: ");
	scanf("%d", &a);

	printf("Introduceti numarul b: ");
	scanf("%d", &b);

	// formula de calcul a complementului fata de 2

	b = ~b + 1;

	while (b) {

		int carry = (a & b) << 1;
		a = a ^ b;
		b = carry;


	}

	printf("Diferenta celor doua numere este: %d\n", a);

}

void ex5() {

	int x, n;

	printf("Introduceti numarul x: ");
	scanf("%d", &x);

	printf("Introduceti numatul n: ");
	scanf("%d", &n);

	int npy = n, c = 0;

	// sau putem verifica altfel daca n este putere a lui 2 : n & (n - 1) == 0 !!

	while (npy) {
		if (npy & 1) {
			c++;
		}
		npy = npy >> 1;
	}

	if (c == 1) {
		printf("Restul impartirii numarului x la n este: %d\n", x & (n - 1));
	}
	else {

		while (x >= n) {
			x = scadere(x, n);
		}
		printf("Restul impartirii numarului x la n este: %d\n", x);

	}


}
*/
int main() {
/*
    ex1();
	ex2();
	ex3();
  	ex4();
	ex5();
	*/

	
	int x = 5;
	unsigned char *p = (unsigned char*) & x;
	double var = 3.14;
	unsigned char ch[5] = { 'm','a','s','h','a' };

	while (p <= &ch[5]) {

		printf("0x%x ", *p);
		p = p + 1;
	}

	

	return 0;
}