#define _CRT_SECURE_NO_WARNINGS

#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include"structs.h"

void aloca_structura(ev** evol_bursa, FILE* fptr);
void afisare_bursa(ev* evol_bursa);
void trendurile_bursei(ev* evol_bursa);
void best_moments(ev* evol_bursa);
void read_portfolio(s* stud, ev* evol_bursa, FILE* fptr, int* nr_linii);
void calculate_portfolio(s* stud, ev* evol_bursa, int nr_linii);
void afisare_portofel(s stud, char* nume_stud);
void order_students_from_file(FILE* fptr, ev* evol_bursa);
void rebalansare_anuala(ev* evol_bursa);
void bursa_binary(ev_bursa_bin* portfolio);
void conversie_bursa(ev* evol_bursa);


int main(int argc, char** argv) {

	FILE* fptr = fopen("evolutie_bursa.txt", "r");
	if (fptr == NULL) {
		printf("Eroare la deschiderea fisierului.");
		exit(2);
	}

	ev* evol_bursa;

	evol_bursa = (ev*)malloc(41 * sizeof(ev));
	if (evol_bursa == NULL) {
		printf("Eroare la alocarea dinamica.");
		exit(3);
	}


	aloca_structura(&evol_bursa, fptr);
	afisare_bursa(evol_bursa);
	trendurile_bursei(evol_bursa);
	best_moments(evol_bursa);

		strcat(argv[1], ".txt");
		char* nume_stud = _strdup(argv[1]);
		if (nume_stud == NULL) {
			printf("Eroare la alocarea dinamica.");
			exit(4);
		}
		
	//char nume_stud[] = "popescu.txt";
	fptr = fopen(nume_stud, "r");
	if (fptr == NULL) {
		printf("Eroare la deschiderea fisierului.");
		exit(5);
	}


	s stud{};
	int nr_linii = 0;

	read_portfolio(&stud, evol_bursa, fptr, &nr_linii);
	fptr = NULL;
	calculate_portfolio(&stud, evol_bursa, nr_linii);
	afisare_portofel(stud, nume_stud);
	order_students_from_file(fptr, evol_bursa);
	rebalansare_anuala(evol_bursa);
	conversie_bursa(evol_bursa);

	free(evol_bursa);

	return 0;
}


void aloca_structura(ev** evol_bursa, FILE* fptr) {

	fseek(fptr, 19, 0);
	int i;

	for (i = 0; i < 2041; i++) {
		fscanf(fptr, "%d %lf %lf %lf", &(*evol_bursa)[i].an, &(*evol_bursa)[i].stocks, &(*evol_bursa)[i].bonds, &(*evol_bursa)[i].cash);
	}

	fclose(fptr);

}

void afisare_bursa(ev* evol_bursa) {

	int i;

	printf("from 2000 to 2040\n");
	for (i = 0; i < 41; i++) {
		printf("%d\t%lf\t%lf\t%lf\n", evol_bursa[i].an, evol_bursa[i].stocks, evol_bursa[i].bonds, evol_bursa[i].cash);
	}
	printf("\n");
}

void trendurile_bursei(ev* evol_bursa) {

	int i;

	double variatie_stocks;
	double variatie_bonds;
	double variatie_cash;

	printf("Variatia procentuala anuala este: \n");
	printf("2000\t+100%%\t+100%%\t+100%%\n");
	for (i = 1; i < 41; i++) {

		variatie_stocks = ((double)(evol_bursa[i].stocks - evol_bursa[i - 1].stocks) / evol_bursa[i - 1].stocks) * 100.0;
		variatie_bonds = ((double)(evol_bursa[i].bonds - evol_bursa[i - 1].bonds) / evol_bursa[i - 1].bonds) * 100.0;
		variatie_cash = ((double)(evol_bursa[i].cash - evol_bursa[i - 1].cash) / evol_bursa[i - 1].cash) * 100.0;

		printf("%d\t", 2000 + i);

		if (variatie_stocks > 0) {
			printf("+%.2lf%%\t", variatie_stocks);
		}
		else {
			printf("%.2lf%%\t", variatie_stocks);
		}

		if (variatie_bonds > 0) {
			printf("+%.2lf%%\t", variatie_bonds);
		}
		else {
			printf("%.2lf%%\t", variatie_bonds);
		}

		if (variatie_cash > 0) {
			printf("+%.2lf%%\n", variatie_cash);
		}
		else {
			printf("%.2lf%%\n", variatie_cash);
		}

	}

	printf("\n");
}

void best_moments(ev* evol_bursa) {

	double max_stocks = evol_bursa[0].stocks;
	double min_stocks = evol_bursa[0].stocks;

	int i;
	int an_max, an_min;

	for (i = 1; i < 41; i++) {

		if (evol_bursa[i].stocks > max_stocks) {
			max_stocks = evol_bursa[i].stocks;
			an_max = evol_bursa[i].an;
		}

		if (evol_bursa[i].stocks < min_stocks) {
			min_stocks = evol_bursa[i].stocks;
			an_min = evol_bursa[i].an;
		}
	}

	double randament = (double)(max_stocks - min_stocks) / min_stocks * 100;
	printf("You should buy in %d and sell in %d. Gain would be %.2lf%%\n\n", an_min, an_max, randament);


}

void read_portfolio(s* stud, ev* evol_bursa, FILE* fptr, int* nr_linii) {

	int i;
	char ch;

	fseek(fptr, 10, 0);

	while ((ch = getc(fptr)) != EOF) {
		if (ch == '\n') {
			*nr_linii = *nr_linii + 1;
		}
	}

	if (*nr_linii == 0) {
		*nr_linii = 1;
	}

	rewind(fptr);

	stud->bursa = (ev*)malloc((*nr_linii + 1) * sizeof(ev));
	if (stud->bursa == NULL) {
		printf("Eroare la alocarea dinamica.");
		exit(0);
	}

	fscanf(fptr, "%d %d %d", &stud->stocks_percent, &stud->bonds_percent, &stud->cash_percent);

	double var;

	for (i = 0; i < *nr_linii; i++) {
		stud->bursa[i].stocks = 0;
		stud->bursa[i].bonds = 0;
		stud->bursa[i].cash = 0;
	}

	stud->invested_value = 0;
	stud->randament = 0;
	stud->portfolio_value = 0;

	for (i = 0; i < *nr_linii; i++) {

		fscanf(fptr, "%d %lf", &stud->bursa[i].an, &var);

		stud->invested_value = stud->invested_value + var;

		stud->bursa[i].stocks = stud->bursa[i].stocks + var * (stud->stocks_percent / 100.0);
		stud->bursa[i].stocks = stud->bursa[i].stocks / evol_bursa[stud->bursa[i].an - 2000].stocks;

		stud->bursa[i].bonds = stud->bursa[i].bonds + var * (stud->bonds_percent / 100.0);
		stud->bursa[i].bonds = stud->bursa[i].bonds / evol_bursa[stud->bursa[i].an - 2000].bonds;

		stud->bursa[i].cash = stud->bursa[i].cash + var * (stud->cash_percent / 100.0);
		stud->bursa[i].cash = stud->bursa[i].cash / evol_bursa[stud->bursa[i].an - 2000].cash;


	}


	fclose(fptr);

}

void calculate_portfolio(s* stud, ev* evol_bursa, int nr_linii) {

	double sum_stocks = 0.0;
	double sum_bonds = 0.0;
	double sum_cash = 0.0;

	int i;

	for (i = 0; i < nr_linii; i++) {
		sum_stocks = sum_stocks + stud->bursa[i].stocks;
		sum_bonds = sum_bonds + stud->bursa[i].bonds;
		sum_cash = sum_cash + stud->bursa[i].cash;
	}

	stud->portfolio_value = sum_stocks * evol_bursa[40].stocks + sum_bonds * evol_bursa[40].bonds + sum_cash * evol_bursa[40].cash;
	stud->randament = ((stud->portfolio_value - stud->invested_value) / stud->invested_value) * 100;

}

void afisare_portofel(s stud, char* nume_stud) {

	printf("Rezultat pentru fisierul %s: \n", nume_stud);
	printf("invested value: %.2lf\n", stud.invested_value);
	printf("portfolio value: %.2lf\n", stud.portfolio_value);
	if (stud.randament > 0) {
		printf("randament: +%.2lf%%", stud.randament);
	}
	else {
		printf("randament: %.2lf%%", stud.randament);
	}
}

void order_students_from_file(FILE* fptr, ev* evol_bursa) {

	fptr = fopen("db.txt", "r");
	if (fptr == NULL) {
		printf("Eroare la deschiderea fisierului.");
		exit(0);
	}

	int nr_stud = 0;
	int i, j;
	int l = 0, lmax = 0;
	char ch;

	while ((ch = getc(fptr)) != EOF) {
		l++;
		if (ch == '\n') {
			nr_stud++;
			if (l > lmax) {
				lmax = l;
			}
			l = 0;
		}
	}

	nr_stud++;
	rewind(fptr);

	s* studenti;

	studenti = (s*)malloc((nr_stud + 1) * sizeof(s));
	if (studenti == NULL) {
		printf("Eroare la alocarea dinamica.");
		exit(1);
	}

	for (i = 0; i < nr_stud; i++) {
		studenti[i].nume_stud = (char*)malloc((lmax + 5) * sizeof(char));
		if (studenti[i].nume_stud == NULL) {
			printf("Eroare la alocarea dinamica.");
			exit(2);
		}
	}

	char* nume_fisier = (char*)malloc((lmax + 5) * sizeof(char));
	if (nume_fisier == NULL) {
		printf("Eroare la alocarea dinamica.");
		exit(3);
	}

	for (i = 0; i < nr_stud; i++) {

		fscanf(fptr, "%s", nume_fisier);
		strcpy(studenti[i].nume_stud, nume_fisier);
		strcat(nume_fisier, ".txt");

		FILE* fp;
		fp = fopen(nume_fisier, "r");
		if (fp == NULL) {
			printf("Eroare la deschiderea fisierului.");
			exit(4);
		}

		int linii = 0;

		read_portfolio(&studenti[i], evol_bursa, fp, &linii);
		calculate_portfolio(&studenti[i], evol_bursa, linii);
	}

	s aux{};

	for (i = 0; i < nr_stud - 1; i++) {
		for (j = i + 1; j < nr_stud; j++) {
			if (studenti[i].portfolio_value < studenti[j].portfolio_value) {
				aux = studenti[i];
				studenti[i] = studenti[j];
				studenti[j] = aux;
			}
		}
	}

	printf("\n\nStudentii ordonati descrescator in functie de valoarea portofelului sunt: \n");
	for (i = 0; i < nr_stud; i++) {
		printf("%s\n", studenti[i].nume_stud);
		free(studenti[i].nume_stud);
	}
	printf("\n");
	free(nume_fisier);
	free(studenti);
}

void rebalansare_anuala(ev* evol_bursa) {

	FILE* fptr = fopen("mihnea.txt", "r");
	if (fptr == NULL) {
		printf("Eroare la deschiderea fisierului.");
		exit(0);
	}

	s stud_reb;
	int linii = 0;
	int i;

	read_portfolio(&stud_reb, evol_bursa, fptr, &linii);

	double stocks_reb = 0.0;
	double bonds_reb = 0.0;
	double cash_reb = 0.0;

	double total = 0.0;

	for (i = 0; i < 41; i++) {

		stocks_reb = (stud_reb.stocks_percent / 100.0) * stud_reb.invested_value;
		stocks_reb = stocks_reb + (evol_bursa[i].stocks / 100.0) * stocks_reb;

		bonds_reb = (stud_reb.bonds_percent / 100.0) * stud_reb.invested_value;
		bonds_reb = bonds_reb + (evol_bursa[i].bonds / 100.0) * bonds_reb;

		cash_reb = (stud_reb.cash_percent / 100.0) * stud_reb.invested_value;
		cash_reb = cash_reb + (evol_bursa[i].cash / 100.0) * cash_reb;

		total = stocks_reb + bonds_reb + cash_reb;

		printf("Rebalansearea portofelului pentru anul %d este : %.2lf lei\n", 2000 + i, total);

		stocks_reb = 0.0;
		bonds_reb = 0.0;
		cash_reb = 0.0;
		total = 0.0;
	}
}

void bursa_binary(ev_bursa_bin *portfolio) {

	int i;

	FILE* fptr = fopen("evolutie_bursa.bin", "wb");
	if (fptr == NULL) {
		printf("Eroare la deschiderea fisierului.");
		exit(0);
	}

	char s[] = "from 2000 to 2040";

	fwrite(s, 1, strlen(s), fptr);
	for (i = 0; i < 41; i++) {
		fwrite(&portfolio[i], sizeof(ev_bursa_bin), 1, fptr);
	}

	fclose(fptr);
}

void conversie_bursa(ev* evol_bursa) {

	ev_bursa_bin *portfolio;

	portfolio = (ev_bursa_bin*)malloc(41 * sizeof(ev_bursa_bin));
	if (portfolio == NULL) {
		printf("Eroare la alocarea dinamica.");
		exit(1);
	}

	double stocks = 70;
	double bonds = 20;
	double cash = 10;

	int i;

	for (i = 0; i < 41; i++) {
		portfolio[i].an = evol_bursa[i].an;
		portfolio[i].stocks = evol_bursa[i].stocks;
		portfolio[i].bonds = evol_bursa[i].bonds;
		portfolio[i].cash = evol_bursa[i].cash;
	}

	double val_stocks_1 = 0.0, val_bonds_1 = 0.0, val_cash_1 = 0.0;
	double val_stocks_2 = 0.0, val_bonds_2 = 0.0, val_cash_2 = 0.0;
	double total_1 = 0.0, total_2 = 0.0;

	strcpy(portfolio[0].evaluare, "-");

	for (i = 1; i < 41; i++) {

		val_stocks_1 = (stocks / 100.0) * portfolio[i - 1].stocks;
		val_bonds_1 = (bonds / 100.0) * portfolio[i - 1].bonds;
		val_cash_1 = (cash / 100.0) * portfolio[i - 1].cash;

		total_1 = val_stocks_1 + val_bonds_1 + val_cash_1;

		val_stocks_2 = (stocks / 100.0) * portfolio[i].stocks;
		val_bonds_2 = (bonds / 100.0) * portfolio[i].bonds;
		val_cash_2 = (cash / 100.0) * portfolio[i].cash;

		total_2 = val_stocks_2 + val_bonds_2 + val_cash_2;

		if (total_1 < total_2) {
			strcpy(portfolio[i].evaluare, "UP");
		}
		else if(total_1 > total_2) {
			strcpy(portfolio[i].evaluare, "DOWN");
		}
		else {
			strcpy(portfolio[i].evaluare, "SAME");
		}

		total_1 = 0.0;
		total_2 = 0.0;
	}

	bursa_binary(portfolio);
	free(portfolio);
}