#include<stdio.h>
#include<math.h>

//functie pentru exercitiul 37

int s_div(int n) {

	int sum = 0, div;
	for (div = 1; div <= n / 2; div++) {
		if (n % div == 0) {
			sum += div;
		}
	}

	return sum;
}



int main() {

	//ex.1
	/*
	int n;
	scanf("%d", &n);

	if (n) {
		printf("numar diferit de 0");
	}
	else {
		printf("numarul nu este diferit de 0");
	}
	*/

	//ex.2
	/*
	int n;
	scanf("%d", &n);
	if (n % 2 == 0) {
		printf("numarul este par");
	}
	else {
		printf("numarul este impar");
	}
	*/

	//ex.3
	/*
	int a, b;
	scanf("%d %d", &a, &b);
	if (a > b) {
		printf("%d", a);
	}
	else {
		printf("%d", b);
	}
	*/

	//ex.4
	/*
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
	*/

	//ex.5
	/*
	int a, b;
	scanf("%d %d", &a, &b);

	if (a == b) {
		printf("numerele sunt egale");
	}
	else if (a > b) {
		printf("a este mai mare decat b");
	}
	else if (a < b) {
		printf("b este mai mare decat a");
	}
	*/

	//ex.6
	/*
	char c;
	scanf("%c", &c);

	if ('a' <= c && c <= 'z' || 'A' <= c && c <= 'Z') {
		printf("caracterul dat este o litera");
	}
	else {
		printf("caracterul nu este o litera");
	}
	*/

	//ex.7
	/*
	int a, b, c;
	scanf("%d %d %d", &a, &b, &c);
	if (a == b && a == c) {
		printf("triunghi echilateral");
	}
	else if (a == b && a != c || a == c && a != b || b == c && b != a) {
		printf("triunghi isoscel");
	}
	else {
		printf("triunghi oarecare");
	}
	*/

	//ex.8
	/*
	int zi;
	scanf("%d", &zi);

	switch (zi) {
	case 1:
		printf("luni");

	case 2:
		printf("marti");

	case 3:
		printf("miercuri");

	case 4:
		printf("joi");

	case 5:
		printf("vineri");

	case 6:
		printf("sambata");

	case 7:
		printf("duminica");

	default:
		printf("eroare");
	}
	*/

    //ex.9 - facut

    //ex. 10 
 /*
int zi, luna, an;
scanf("%d %d %d", &zi, &luna, &an);

if ((an % 4 == 0 && an % 100 != 0 || an % 100 == 0 && an % 400 == 0) && luna == 2) {
	printf("29");
}
else {
	switch (luna) {
	case 1:
		printf("31");
		break;

	case 2:
		printf("28");
		break;

	case 3:
		printf("31");
		break;

	case 4:
		printf("30");
		break;

	case 5:
		printf("31");
		break;

	case 6:
		printf("30");
		break;

	case 7:
		printf("31");
		break;

	case 8:
		printf("31");
		break;
	case 9:
		printf("30");
		break;
	case 10:
		printf("31");
		break;
	case 11:
		printf("30");
		break;
	case 12:
		printf("31");
		break;

	default:
		printf("luna incorecta");
		break;
	}
}

*/

  //ex.11
/*
int n, ogl = 0;
scanf("%d", &n);

while (n) {

	ogl = ogl * 10 + n % 10;
	n /= 10;

}
printf("%d", ogl);
*/

   //ex.12
/*
int n, contor = 0;
scanf("%d", &n);

while (n) {
	contor++;
	n /= 10;
}

printf("%d", contor);
*/

    //ex.13
/*
int n, ok = 1, div;
scanf("%d", &n);

for (div = 2; div <= n / 2 && ok == 1; div++) {
	if (n % div == 0) {
		ok = 0;
	}
}

if (ok == 1) {
	printf("numar prim");
}
else {
	printf("numar neprim");
} 2 3 5 7 
*/

     //ex.14
/*
int ok = 1, div, i = 2, s = 0, cont = 0;
while (cont < 10) {
	for (div = 2; div <= i / 2 && ok == 1; div++) {
		if (i % div == 0) {
			ok = 0;
		}
	}

	if (ok) {
		s += i;
		cont++;
	} 


	ok = 1;
	i++;
}

printf("%d", s);
*/

     //ex.15
/*
int n, div, ok = 1, i;
scanf("%d", &n);

for (i = 2; i < n; i++) {
	for (div = 2; div <= i / 2 && ok == 1; div++) {
		if (i % div == 0) {
			ok = 0;
		}
	}

	if (ok == 1) {
		printf("%d ", i);
	}

	ok = 1;
}
*/

    //ex.16
/*
unsigned int n, fact = 1;
scanf("%d", &n);

while (n != 1) {
	
	fact *= n;
	n--;

}

printf("%d", fact);
*/

      //ex.17
/*
int a, b, i, contor = 0;
scanf("%d %d", &a, &b);

for (i = a; i <= b; i++) {
	if (i % 2 == 0) {
		contor++;
	}
}

printf("%d", contor);
*/

      //ex.18
/*
int n, x, max = 0;
scanf("%d", &n);

while (n) {

	scanf("%d", &x);
	if (x > max) {
		max = x;
	}
	n--;
}

printf("%d", max);
*/

      //ex.19
/*
int n, contor = 0;
float x, suma = 0;
scanf("%d", &n);
contor = n;

while (n) {

	scanf("%f", &x);
	suma += x;
	n--;
}

printf("%.2f", suma / contor);
*/

        //ex. 20
/*
int a, b;
char operatie;
scanf("%d %d %c", &a, &b, &operatie);

switch (operatie) {
case '+':
	printf("%d", a + b);
	break;

case '-':
	printf("%d", a - b);
	break;

case '*':
	printf("%d", a * b);
	break;

case '/':
	printf("%d", a / b);
	break;

case '%':
	printf("%d", a % b);
	break;

default:
	printf("operator inexistent");

}
*/

    //ex.21
/*
int a, b, i;
scanf("%d %d", &a, &b);

for (i = a; i <= b; i++) {
	if (i % 5 == 0) {
		printf("%d ", i);
	}
}
*/

      //ex.22
/*
short x;
int fact = 1;

//format specifier for short : %hu !!!

while (1) {
scanf("%hu", &x);

if (x) {

	while (x) {
		fact *= x;
		x--;
	}
}
else {
	break;
}
printf("%d\n", fact);
fact = 1;

}
*/

      //ex.23
/*
int x, i;

while (1) {

	scanf("%d", &x);
	if (x >= 1 && x <= 170) {
		break;
	}

}

int y;

while (1) {

	scanf("%d", &y);
	if (y >= 1 && y <= x) {
		break;
	}

}

int fact1 = 1, fact2 = 1;
int retinex = x, retiney = y;
while (x) {
	fact1 *= x;
	x--;
}

while (y) {
	fact2 *= y;
	y--;
}

printf("%d %d\n", fact1, fact2);

// aranj de n luate cate k = n fact supra (n-k) fact

int fact3 = 1;
int var = 0;
var = retinex - retiney;

while (var) {

	fact3 *= var;
	var--;

}

printf("%d\n", fact1 / fact3);

int fact4 = 1;
y = retiney;

while (y) {

	fact4 *= y;
	y--;

}

printf("%d", fact1 / (fact3 * fact4));

*/

     //ex.24
/*
unsigned int n, p, x, ok = 0;
scanf("%d %d", &n, &p);

while (n && ok == 0) {

	scanf("%d", &x);

	if (x % p == 0) {
		ok = 1;
		break;
	}

	n--;
}

if (ok == 1) {
	printf("exista multiplii in cele n valori citite");
}
else {
	printf("nu exista multiplii in cele n valori citite");
}
*/

      //ex.25
// ax^2 + b^x + c = 0, a dif de 0, 
//cazuri : delta = 0, delta > 0
/*
int a, b, c;
scanf("%d %d %d", &a, &b, &c);

int delta;
int x1, x2;
delta = b * b - 4 * a * c;

if (delta == 0) {
	x1 = -b / (2 * a);
	x2 = -b / (2 * a);

	printf("%d %d", x1, x2);
}
else if (delta > 0) {
	x1 = (-b + sqrt(delta)) / (2 * a);
	x2 = (-b - sqrt(delta)) / (2 * a);

	printf("%d %d", x1, x2);
}
else if (delta < 0) {
	printf("x1, x2 nu apartin multimii numerelor reale");
}
*/

      //ex.26
/*
float x, y, z;
float semiper, heron;
scanf("%f %f %f", &x, &y, &z);

if (x + y > z || y + z > x || x + z > y) {
	printf("numerele pot fi laturile unui triunghi\n");
	semiper = (x + y + z) / 2;
	heron = sqrt(semiper * (semiper - x) * (semiper - y) * (semiper - z));
	printf("%.2f", heron);
}
else {
	printf("numerele nu poti fi laturile unui triunghi");
}
*/

      //ex.27
/*
int n, x, y, contor = 0;

scanf("%d", &n);

while (n) {

	scanf("%d %d", &x, &y);

	if (x % y == 0) {
		contor++;
	}


	n -= 1;
}

printf("%d", contor);
*/

       //ex.28
/*
int index = 0;
char s = 0;

while (index < 128) {

	printf("%c - %d  ",index, s);
	s++;
	index++;
	printf("%c - %d\n", index, s);
	index++;
	s++;

}
*/

        //ex.29
/*
unsigned int n, a, b;
scanf("%d", &n);

a = n - 1;
b = n - 1;

while (b) {

	if (a % b == 0) {
		printf("(%d, %d)\n", a, b);
	}


	b--;
}
*/


      //ex.30
/*
char ch;
scanf("%c", &ch);

int decimal_value;

if (ch >= '0' && ch <= '9') {
	decimal_value = ch - '0';
}
else if (ch >= 'a' && ch <= 'z') {
	decimal_value = ch - 'a' + 10;

}
else if (ch >= 'A' && ch <= 'Z') {
	decimal_value = ch - 'A' + 10;
}
else {
	printf("Caracter invalid!");
	return 0;
}


printf("Valoarea numerica in baza 10 este: %d\n", ch);
*/


         //ex.31
/*
 int m, n, r;
scanf("%d %d", &m, &n);

while (n) {

	r = m % n;
	m = n;
	n = r;

}

printf("cel mai mare divizor comun dintre m si n este %d", m);
*/

         //ex.32
/*
int n, p, q, i = 0;
scanf("%d %d %d", &n, &p, &q);

int scanduri_rosii = 1, scanduri_albastre = 1, scanduri_nevopsite = 0;
int c_rosii = 0, c_albastre = 0, c_violet = 0;

while (scanduri_rosii <= n || scanduri_albastre <= n) {

	if (scanduri_rosii <= n) {
		c_rosii++;
	}

	if (scanduri_albastre <= n) {
		c_albastre++;
	}

	scanduri_rosii *= p;
	scanduri_albastre += q;

}

scanduri_rosii = 1, scanduri_albastre = 1;

while (scanduri_rosii <= n) {

	while (scanduri_albastre <= n) {

		if (scanduri_rosii == scanduri_albastre) {
			c_violet++;
		}
		else {
			scanduri_nevopsite++;
		}

		scanduri_albastre += q;

	}

	scanduri_rosii *= p;
}

printf("%d\n%d\n%d\n%d\n", scanduri_nevopsite, c_rosii, c_albastre, c_violet);
*/

      //ex.33
/*
int n;
scanf("%d", &n);
int a = 1, b = 1, c, i;
if (n == 1) {
	printf("1");
}
else if (n == 2) {
	printf("1");
}
else {

	for (i = 3; i <= n; i++) {
		c = a + b; 
		a = b;
		b = c;

	}
	printf("%d", c);
}*/

      //ex.34
// ex : 3 + 3 = 6; 3 + 11 = 14
/*
     n = 10
	 prime : 2, 3, 5, 7, 11, ...
	 nr pare pana la 10 care sunt > 3 : 4, 6, 8, 10
	 4 = 2 + 2
	 6 = 2 + 3
	 8 = 3 + 5
	 10 = 5 + 5

	 ----> adevarat

*/

/*
unsigned int VMax, a = 2, b = 2, div = 0, ok = 0;
scanf("%u", &VMax);

for (a = 2; a <= VMax; a++) {

	ok = 0;

	for (div = 2; div <= a / 2; div++) {
		if (a % div == 0) {
			ok = 1;
			break;
		}
	}

	if (ok == 0) {
		
		for (b = 2; b <= VMax; b++) {
			
			ok = 0;

			for (div = 2; div <= b / 2; div++) {
			
				if (b % div == 0) {
					ok = 1;
					break;
				}
			}

			if (ok == 0 && (a + b) % 2 == 0 && (a + b) <= VMax) {
			printf("%u + %u = %u este numar par\n", a, b, a + b);
		    }
		 
			if ((a + b) > VMax) {
				break;
			}
		}
		
	}
	
}

    */


     //ex.35
/*
int numar_note, secv_note, index = 1, cont = 0, cont_max = 0, ant_nota;

scanf("%d", &numar_note);
scanf("%d", &ant_nota);

while (index < numar_note) {

	scanf("%d", &secv_note);

	if (ant_nota < secv_note) {
		cont++;
	}
	else {

		cont++;

		if (cont > cont_max) {
			cont_max = cont;
		}

		cont = 0;
	}

	ant_nota = secv_note;
	index++;
}

cont++;

if (cont > cont_max) {
	cont_max = cont;
}


printf("%d", cont_max);
*/


     //ex.36
/*

int x, max1 = -1, max2 = -1, y;

scanf("%d", &x);

y = x;

while (x) {
	
	if (x % 10 > max1) {
		max2 = max1;
		max1 = x % 10;
	}
	else if (x % 10 > max2) {
		max2 = x % 10;
	}

	x /= 10;
}

x = 0;

if (y % 10 == max1 && y / 10 % 10 == max2) {
	x = max2 * 10 + max1;
}
else if (y % 10 == max2 && y / 10 % 10 == max1) {
	x = max1 * 10 + max2;
}
else if (y / 100 % 10 == max1 && y / 10 % 10 == max2) {
	x = max1 * 10 + max2;
}
else if (y / 100 % 10 == max2 && y / 10 % 10 == max1) {
	x = max2 * 10 + max1;
}
else if (y / 100 % 10 == max1 && y % 10 == max2) {
	x = max1 * 10 + max2;
}
else if (y / 100 % 10 == max2 && y % 10 == max1) {
	x = max2 * 10 + max1;
}

printf("%d", x);
*/
    //ex.37

int a, b, contor = 0;

for (a = 1; contor < 3; a++) {

	b = s_div(a);

	if (a < b && s_div(b) == a) {

		printf("(%d, %d)\n", a, b);
		contor++;

	}

}
     

       //ex. 38
/*
int x, contor = 0, y;

while (1) {

	scanf("%u", &x);

	if (x == -1) {
		printf("program finalizat");
		break;
	}
	else {

		y = x;
		while (y) {

			if (y % 10 == 0) {
				contor++;
			}

			y /= 10;
		}

		printf("cifra 0 apare de %u ori in numarul %u\n", contor, x);
	}

	contor = 0;
}

*/


      //ex.39
/*
unsigned int n, x, index = 0;
scanf("%d", &n);

while (index < n) {

	scanf("%d", &x);
	
	if (x / 100 % 10 && x / 1000 % 10 == 0) {

	}
	else {
		printf("nu toate numerele citite au exact 3 cifre");
		return 0;
	}


	index++;
}

printf("toate numerele citite au exact 3 cifre");
*/


       //ex.40

/*
unsigned int n, c = 0;
scanf("%d", &n);



while (n > 10) {
	 
	while (n) {

		c += n % 10;
		n /= 10;

	}

	n = c;
	c = 0;
}

printf("%d", n);

*/
	return 0;
}



    
