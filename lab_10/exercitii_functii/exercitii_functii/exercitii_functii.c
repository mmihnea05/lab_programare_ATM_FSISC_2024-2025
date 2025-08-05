#define _CRT_SECURE_NO_WARNINGS
#define SIZE 101

#include<stdio.h>
#include<stdbool.h>

void min_max();

void medie_aritmetica();

void afisare_tablou();

bool prim();

void calculeaza_k_si_c();

int poz_max_vector();

void muta_max();

int sign_x();



void ex1() {

	int v[SIZE] = { 0 };
	int i, n;
	int min, max;
	int ma = 0;

	printf("Introduceti numarul n: ");
	scanf("%d", &n);

	for (i = 0; i < n; i++) {
		scanf("%d", &v[i]);
	}

	
	min_max(v, n, &min, &max);

	printf("Valoarea minima din tablou este: %d\n", min);
	printf("Valoarea maxima din tablou este: %d\n", max);

	medie_aritmetica(v, n, &ma);

	printf("Media aritmetica a elementelor vectorului este: %d\n", ma);

	printf("Tablou afisat este: ");
    
	afisare_tablou(v, n);

	printf("\n");

}

void ex2() {

	int n;
	int nr;

	printf("Introduceti numarul n: ");
	scanf("%d", &n);

	

	if (prim(n)) {
		printf("Numarul este prim.\n");
	}
	else {
		printf("Numarul nu este prim.\n");
	}

}

void ex3() {
	
	int n;
	int i, j;
	bool ok = 0;

	printf("Introduceti numarul n: ");
	scanf("%d", &n);

	printf("Descompunerea numerelor pare mai mici decat n conform cerintei este:\n");

	n--;
	
	while (n > 1) {

		if (n % 2 == 0) {

			for (i = 2; i <= n && ok == false; i++) {

				if (prim(i)) {

					for (j = i; j <= n && ok == false; j++) {
						if (prim(j) && i + j == n) {
							ok = true;
							printf("numarul %d este egal cu : %d + %d\n", n, i, j);
							break;
						}
					}

				}
			}
		}

		ok = false;
		n--;
	}

}

void ex4() {

	int a, b;
	int k, c;

	printf("Introduceti numarul a: ");
	scanf("%d", &a);

	printf("Introduceti numarul b: ");
	scanf("%d", &b);

	calculeaza_k_si_c(a, b, &k, &c);

	printf("Numerele k si c sunt: %d %d\n", k, c);

}

void ex5() {

	int n, d = 2, p = 0;

	printf("Introduceti numarul n: ");
	scanf("%d", &n);

 	printf("%d = ", n);

	while (n != 1) {

		while (n % d == 0) {
			n /= d;
			p++;
		}

		if (p > 0) {
			printf("%d^%d * ", d, p);
		}

		p = 0;
		d++;

	}

	printf("\b\b \n ");
	
}

void ex6() {

	int v[SIZE] = {1, 3, 5, 5,3, 25, 64, 2, 6};
	int n = 9;

	int poz = poz_max_vector(v, n, &poz);

	printf("Pozitia valorii maxime dintr-un vector este: %d\n", poz);
	
}

void ex7() {

	int v[SIZE] = { 0 }, n;
	int i, cn;

	printf("Introduceti numarul n: ");
	scanf("%d", &n);

	cn = n;

	printf("Introduceti elementele vectorului: ");

	for (i = 0; i < n; i++) {
		scanf("%d", &v[i]);
	}

	while (cn) {
		muta_max(v, cn);
		cn = cn - 1;
	}

	printf("Vectorul ordonat este: ");

	for (i = 0; i < n; i++) {
		printf("%d ", v[i]);
	}

	printf("\n");
}

void ex8() {

	int x;

	printf("Introduceti numarul x: ");
	scanf("%d", &x);

	printf("%d", sign_x(x));

}

int main() {

  //  ex1();
	//ex2();
	//ex3();
	//ex4();
	ex5();
	//ex6();
	//ex7();
	//ex8();
	return 0;
}





void min_max(int* v, int n, int* min, int* max) {

	int i;

	*min = v[0];
	*max = v[0];

	for (i = 0; i < n; i++) {

		if (v[i] < *min) {
			*min = v[i];
		}

		if (v[i] > *max) {
			*max = v[i];

		}
	}


}

void medie_aritmetica(int* v, int n, int* ma) {

	int i, sum = 0;

	for (i = 0; i < n; i++) {
		sum += v[i];
	}

	*ma = sum / n;

}

void afisare_tablou(int* v, int n) {

	int i;

	for (i = 0; i < n; i++) {
		printf("%d ", v[i]);
	}

}

bool prim(int n) {

	int div;

	for (div = 2; div < n; div++) {
		if (n % div == 0) {
			return 0;
		}
	}

	return 1;

}

void calculeaza_k_si_c(int a, int b, int* k, int* c) {

	*k = 0;
	*c = a;

	if (b <= 1 || a <= 0 || a % b) {
		printf("b nu este divizor valid pentru a.\n");
		return;
	}

	while (*c % b == 0) {
		*c = *c / b;
		(*k)++;
	}

}

int poz_max_vector(int v[SIZE], int n, int *poz) {

	int i, max = v[0];

	for (i = 0; i < n; i++) {
		if (v[i] > max) {
			max = v[i];
			*poz = i;
		}
	}

	return *poz;
}

void muta_max(int* v, int n) {

	int max = v[0], poz_max = 0;
	int i, aux;

	for (i = 0; i < n; i++) {
		if (v[i] > max) {
			max = v[i];
			poz_max = i;
		}
	}

	aux = v[poz_max];
	v[poz_max] = v[n - 1];
	v[n - 1] = aux;
}

int sign_x(int x) {

	if (x < 0) {
		return -1;
	}
	else if (x == 0) {
		return 0;
	}
	else {
		return 1;
	}
	 
}