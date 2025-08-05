#define _CRT_SECURE_NO_WARNINGS

#include<stdio.h>
#include<string.h>
#include<stdlib.h>

typedef struct {

	int year;
	float stocks;
	float bonds;
	float cash;

}exchange;

typedef struct {

	int year;
	int invested_value;

}investments;

typedef struct {

	int stocks_percent;
	int bonds_percent;
	int cash_percent;
	investments* investitii;

	float invested_value;
	float portfolio_value;
	float randament;

	char nume_student[50];

}portfolio;


void check_file(FILE* fptr) {

	if (fptr == NULL) {
		printf("Eroare la deschiderea fisierului.");
		EXIT_FAILURE;
	}

}

void check_dynamic_allocation(void* dynamic_thing) {
	if (dynamic_thing == NULL) {
		printf("Eroare la alocarea dinamica.");
		EXIT_FAILURE;
	}
}

int get_lines_from_file(const char* filename) {

	FILE* fptr = fopen(filename, "r");
	check_file(fptr);
	char ch;
	int num_of_lines = 0;

	while ((ch = getc(fptr)) != EOF) {
		if (ch == '\n') {
			num_of_lines++;
		}
	}

	fclose(fptr);
	return num_of_lines;
}

int get_max_length_of_a_line(const char* filename) {

	FILE* fptr = fopen(filename, "r");
	check_file(fptr);
	int l = 0, lmax = 0;
	char ch;

	while ((ch = getc(fptr)) != EOF) {
		l++;
		if (ch == '\n') {
			if (l > lmax) {
				lmax = l;
			}
			l = 0;
		}
	}

	if (l > lmax) {
		lmax = l;
	}
	l = 0;

	fclose(fptr);
	return lmax;
}

exchange* read_evolution_exchange(const char* filename, int dim_bursa) {

	int i;
	FILE* fptr = fopen(filename, "r");
	check_file(fptr);

	char ch;
	while ((ch = getc(fptr)) != EOF) {
		if (ch == '\n') {
			break;
		}
	}

	exchange* evolution = (exchange*)malloc(dim_bursa * sizeof(exchange));
	check_dynamic_allocation(evolution);

	for (i = 0; i < dim_bursa; i++) {
		fscanf(fptr, "%d\t%f\t%f\t%f\t", &evolution[i].year, &evolution[i].stocks, &evolution[i].bonds,
		&evolution[i].cash);
	}

	fclose(fptr);
	return evolution;
}

void print_evolution_exchange(exchange* evolution, int dim_bursa) {
	int i;
	printf("from %d to %d\n", evolution[0].year, evolution[dim_bursa - 1].year);
	for (i = 0; i < dim_bursa; i++) {
		printf("%d\t%.6f\t%.6f\t%.6f\t\n", evolution[i].year, evolution[i].stocks, evolution[i].bonds,
		evolution[i].cash);
	}
	printf("\n");
}

void print_exchange_trends(exchange* evolution, int dim_bursa) {

	int i;
	float stocks_percent = 0.0;
	float bonds_percent = 0.0;
	float cash_percent = 0.0;

	printf("Trendurile bursei sunt: \n");
	for (i = 1; i < dim_bursa; i++) {

		stocks_percent = (evolution[i].stocks / evolution[i - 1].stocks) * 100.0 - 100.0;
		bonds_percent = (evolution[i].bonds / evolution[i - 1].bonds) * 100.0 - 100.0;
		cash_percent = (evolution[i].cash / evolution[i - 1].cash) * 100.0 - 100.0;

		printf("%d\t", evolution[i].year);

		if (stocks_percent > 0) {
			printf("stocks +%.2f%%\t", stocks_percent);
		}
		else {
			printf("stocks %.2f%%\t", stocks_percent);
		}

		if (bonds_percent > 0) {
			printf("bonds +%.2f%%\t", bonds_percent);
		}
		else {
			printf("bonds %.2f%%\t", bonds_percent);
		}

		if (cash_percent > 0) {
			printf("cash +%.2f%%\n", cash_percent);
		}
		else {
			printf("cash %.2f%%\n", cash_percent);
		}
	}
	printf("\n");
}

void determine_best_moments(exchange* evolution, int dim_bursa) {

	int year_to_buy;
	int year_to_sell;
	float stocks_bought = 0.0;
	float stocks_sold = 0.0;
	float max_stocks = 0.0;
	float gain = 0.0;
	int i;

	for (i = 0; i < dim_bursa; i++) {
		if (evolution[i].stocks > max_stocks) {
			max_stocks = evolution[i].stocks;
		}
	}
	
	stocks_bought = max_stocks;
	for (i = 0; i < dim_bursa; i++) {
		if (evolution[i].stocks < stocks_bought) {
			stocks_bought = evolution[i].stocks;
			year_to_buy = evolution[i].year;
		}
		if (evolution[i].stocks > stocks_sold) {
			stocks_sold = evolution[i].stocks;
			year_to_sell = evolution[i].year;
		}
	}

	gain = (stocks_sold / stocks_bought) * 100.0 - 100.0;
	printf("You should buy in %d and sell in %d. Gain would be %.2f%%\n\n", year_to_buy, year_to_sell, gain);

}

portfolio read_portfolio(const char* filename, int nr_investitii) {

	int i;
	FILE* fptr = fopen(filename, "r");
	check_file(fptr);
	portfolio portofel;
	portofel.investitii = (investments*)malloc(nr_investitii * sizeof(investments));

	fscanf(fptr, "%d\t%d\t%d\t\n", &portofel.stocks_percent, &portofel.bonds_percent, &portofel.cash_percent);
	for (i = 0; i < nr_investitii; i++) {
		fscanf(fptr, "%d\t%d\n", &portofel.investitii[i].year, &portofel.investitii[i].invested_value);
	}

	fclose(fptr);
	return portofel;
}

void calculate_portfolio(exchange* evolution, int dim_bursa, portfolio *portofel_full, int nr_investitii) {

	int i;
	portfolio portofel = *portofel_full;

	// determinam valoarea investita

	portofel.invested_value = 0;
	for (i = 0; i < nr_investitii; i++) {
		portofel.invested_value = portofel.invested_value + portofel.investitii[i].invested_value;
	}

	//determinam valoarea portofelului conforma cu ultimul an din evolutie bursa

	float stocks_value = 0.0;
	float bonds_value = 0.0;
	float cash_value = 0.0;

	portofel.portfolio_value = 0.0;

	for (i = 0; i < nr_investitii; i++) {

		stocks_value = (portofel.stocks_percent / 100.0) * portofel.investitii[i].invested_value;
		bonds_value = (portofel.bonds_percent / 100.0) * portofel.investitii[i].invested_value;
		cash_value = (portofel.cash_percent / 100.0) * portofel.investitii[i].invested_value;

		stocks_value = stocks_value / evolution[portofel.investitii[i].year - evolution[0].year].stocks;
		bonds_value = bonds_value / evolution[portofel.investitii[i].year - evolution[0].year].bonds;
		cash_value = cash_value / evolution[portofel.investitii[i].year - evolution[0].year].cash;

		stocks_value = stocks_value * evolution[dim_bursa - 1].stocks;
		bonds_value = bonds_value * evolution[dim_bursa - 1].bonds;
		cash_value = cash_value * evolution[dim_bursa - 1].cash;

		portofel.portfolio_value = portofel.portfolio_value + stocks_value + bonds_value + cash_value;
		
		stocks_value = 0.0;
		bonds_value = 0.0;
		cash_value = 0.0;
	}

	// determinam randamentul portofelului

	float randament = 0.0;
	randament = ((portofel.portfolio_value - portofel.invested_value) / portofel.invested_value) * 100.0;
	portofel.randament = randament;

	*portofel_full = portofel;
}

void print_result_of_portfolio(portfolio portofel, const char* filename) {

	printf("Rezultat pentru fisierul %s: \n", filename);
	printf("invested value: %.2f\n", portofel.invested_value);
	printf("portfolio value: %.2f\n", portofel.portfolio_value);
	if (portofel.randament > 0) {
		printf("randament: +%.2f%%\n", portofel.randament);
	}
	else {
		printf("randament: %.2f%%\n", portofel.randament);
	}
	printf("\n");
}

char** create_array_of_students(const char* filename, int nr_stud) {
	
	FILE* fptr = fopen(filename, "r");
	check_file(fptr);
	
	int i;
	int length = get_max_length_of_a_line(filename);
	char** stud = (char**)malloc(nr_stud * sizeof(char*));
	
	for (i = 0; i < nr_stud; i++) {
		stud[i] = (char*)malloc((length + 5) * sizeof(char));
		fgets(stud[i], length + 5, fptr);
		stud[i][strlen(stud[i]) - 1] = '\0';
	}

	fclose(fptr);
	return stud;
}

portfolio* malloc_students_portfolio(exchange* evolution, int dim_bursa, char** stud, int nr_stud) {
	
	int i;
	portfolio* stud_portfolio = (portfolio*)malloc(nr_stud * sizeof(portfolio));
	check_dynamic_allocation(stud_portfolio);
	char nume_student[50];
	nume_student[0] = '\0';

	for (i = 0; i < nr_stud; i++) {
		strcpy(nume_student, stud[i]);
		strcat(stud[i], ".txt");
		int nr_investitii = get_lines_from_file(stud[i]);
		nr_investitii--;
		stud_portfolio[i] = read_portfolio(stud[i], nr_investitii);
		strcpy(stud_portfolio[i].nume_student, stud[i]);
	}
	
	return stud_portfolio;

}

void order_students(portfolio** stud_portfolio, int nr_stud) {

	int i, j;
	portfolio* stud = *stud_portfolio;
	portfolio aux;

	for (i = 0; i < nr_stud - 1; i++) {
		for (j = i + 1; j < nr_stud; j++) {
			if (stud[i].portfolio_value < stud[j].portfolio_value) {
				aux = stud[i];
				stud[i] = stud[j];
				stud[j] = aux;
			}
		}
	}

	*stud_portfolio = stud;
}

void print_students(portfolio* stud_portfolio, int nr_stud) {

	int i;
	
	printf("Studentii ordonati descrescator in functie de valoarea porofoliului sunt: \n");
	for (i = 0; i < nr_stud; i++) {
		printf("%s\n", stud_portfolio[i].nume_student);
	}

	printf("\n");
}

int main(int argc, char** argv) {

	int i;
	int dim_bursa = get_lines_from_file("evolutie_bursa.txt");
	dim_bursa--;
	exchange* evolution = read_evolution_exchange("evolutie_bursa.txt", dim_bursa);
	print_evolution_exchange(evolution, dim_bursa);
	print_exchange_trends(evolution, dim_bursa);
	determine_best_moments(evolution, dim_bursa);

	char* nume_stud = (char*)malloc((strlen(argv[1]) + 5) * sizeof(char));
	nume_stud[0] = '\0';
	strcpy(nume_stud, argv[1]);
	strcat(nume_stud, ".txt");
	int nr_investitii = get_lines_from_file(nume_stud);
	nr_investitii--;
	portfolio portofel = read_portfolio(nume_stud, nr_investitii);
	calculate_portfolio(evolution, dim_bursa, &portofel, nr_investitii);
	print_result_of_portfolio(portofel, nume_stud);

	int nr_stud = get_lines_from_file("db.txt");
	char** stud = create_array_of_students("db.txt", nr_stud);
	portfolio* stud_portfolio = malloc_students_portfolio(evolution, dim_bursa, stud, nr_stud);
	
	for (i = 0; i < nr_stud; i++) {
		int num_investments = get_lines_from_file(nume_stud);
		num_investments--;
		calculate_portfolio(evolution, dim_bursa, &stud_portfolio[i], num_investments);
	}
	
	order_students(&stud_portfolio, nr_stud);
	print_students(stud_portfolio, nr_stud);

	#pragma region dezalocari
	free(evolution);
	free(nume_stud);
	free(portofel.investitii);
	for (i = 0; i < nr_stud; i++) {
		free(stud[i]);
		free(stud_portfolio[i].investitii);
	}
	free(stud);
	free(stud_portfolio);
	#pragma endregion

	return 0;
}