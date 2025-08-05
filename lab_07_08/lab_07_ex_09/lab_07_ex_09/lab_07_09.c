#define _CRT_SECURE_NO_WARNINGS
#include<stdio.h>

void vector_de_numere(int v_numar[10], int numar) {

	int i = 9;

	while (numar) {

		v_numar[i] = numar % 10;
		i--;
		numar /= 10;

	}

}



void suma_numere(int nr_a[10], int nr_b[10], int nr_c[10]) {

	int index, ok = 0;

	

	for (index = 9; index >= 0; index--) {

		if (nr_a[index] + nr_b[index] > 9) {

			nr_c[index] = (nr_a[index] + nr_b[index]) % 10;
			nr_a[index - 1]++;

		}
		else {
			nr_c[index] = nr_a[index] + nr_b[index];
		}

	}

}

void diferenta_numere(int nr_a[10], int nr_b[10], int nr_d[10]) {

	int index;

	for (index = 9; index >= 0; index--) {
		if (nr_a[index] >= nr_b[index]) {
			nr_d[index] = nr_a[index] - nr_b[index];
		}
		else {
			
			nr_d[index] = nr_a[index] + 10 - nr_b[index];
			nr_a[index - 1]--;
		}
	}
		

	


}



void afisare_numar_c(int nr_c[10], int var) {

	int i;

	for (i = 0; i < 10; i++) {
		if (nr_c[i]) {
			var = i;
			break;
		}
	}

	printf("Suma numerelor a si b este: ");

	for (i = var; i < 10; i++) {
		printf("%d", nr_c[i]);
	}

}


void afisare_numar_d(int nr_d[10], int cpya, int cpyb) {

	int i, contor = 0, diferenta = 0;

	diferenta = cpya - cpyb;

	while (diferenta) {

		contor++;
		diferenta /= 10;

	}

	printf("Diferenta numerelor a si b este: ");

	for (i = 10 - contor; i < 10; i++) {
		printf("%d", nr_d[i]);
	}

}


void catul_lui_a_la_k(int nr_a[10], int a, int k) {

	int index, var = 0;
	int deimpartit = 0, rezultat = 0;


	for (index = 0; index < 10; index++) {

		if (nr_a[index]) {
			var = index - 1;
			break;
		}

	}

	while (nr_a[var] / k == 0 && var < 10) {

		deimpartit = deimpartit * 10 + nr_a[var];
		var++;
        
	}

	while (deimpartit / k) {

    rezultat = rezultat * 10 + (deimpartit / k);
    deimpartit = deimpartit - (rezultat * k);

	if (deimpartit < k && var < 10) {
		deimpartit = deimpartit * 10 + nr_a[var];
	}
	else if (deimpartit < k && var > 9) {
		printf("\nCatul impartirii numarului a la k este: %d", rezultat);
		break;
	}
	
	}

}

int main() {

	int a, b, i, var = 0;
	int nr_a[10], nr_b[10], nr_c[10], nr_d[10];
	int cpya, cpyb;
	int k;

	printf("Introduceti valoarea a: ");
	scanf("%d", &a);
    printf("Introduceti valoarea b: ");
	scanf("%d", &b);
	printf("Introduceti valoarea k: ");
	scanf("%d", &k);

	cpya = a;
	cpyb = b;

	for (i = 0; i < 10; i++) {
		nr_a[i] = 0;
		nr_b[i] = 0;
		nr_d[i] = 0;
	}

	vector_de_numere(nr_a, a);
	vector_de_numere(nr_b, b);


    suma_numere(nr_a, nr_b, nr_c);
	afisare_numar_c(nr_c, var);

	a = cpya;
	b = cpyb;

	printf("\n");
	
	vector_de_numere(nr_a, a);
	vector_de_numere(nr_b, b);

	diferenta_numere(nr_a, nr_b, nr_d);
	afisare_numar_d(nr_d, cpya, cpyb);
	
	a = cpya;

	vector_de_numere(nr_a, a);

	catul_lui_a_la_k(nr_a, a, k);

	return 0;
}
