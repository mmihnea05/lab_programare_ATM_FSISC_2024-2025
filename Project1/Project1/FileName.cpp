#define _CRT_SECURE_NO_WARNIGNS

#include<stdio.h>
#include<stdlib.h>;
#include<string.h>
#include"var.h"
#include"struct.h"

typedef struct {

	int nr_paine;
	int nr_sare;
	int nr_fructe;
	int nr_legume;

}produse;

void defineste_produse(produse* prod_mama) {

	prod_mama->nr_paine = 2;
	prod_mama->nr_sare = 5;
	prod_mama->nr_fructe = 10;
	prod_mama->nr_legume = 23;
}


void main() {

	x++;
	printf("%d\n", x);

	Point pct1, pct2;

	pct1 = { 2.3, 4.5 };
	pct2 = { 3.4, 6.7 };

	printf("%.2f %.2f\n", pct1.x, pct2.y);

	produse prod_mama;

	defineste_produse(&prod_mama);

	printf("%d\n", prod_mama.nr_fructe);

	char *s = _strdup("salut");
	printf("%c", s[4]);

	free(s);


}