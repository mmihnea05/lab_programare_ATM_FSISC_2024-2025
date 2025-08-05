
#include<stdio.h>
#include<math.h>
#define CRT_SECURE_NO_WARNINGS
int main() {
/*
	//I. instructiunea if

	//ex.1
	int x;

	scanf("%d", &x);
	if (x % 2 == 0) {
		printf("Numarul este par.");
	}
	else {
		printf("Numarul este impar");
	}

	//ex.2
	int a, b;
	scanf("%d %d", &a, &b);
	if (a > b) {
		printf("%d", a);
	}
	else {
		printf("%d", b);
	}

	//ex.3
	int a, b, c;
	scanf("%d %d %d", &a, &b, &c);
	if (a < b && a < c) {
		printf("%d", a);
	}
	else if (b < a && b < c) {
		printf("%d", b);
	}
	else if (c < a && c < b) {
		printf("%d", c);
	}

	//ex.4
	int a, b;
	scanf("%d", &a, &b);
	if (a == b) {
		printf("numerele sunt egale");
	}
	else if (a > b) {
		printf("a este mai mare decat b");
	}
	else if (a < b) {
		printf("b este mai mare decat a");
	}

	//ex.5
	char a;
	scanf("%c", &a);
	if ('a' <= a && a <= 'z' || 'A' <= a && a <= 'Z') {
		printf("caracterul dat este o litera");
	}
	else {
		printf("caracterul dat nu este o litera");
	}

	//ex.6
	int a, b, c;
	scanf("%d %d %d", &a, &b, &c);
	if (a == b && a == c) {
		printf("triunghi echilateral");
	}
	else if (a == b) {
		printf("triunghi isoscel");
	}
	else if (a == c) {
		printf("triunghi isoscel");
	}
	else if (b == c) {
		printf("triunghi isoscel");
	}
	else {
		printf("triunghi oarecare");
	}

	//II. instructiunea switch

	//ex.1
	int ziua_saptamanii;
	scanf("%d", &ziua_saptamanii);
	switch (ziua_saptamanii) {

	case 1:
		printf("luni");
		break;

	case 2:
		printf("marti");
		break;

	case 3:
		printf("miercuri");
		break;

	case 4:
		printf("joi");
		break;

	case 5:
		printf("vineri");
		break;

	case 6:
		printf("sambata");
		break;

	case 7:
		printf("duminica"); 
		break;

	}

	//ex.2
	int zi, luna, an;
	scanf("%d %d %d", &zi, &luna, &an);

	switch (luna) {
		
	case 1:
		printf("ianuarie");
		break;

	case 2:
		printf("februarie");
		break;

	case 3:
		printf("martie");
		break;

	case 4:
		printf("aprilie");
		break;

	case 5:
		printf("mai");
		break;

	case 6:
		printf("iunie");
		break;

	case 7:
		printf("iulie");
		break;

	case 8:
		printf("august");
		break;

	case 9:
		printf("septembrie");
		break;

	case 10:
		printf("octombrie");
		break;

	case 11:
		printf("noiembrie");
		break;

	case 12:
		printf("decembrie");
		break;
	}


	//III. instructiunea while

	//ex.1
	unsigned int x, ogl = 0;
	scanf("%d", &x);

	while (ogl) {

		ogl = ogl * 10 + x % 10;
		x /= 10;

	}

	printf("oglinditul este: %ui", ogl);

	//ex.2
	int contor = 0, n;
	scanf("%d", &n);

	while (n) {

		contor++;
		n /= 10;
	}

	printf("numarul n are %d cifre", contor);

	//ex.3 + 4
	int x, suma = 0;
	while (1) {
		scanf("%d", x);
		suma += x;
		if (x == 0) {
			break;
		}
	}

	printf("%d", suma);

	//IV. instructiunea do-while

    // do - while in loc de while

	//V. instructiunea for

	//ex.1
	
	int x;
	for (; ;) {
		scanf("%d", x);
		if (x == 0) {
			break;
		}
	}

	//ex.2
	int s = 0, i;

	for (i = 1; i <= 10; i++) {
		s += i;
	}

	printf("%d", s);

	//ex.3
	unsigned int x, n, p, i;
	scanf("%d %d", &x, &n);

	for (i = 1; i <= n; i++) {
		p = p * x;
	}

	printf("%d", p);


	//ex.4
	int x, div, ok = 0;
	scanf("%d", &x);

	for (int div = 1; div <= x; div++) {
		if (x % div == 0) {
			ok++;
		}
	}

	if (ok == 2) {
		printf("numarul este prim");
	}
	else {
		printf("numarul nu este prim");
	}

	//ex.5 + 6
	//metoda 1
	int n, div, i, ok = 0;
	scanf("%d", &n);

	for (i = 1; i <= n; i++) {

		for (div = 1; div <= i; div++) {
			if (i % div == 0) {
				ok++;
			}
		}
		if (ok == 2) {
			printf("%d ", i);
		}

		ok = 0;
	}

	//metoda 2

	int n, div, i, ok = 0;
	scanf("%d", &n);

	for (i = 1; i <= n; i++) {

		for (div = 2; div <= i / 2; div++) {
			if (i % div == 0) {
				ok++;
			}
		}
		if (ok == 0) {
			printf("%d ", i);
		}

		ok = 0;
	}
	


	//instructiunea goto

int n;
printf("Introduceti un numar natural (n >= 5): ");
scanf("%d", &n);

// Verificam daca n este mai mare sau egal cu 5
if (n < 5) {
	printf("Numarul introdus trebuie sa fie >= 5.\n");
	return 1; // Iesim din program daca n este invalid
}

int i = 0; // Initializam un contor

start: // Eticheta pentru instructiunea goto
if (i < n) { // Verificam daca i este mai mic decat n
	if (i != n / 2) { // Verificam daca i nu este n/2
		printf("%d\n", i); // Afisam numarul i
	}
	i++; // Incrementam contorul
	goto start; // Ne intoarcem la eticheta start
}


//Aprofundare

//ex.1
unsigned int n, max_cif = 0, contor = 0;
scanf("%d", &n);

while (n) {

	if (max_cif == n % 10) {
		contor++;
	}
	else if (max_cif < n % 10) {
		contor = 1;
		max_cif = n % 10;
	}

	n /= 10;
}

printf("%d %d", max_cif, contor);


//ex.2

int a, b, mask = 0, ok = 0, contor = 0;
scanf("%d %d", &a, &b);

mask = b;

while (a) {

	while (mask && ok == 0) {

		if (a % 10 < mask % 10) {
			ok = 1;
		}

		mask /= 10;
	}

	if (ok == 0) {
		contor++;
	}

	a /= 10;
	mask = b;
	ok = 0;

}

printf("%d", contor);


//ex.3
// abcd  n / 100 % 10 si n / 10 % 10
unsigned int n, nr1, nr2, sum = 0, prod = 1;
scanf("%d", &n);
nr1 = n / 10 % 10;
nr2 = n / 100 % 10;

if (n / 100 % 10 == n / 10 % 10) {
	while (n) {

		if ((n % 10) != nr1 && (n % 10) != nr2) {
			sum += n % 10;
		}

		n /= 10;
	}
	printf("%d", sum);
}
else {

	prod = nr1 * nr2;
	printf("%d", prod);
}


//ex.4
// 0 1 1 2 3 5 8 13 21 34

int n, a, b, c;
scanf("%d", &n);

a = 0;
b = 1;

if (n == 0) {
	printf("nr trb sa fie mai mare decat 0");
} else

if (n == 1) {
	printf("0 ");
}
else if (n == 2) {
	printf("0 1 ");
}
else {

	printf("0 1 ");

	for (int i = 3; i <= n; i++) {
		c = a + b;
		a = b;
		b = c;
		printf("%d ", c);
	}

}
*/
	return 0;
}

