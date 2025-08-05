#define _CRT_SECURE_NO_WARNINGS
#define SIZE 101

#include<stdio.h>
#include<stdlib.h>
#include<stdbool.h>

bool palindrom(int nr) {

	int i, c = 0;
	int nrcpy = nr;
	int ogl = 0;

	while (nrcpy) {
		ogl = ogl * 10 + nrcpy % 10;
		nrcpy /= 10;
	}
	
	if (nr == ogl) {
		return true;
	}
	else {
		return false;
	}
	
}

void ex5() {

	int v[SIZE] = { 0 };
	int n, k;
	int i;
	int ant, li, ls, contor = 0;
	bool ok = 0;

	printf("Introduceti numarul n: ");
	scanf("%d", &n);

	if (n > 99 || n < 1) {
		printf("Numarul introdus este prea mare.");
		exit(1);
	}

	printf("Introduceti numarul k: ");
	scanf("%d", &k);

	printf("Introduceti cele n numere: ");
	for (i = 0; i < n; i++) {
		scanf("%d", &v[i]);
	}

	ant = v[0];
	li = 0;

	for (i = 1; i < n; i++) {

		if (v[i] > ant) {
			contor++;
		}
		else {
			contor++;
			ls = i - 1;
			if (contor == k) {
				ok = 1;
				printf("Secventa de lungime k este: ");
				for (i = li; i <= ls; i++) {
					printf("%d ", v[i]);
				}
				break;
			}

			li = i + 1;
			ls = 0;
			contor = 0;
		}

		ant = v[i];
	}

	if (v[i] > ant) {
		contor++;
	}
	else {
		contor++;
		ls = i - 1;
		if (contor == k) {
			ok = 1;
		}
		else {

			li = i + 1;
			ls = 0;
			contor = 0;
		}
	}

	

	if(ok == false){
		printf("Nu exista nicio secventa de lungime k in sir care sa respecte cerinta!");
	}

	printf("\n");

}

void ex7() {

	int v[SIZE] = { 0 };
	int n;
	int i;

	printf("Introduceti numarul n: ");
	scanf("%d", &n);

	if (n > 99 || n < 1) {
		printf("Numarul introdus este prea mare.");
		exit(1);
	}

	printf("Introduceti cele n numere: ");

	for (i = 0; i < n; i++) {
		scanf("%d", &v[i]);
	}
	
	int li;
	int limax, lsmax;
	int contor = 0, max = 0;
	int ant;
	bool nr = false;

	for (i = 0; i < n && nr == false; i++) {
		nr = palindrom(v[i]);
		li = i;
		if (nr) {
			ant = v[i];
			break;
		}

	}

	if (nr == 0) {
		printf("Nu exista secvente palindromice!");
		exit(1);
	}
	

	for (i = li + 1; i < n; i++) {

		nr = palindrom(v[i]);
	
		if (nr != 0 && ant == v[i - 1]) {
			contor++;
			ant = v[i];
		}
		else {
			if (contor + 1 > max) {
				max = contor + 1;
				limax = li;
				lsmax = i - 1;
			}

			
			contor = 0;
			
			if (nr) {
				ant = v[i];
				li = i;
			}
			else {
				ant = -1;
			}

		}

	}
	
	if (contor + 1 > max) {
		max = contor + 1;
		limax = li;
		lsmax = i - 1;
	}
	
	printf("Secventa maxima palindromica este: ");
	for (i = limax; i <= lsmax; i++) {
		printf("%d ", v[i]);
	}

	printf("\n");
}

void ex8() {

	unsigned int n;
	int v[SIZE] = { 0 };
	int i, j;
	int ma;
	bool exista = false;

	printf("Introduceti numarul n: ");
	scanf("%d", &n);

	printf("Introduceti valoarea mediei aritmetice: ");
	scanf("%d", &ma);

	printf("Introduceti cele n numere: ");
	for (i = 0; i < n; i++) {
		scanf("%d", &v[i]);
	}

	int medie_aritm = 0;
	int limax = 0, lsmax = 0;
	int max = 0;
	int k;


	for (i = 0; i < n - 1; i++) {
		for (j = i + 1; j < n; j++) {

			for (k = i; k <= j; k++) {
				medie_aritm += v[k];
			}

			medie_aritm = medie_aritm / ((j - i) + 1);
			printf("%d\n", medie_aritm);
			if (medie_aritm == ma) {
				if ((j - i) + 1 > max) {
					max = j - i + 1;
					exista = true;
					limax = i;
					lsmax = j;
				}
			}

			medie_aritm = 0;

		}

	}


	if (exista == true) {
		printf("Cea mai lunga secventa care are valoarea medie aritmetice declarate este: ");
		for (i = limax; i <= lsmax; i++) {
			printf("%d ", v[i]);
		}
	}
	else {
		printf("Nu exista secventa care sa indeplineasca cerinta!");
	}

	printf("\n");
}

int main() {

 	ex5();
	ex7();
	ex8();

	return 0;
}