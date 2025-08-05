#define _CRT_SECURE_NO_WARNINGS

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


void main()
{
	int v[10];
	int n = 5;
	int *p = v;
	for (int i = 0; i < n; i++)
	{
		printf("Elementul %d:", i);
		scanf("%d", p+i);    //scanf("%d", &v[i])
	}
	printf("\nValorile citite sunt  ");
	for (int i = 0; i < n; i++)
	{
		printf("%d ", *(p + i));
		
	}
		
	_getch();
}


