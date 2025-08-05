#define _CRT_SECURE_NO_WARNINGS
#define SIZE 101

#include <stdio.h>
#include <conio.h>

/* Realizati pe rand urmatoarele functionalitati:
1. Citirea si afisarea unui vector de n elemente, fara utilizarea indexarii
2. Interschimbarea a 2 variabile, fara a utiliza efectiv variabilele, ci 2 pointeri catre acestea
3. Interschimbarea a 2 vectori
4. Modificarea valorii unei variabile declarate in functia main, fara sa fie utilizata variabila
respectiva, dar nici un pointer catre aceasta.
	- Hint: poate fi folosit un pointer catre alta variabila, declarata tot in main
5. Pentru o valoare intreaga (ex. 0xDEADBEEF).
afisati cei 4 octeti de memorie, in ordinea in care acestia apar in memorie
*/

/*
void main()
{
	int v[10];
	int n = 5;
	int* p = v;
	for (int i = 0; i < n; i++)
	{
		printf("Elementul %d:", i);
		scanf("%d", p + i);    //scanf("%d", &v[i])
	}
	printf("\nValorile citite sunt  ");
	for (int i = 0; i < n; i++)
	{
		printf("%d ", *(p + i));

	}

	_getch();
}
*/


//ex. 1
/*
int main() {


	int v[SIZE];
	int* p = v;
	int n, i;

	printf("Introduceti dimensiunea vectorului: ");
	scanf("%d", &n);
	printf("Introduceti elementele vectorului:\n");


	for (i = 0; i < n; i++) {
		scanf("%d", p + i);
	}

	
	printf("Elementele vectorului sunt: ");

	for (i = 0; i < n; i++) {
		printf("%d ", *(p + i));
	}
  

	return 0;
}
*/


//ex.2
/*
int main() {

	int a, b;
	int* p1;
	int* p2;

	printf("Introduceti prima variabila (a) : ");
	scanf("%d", &a);
	printf("Introduceti a doua variabila (b) : ");
	scanf("%d", &b);

	p1 = &a;
	p2 = &b;

	*p1 = *p1 + *p2;
	*p2 = *p1 - *p2;
	*p1 = *p1 - *p2;


	printf("Valorile interschimbate sunt: a = %d, b = %d", a, b);

	return 0;
}
*/


//ex.3
/*
int main() {

	int a[SIZE], b[SIZE];
	int index, temp;
	int n;

	printf("Introduceti dimensiunea vectorului: ");
	scanf("%d", &n);

	printf("Introduceti elementele din vectorul a: \n");

	for (index = 0; index < n; index++) {
		scanf("%d", a + index);
	}

	printf("Introduceti elementele din vectorul b: \n");

	for (index = 0; index < n; index++) {
		scanf("%d", b + index);
	}

	

	for (index = 0; index < n; index++) {
		
		temp = *(a + index);
		*(a + index) = *(b + index);
		*(b + index) = temp;

	}

	printf("Vectorii interschimbati sunt:\n");

	for (index = 0; index < n; index++) {
		printf("%d ", *(a + index));
	}

	printf("\n");

	for (index = 0; index < n; index++) {
		printf("%d ", *(b + index));
	}

	return 0;
}
*/


//ex.4
/*
int main() {

	int x = 10;   
	int y = 5;   
	int* ptr = &y;

	*(ptr - 1) = 20;

	printf("Valoarea lui x modificata este: %d", x);

	return 0;
}
*/

//ex.5

int main() {

	unsigned int value = 0xDEADBEEF;
	unsigned char* ptr = (unsigned char*)&value;

	printf("Octetii in memorie sunt: ");

	for (int i = 0; i < 4; i++) {
		printf("%0X ", *(ptr + i));
	}

	printf("\n");



	return 0;
}