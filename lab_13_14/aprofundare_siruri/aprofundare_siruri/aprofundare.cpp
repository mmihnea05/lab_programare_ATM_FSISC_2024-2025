#define _CRT_SECURE_NO_WARNINGS
#define SIZE 51
#define parola_corecta "Mihnea"

#include<stdio.h>
#include<string.h>
#include<stdbool.h>
#include<stdlib.h>


void replace(char* text, char c1, char c2) {

	int i, lungime = strlen(text);
	
	for (i = 0; i < lungime; i++) {
		if (text[i] == c1) {
			text[i] = c2;
		}
	}

}

void del(char* text) {

	int i;
	
	for (i = 0; i < strlen(text) - 1; i++) {
		while (text[i] == ' ' && text[i + 1] == ' ') {
			strcpy(text + i, text + i + 1);
		}
	}
}

void solve(char* text) {

	int i;
	int lungime = strlen(text);

	for (i = 0; i < lungime; i++) {
		if (strchr(" !?", text[i])) {
			replace(text, text[i], ' ');
		}
	}

	del(text);
}

void decrypt(char* text, int k) {

	int i;
	int lungime = strlen(text);

	for (i = 0; i < lungime; i++) {
		if (strchr(" ?.,!:", text[i]) == 0) {

			if (text[i] - k >= 97) {
				text[i] = text[i] - k;
			}
			else {
				text[i] = (122 - (text[i] - k)) + 96;
			}

		}
	}

}

void citire_parola(char* parola, int maxlen) {
	
	int i = 0;
	char c;

	printf("Introduceti parola: ");
	while (1) {

		c = getchar();

		if (c == '\n') {
			parola[i] = '\0';
			break;
		}

		if (i < maxlen - 1) {
			parola[i++] = c;
			putchar('*');
		}

	}
	printf("\n");
}


void ex1() {

	char s1[SIZE], s2[SIZE];
	int i, lungime;


	printf("Introduceti primul nume: ");
	fgets(s1, SIZE, stdin);

	s1[strlen(s1) - 1] = '\0';
    lungime = strlen(s1);

	for (i = 0; i < lungime; i++) {
		if (s1[i] == ' ') {
			break;
		}
	}

	s2[0] = '\0';
	strcat(s2, s1 + i + 1);
	s1[i] = '\0';
	strcat(s2, " ");
	strcat(s2, s1);

	printf("Forma numelui modificata este: %s\n", s2);

}

void ex2() {

	char s[SIZE], aux, sir_nou[SIZE];
	int i, j, lungime, m = 0;

	sir_nou[0] = '\0';

	printf("Introduceti sirul: ");
	fgets(s, SIZE, stdin);

	s[strlen(s) - 1] = '\0';
	lungime = strlen(s);


	for (i = 0; i < lungime - 1; i++) {
		for (j = i + 1; j < lungime; j++) {
			if (s[i] > s[j]) {
			    aux = s[i];
				s[i] = s[j];
				s[j] = aux;
			}
		}
	}

	aux = '\0';

	for (i = 0; i < lungime; i++) {
		if (aux != s[i]) {
			sir_nou[m] = s[i];
			m++;
		} 
		aux = s[i];
	}

	sir_nou[m] = '\0';

	printf("Sirul de caractere distincte este: %s\n", sir_nou);

}

void ex3() {

	char s1[SIZE], s2[SIZE];

	printf("Introduceti primul sir: ");
	fgets(s1, SIZE, stdin);

	printf("Introduceti al doilea sir: ");
	fgets(s2, SIZE, stdin);

	if (strcmp(s1, s2 + (strlen(s2) - strlen(s1))) == 0) {
		printf("Este sufix.");
	}
	else {
		printf("Nu este sufix.");
	}

	printf("\n");
}

void ex4() {

	char s[SIZE], s_cpy[SIZE];

	printf("Introduceti sirul: ");
	fgets(s, SIZE, stdin);

	s[strlen(s) - 1] = '\0';

	strcpy(s_cpy, s);

	char* p = strtok(s_cpy, " ");

	printf("Cuvintele sirului care nu incep si nu se termina cu majuscula sunt: \n");

	while (p) {
		
		if (('A' <= p[0] && p[0] <= 'Z') || ('A' <= p[strlen(p) - 1] && p[strlen(p) - 1] <= 'Z')) {}
		else {
			printf("%s\n", p);
		}

		p = strtok(NULL, " ");
	}

	strcpy(s_cpy, s);

	int k, i;
	char temp[SIZE];

	temp[0] = '\0';

	printf("Introduceti numarul k: ");
	scanf("%d", &k);

	p = NULL;
	p = strtok(s_cpy, " ");

	printf("Cuvintele sirului rotite cu k caractere sunt: \n");

	while (p) {
		
		if (strlen(p) != 1) {

			for (i = 0; i < k; i++) {
				temp[i] = p[i];
			}

			temp[i] = '\0';
			strcpy(p, p + k);
			strcat(p, temp);

			printf("%s\n", p);

			temp[0] = '\0';
		}
		else {
			printf("%s\n", p);
		}
		p = strtok(NULL, " ");
	}
    
	strcpy(s_cpy, s);
	
	char ch;
	char mat[SIZE][SIZE];
	int n = 0;
	int j;
	i = 0, k = 0;
	int c1 = 0, c2 = 0;
	char aux[SIZE];
	aux[0] = '\0';

	printf("Introduceti caracterul: ");
	scanf(" %c", &ch);

	p = NULL;
	p = strtok(s_cpy, " ");

	while (p) {
		strcpy(mat[n], p);
		n++;
		p = strtok(NULL, " ");
	}

	for (i = 0; i < n - 1; i++) {
		for (j = i + 1; j < n; j++) {
			if (i % 2 == 0 && j % 2 == 0) {
				for (k = 0; k < strlen(mat[i]); k++) {
					if (mat[i][k] == ch) {
						c1++;
					}
				}

				for (k = 0; k < strlen(mat[j]); k++) {
					if (mat[j][k] == ch) {
						c2++;
					}
				}

				if (c1 > c2) {
					strcpy(aux, mat[i]);
					strcpy(mat[i], mat[j]);
					strcpy(mat[j], aux);
				}
			}
			c1 = 0, c2 = 0;
		}
	}

	printf("Cuvintele sortate sunt:\n");
	for (i = 0; i < n; i++) {
		printf("%s\n", mat[i]);
	}


	p = NULL;
	strcpy(s_cpy, s);
	p = strtok(s_cpy, " ");
	n = 0;


	while (p) {

		for (i = 0; i < strlen(p) - 1; i++) {
			while (p[i] == p[i + 1]) {
				strcpy(p + i, p + i + 1);
			}
		}

		strcpy(mat[n], p);
		n++;
		p = strtok(NULL, " ");
	}

	printf("Cuvintele corectate sunt:\n");

	for (i = 0; i < n; i++) {
		printf("%s\n", mat[i]);
	}
}

void ex5() {

	char s[SIZE], sir[SIZE];
	int i, j;
	int lungime;
	int l = 0;
	int m = 0;
	bool ok = 0;

	sir[0] = '\0';

	printf("Introduceti sirul: ");
	fgets(s, SIZE, stdin);

	s[strlen(s) - 1] = '\0';
	lungime = strlen(s);


	for (i = 0; i < lungime; i++) {
		if (strchr("aeiouAEIOU", s[i])) {
			l++;
			ok = 1;
		}
		else if (strchr("aeiouAEIOU", s[i]) == 0) {
			if (l > 1) {
				strcat(sir, "Mosuc");
				m = m + 5;
				sir[strlen(sir)] = s[i];
				m++;
				sir[m] = '\0';
			}
			else if (l == 1) {
				sir[m] = s[i - 1];
				m++;
				sir[m] = s[i];
				m++;
				sir[m] = '\0';
			}
			else if (ok == 0) {
				sir[m] = s[i];
				m++;
				sir[m] = '\0';
			}
            
			l = 0;
			ok = 0;
		}
	}

	if (l > 1) {
		strcat(sir, "Mosuc");
		m = m + 5;
		sir[strlen(sir)] = s[i];
		m++;
		sir[m] = '\0';
	}
	else if (l == 1) {
		sir[m] = s[i - 1];
		m++;
		sir[m] = s[i];
		m++;
		sir[m] = '\0';
	}
	else if (ok == 0) {
		sir[m] = s[i];
		m++;
		sir[m] = '\0';
	}
	
	printf("Sirul prelucrat este: %s\n", sir);

}

void ex6() {

	char s[101];
	int nr_spatii = 0, nr_cuv = 0;
	int frec[10] = { 0 };
	int scif = 0;
	int i;

	printf("Introduceti sirul: ");
	fgets(s, 101, stdin);

	int lungime = strlen(s);

	for (i = 0; i < lungime; i++) {
		
		if (s[i] == ' ') {
			nr_spatii++;
		}

		if (strchr("0123456789", s[i])) {
			frec[s[i] - '0']++;
			scif = scif + (s[i] - '0');
		}

	}

	char* p = strtok(s, " ");

	while (p) {
		nr_cuv++;
		p = strtok(NULL, " ");
	}

	printf("Sunt %d spatii in sir.\n", nr_spatii);
	printf("Sunt %d cuvinte in sir.\n", nr_cuv);
	printf("Frecventele cifrelor sunt:\n");

	for (i = 0; i < 10; i++) {
		printf("Cifra %d a aparut de %d ori.\n", i, frec[i]);
	}

	printf("Suma cifrelor din sir este: %d\n", scif);

}

void ex7() {

	char s[SIZE];
	char c1, c2;

	printf("Introduceti sirul: ");
	fgets(s, SIZE, stdin);

	printf("Introduceti primul caracter: ");
	scanf(" %c", &c1);

	printf("Introduceti al doilea caracter: ");
	scanf(" %c", &c2);

	s[strlen(s) - 1] = '\0';

	replace(s, c1, c2);

	printf("Sirul prelucrat este: %s\n", s);

	del(s);

	printf("Sirul preprelucrat este: %s\n", s);

	solve(s);

	printf("Sirul final este: %s\n", s);
}

void ex8() {

	int k, i;
	char text[SIZE];
	int lungime;

	printf("Introduceti numarul k: ");
	scanf("%d", &k);
	
	// read the next character from the stdin (standard input)
	getchar();

	printf("Introduceti sirul: ");
	fgets(text, SIZE, stdin);
	text[strlen(text) - 1] = '\0';

	lungime = strlen(text);
	
	printf("Sirul initial este: %s\n", text);

	for (i = 0; i < lungime; i++) {
		if (strchr(" ?.,!:", text[i]) == 0) {
		
			if(text[i] + k <= 122){
			   text[i] = text[i] + k;
			}
			else {
				if (k) {
					text[i] = (text[i] + k) - 122 + 96;
				}
			}

		}
	}

	
	printf("Sirul criptat este: %s\n", text);
	decrypt(text, k);
	printf("Sirul decriptat este: %s\n", text);
}

void ex9() {

	char parola[SIZE];

	while (1) {

		citire_parola(parola, SIZE);
		if (strcmp(parola, parola_corecta) == 0) {
			printf("Parola corecta! Acces permis.\n");
			break;
		}
		else {
			printf("Parola gresita. Incercati din nou.\n");
		}

	}
    


}

void ex10() {

	char operatie[SIZE], numar[SIZE];

	printf("Introduceti operatia: ");
	fgets(operatie, SIZE, stdin);

	operatie[strlen(operatie) - 1] = '\0';

	unsigned int a, b;
	int i = 0;
	int n = 0;
	char op;

	numar[0] = '\0';

	strcpy(operatie, operatie + 2);

	while (strchr("0123456789", operatie[i])) {
		numar[n] = operatie[i];
		n++;
		i++;
	}

	numar[n] = '\0';
	a = atoi(numar);

	strcpy(operatie, operatie + i);
	op = operatie[0];
	strcpy(operatie, operatie + 1);
	numar[0] = '\0';
	n = 0;

	for (i = 0; i < strlen(operatie); i++) {
		numar[n] = operatie[i];
		n++;
	}

	numar[n] = '\0';
	b = atoi(numar);
	

	switch (op) {

	case '+':
		printf("Valoarea operatiei este: %d", a + b);
		break;

	case '-':
		printf("Valoarea operatiei este: %d", a - b);
		break;

	case '*':
		printf("Valoarea operatiei este: %d", a * b);
		break;

	case '/':
		printf("Valoarea operatiei este: %d", a / b);
		break;

	case '%':
		printf("Valoarea operatiei este: %d", a % b);
		break;

	default:
		printf("Operator eronat!\n");
		break;

	}
	

}

void main() {

	ex1();
	ex2();
	ex3();
    ex4();
	ex5();
	ex6();
	ex7();
	ex8();
    ex9();
	ex10();
}