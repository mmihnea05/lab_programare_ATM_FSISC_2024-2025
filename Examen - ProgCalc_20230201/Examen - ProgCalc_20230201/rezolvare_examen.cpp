#define _CRT_SECURE_NO_WARNINGS

#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<stdbool.h>


typedef struct {

	char tip_asigurare[50];
	int pret_asociat;

}insurance;

typedef struct {

	char nume_client[30];
	char CNP[15];
	char numar_inmatriculare[10];
	char tip_asigurare[50];

}clients;

typedef struct {

	char numar_inmatriculare[10];
	char stare_ITP[10];

}inspection;



int get_lines_from_file(const char* nume_fisier) {

	FILE* fptr = fopen(nume_fisier, "r");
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

insurance* read_insurances(const char* nume_fisier, int nr_asigurari) {

	FILE* fptr = fopen(nume_fisier, "r");
	insurance* asigurari = (insurance*)malloc(nr_asigurari * sizeof(insurance));
	int i;

	for (i = 0; i < nr_asigurari; i++) {
		fscanf(fptr, "%s%d", asigurari[i].tip_asigurare, &asigurari[i].pret_asociat);
	}

	fclose(fptr);
	return asigurari;

}

void print_insurances(insurance* asigurari, int nr_asigurari) {

	int i;

	printf("Asigurarile existente sunt: \n");
	for (i = 0; i < nr_asigurari; i++) {
		printf("%s %d\n", asigurari[i].tip_asigurare, asigurari[i].pret_asociat);
	}

	printf("\n");

}

clients* read_clients(const char* nume_fisier, int nr_clienti) {

	FILE* fptr = fopen(nume_fisier, "r");
	clients* clienti = (clients*)malloc(nr_clienti * sizeof(clients));
	int i;
	
	
	for (i = 0; i < nr_clienti; i++) {
		fgets(clienti[i].nume_client, 30, fptr);
		clienti[i].nume_client[strlen(clienti[i].nume_client) - 1] = '\0';
		fscanf(fptr, "%s%s%s%*c", clienti[i].CNP, clienti[i].numar_inmatriculare, clienti[i].tip_asigurare);
	}

	fclose(fptr);
	return clienti;

}

bool check_if_two_surnames(char *nume_client) {

	int lungime = strlen(nume_client);
	int i;
	int nr_spatii = 0;
	int nr_cratime = 0;

	for (i = 0; i < lungime; i++) {
		if (nume_client[i] == ' ') {
			nr_spatii++;
		}
		if (nume_client[i] == '-') {
			nr_cratime++;
		}
	}

	if ((nr_spatii == 1 && nr_cratime == 1) || (nr_spatii == 2 && nr_cratime == 0)) {
		return true;
	}
	else {
		return false;
	}

}

void print_names_with_two_surnames(clients* clienti, int nr_clienti) {

	int i;

	printf("Clientii cu doua prenume sunt: \n");
	for (i = 0; i < nr_clienti; i++) {
		if (check_if_two_surnames(clienti[i].nume_client) == true) {
			printf("%s\n", clienti[i].nume_client);
		}
	}

	printf("\n");

}

void print_insurance_price_for_every_client(clients* clienti, int nr_clienti, insurance* asigurari, int nr_asigurari) {

	int i, j;
	bool ok = false;

	printf("Pretul pe care trebuie sa il plateasca fiecare client pentru asigurarea dorita este: \n");
	for (i = 0; i < nr_clienti; i++) {
		printf("%s - ", clienti[i].nume_client);
		for (j = 0; j < nr_asigurari && ok == false; j++) {
			if (strcmp(clienti[i].tip_asigurare, asigurari[j].tip_asigurare) == 0) {
				printf("%d\n", asigurari[j].pret_asociat);
				ok = true;
			}
		}
		ok = false;
	}

	printf("\n");

}

bool check_car_plate(char* car_plate) {

	int i = 0;
	int lungime = strlen(car_plate);
	int nr_cratime = 0;
	int remember0 = 0;
	int remember1 = 0;
	int remember2 = 0;

	while(i < lungime){
		if (car_plate[i] == '-') {
			nr_cratime++;
			i++;
		}
		if (nr_cratime == 0) {
			if ('a' >= car_plate[i] && car_plate[i] <= 'z' || 'A' >= car_plate[i] && car_plate[i] <= 'Z') {}
			else {
				return false;
			}
			i++;
			remember0++;
		}
		if (nr_cratime == 1) {
			if (car_plate[i] - '0' < 0 || car_plate[i] - '0' > 9) {
				return false;
			}
			i++;
			remember1++;
		}
		if (nr_cratime == 2) {
			if ('a' >= car_plate[i] && car_plate[i] <= 'z' || 'A' >= car_plate[i] && car_plate[i] <= 'Z') {}
			else {
				return false;
			}
			i++;
			remember2++;
		}
	}

	if (remember0 == 2 && remember1 == 3 && remember2== 2 && nr_cratime == 2) {
		return true;
	} 

	return false;

}

int find_client_age(char* CNP) {

	int client_born_year = 0;

	if (CNP[0] == '1' || CNP[0] == '2') {
		client_born_year = 1900 + (CNP[1] - '0') * 10 + CNP[2] - '0';
	}

	if (CNP[0] == '3' || CNP[0] == '4') {
		client_born_year = 1800 + (CNP[1] - '0') * 10 + CNP[2] - '0';
	}

	if (CNP[0] == '5' || CNP[0] == '6') {
		client_born_year = 2000 + (CNP[1] - '0') * 10 + CNP[2] - '0';
	}

	return (2025 - client_born_year);

}

int find_insurance_price_of_a_client(char* tip_asigurare, insurance* asigurari, int nr_asigurari) {

	int i;

	for (i = 0; i < nr_asigurari; i++) {
		if (strcmp(tip_asigurare, asigurari[i].tip_asigurare) == 0) {
			return asigurari[i].pret_asociat;
		}
	}

}

int max_length_of_a_client_name(clients* clienti, int nr_clienti) {

	int i;
	int l = 0;

	for (i = 0; i < nr_clienti; i++) {
		if (strlen(clienti[i].nume_client) > l) {
			l = strlen(clienti[i].nume_client);
		}
	}

	return l;

}

void get_winners(char*** winners, int* nr_winners, const char* filename_clienti, const char* filename_asigurari, int n) {

	int nr_asigurari = get_lines_from_file(filename_asigurari);
	insurance* asigurari = read_insurances(filename_asigurari, nr_asigurari);

	int nr_clienti = get_lines_from_file(filename_clienti);
	nr_clienti = nr_clienti / 2;
	clients* clienti = read_clients(filename_clienti, nr_clienti);

	int i;
	int max_length = max_length_of_a_client_name(clienti, nr_clienti);
	int varsta_client;
	int pret_asigurare;
	(*winners) = (char**)malloc(nr_clienti * sizeof(char*));

	for (i = 0; i < nr_clienti; i++) {
		(*winners)[i] = (char*)malloc((max_length + 2) * sizeof(char));
	}
	
	*nr_winners = 0;
	for (i = 0; i < nr_clienti; i++) {
		varsta_client = find_client_age(clienti[i].CNP);
		pret_asigurare = find_insurance_price_of_a_client(clienti[i].tip_asigurare, asigurari, nr_asigurari);
		if (check_car_plate(clienti[i].numar_inmatriculare) == true && pret_asigurare >= n && varsta_client <= 30 && varsta_client >= 0) {
			strcpy((*winners)[*nr_winners], clienti[i].nume_client);
			*nr_winners = *nr_winners + 1;
		}
	}

}

void print_winners(char** winners, int nr_castigatori) {

	int i;

	printf("Castigatorii voucherelor sunt: \n");
	for (i = 0; i < nr_castigatori; i++) {
		printf("%s\n", winners[i]);
	}

	printf("\n");

}

inspection* read_evidences(const char* nume_fisier, int nr_evidente) {

	int i;
	FILE* fptr = fopen(nume_fisier, "r");
	inspection* evidente = (inspection*)malloc(nr_evidente * sizeof(inspection));

	for (i = 0; i < nr_evidente; i++) {
		fscanf(fptr, "%s%s", evidente[i].numar_inmatriculare, evidente[i].stare_ITP);
	}
	

	fclose(fptr);
	return evidente;
}

int get_max_length_of_a_line(const char* nume_fisier) {

	int i;
	int l = 0, lmax = 0;
	char ch;
	FILE* fptr = fopen(nume_fisier, "r");

	while ((ch = getc(fptr)) != EOF) {
		l++;
		if (ch == '\n') {
			if (l > lmax) {
				lmax = l;
			}
		}
	}

	if (l > lmax) {
		lmax = l;
	}

	fclose(fptr);
	return lmax;

}

bool check_RAR(clients* clienti, int nr_clienti, inspection* evidente, int nr_evidente, char* numar_inmatriculare) {

	int i, j;

	for (i = 0; i < nr_clienti; i++) {
		for (j = 0; j < nr_evidente; j++) {
			if (strcmp(clienti[i].numar_inmatriculare, numar_inmatriculare) == 0 && strcmp(evidente[j].numar_inmatriculare, numar_inmatriculare) == 0){
				if (strcmp(evidente[j].stare_ITP, "valid") == 0) {
					return true;
				}
				else {
					return false;
				}
			}
		}
	}

}

void print_insurances_info(const char* nume_fisier, clients* clienti, int nr_clienti, inspection* evidente, int nr_evidente, insurance* asigurari, int nr_asigurari) {

	FILE* fptr = fopen(nume_fisier, "wb");
	int i;

	int l_max_clienti = get_max_length_of_a_line("Clienti.txt");
	int l_max_evidente = get_max_length_of_a_line("RAR.txt");
	int l_max_asigurari = get_max_length_of_a_line("Asigurari.txt");
	int pret_asigurare;
	char pret_asigurare_string[10];
	pret_asigurare_string[0] = '\0';

	char* sir = (char*)malloc((l_max_clienti + l_max_asigurari + l_max_evidente) * sizeof(char));
	sir[0] = '\0';

	for (i = 0; i < nr_clienti; i++) {
		strcat(sir, clienti[i].nume_client);
		strcat(sir, "|");
		strcat(sir, clienti[i].CNP);
		strcat(sir, "|");
		strcat(sir, clienti[i].numar_inmatriculare);
		strcat(sir, "|");
		strcat(sir, clienti[i].tip_asigurare);
		strcat(sir, "|");
		pret_asigurare = find_insurance_price_of_a_client(clienti[i].tip_asigurare, asigurari, nr_asigurari);
		_itoa(pret_asigurare, pret_asigurare_string, 10);
		strcat(sir, pret_asigurare_string);
		strcat(sir, "\n");
		if (check_RAR(clienti, nr_clienti, evidente, nr_evidente, clienti[i].numar_inmatriculare) == true) {
			fwrite(sir, 1, strlen(sir), fptr);
		}
		sir[0] = '\0';
	}

	free(sir);
	fclose(fptr);
	
}

int find_lentgh_of_binary_file(const char* nume_fisier) {

	FILE* fptr = fopen(nume_fisier, "rb");
	int length;

	fseek(fptr, 0, 2);
	length = ftell(fptr);
	
	fclose(fptr);
	return length;
}

void print_insurances_by_price(const char* nume_fisier, int length, int pret_citit) {

	FILE* fptr = fopen(nume_fisier, "r");
	char* sir = (char*)malloc(length * sizeof(char));

	int remember = 0;

	char nume_client[30];
	int pret_asigurare;

	fread(sir, 1, length, fptr);
	char* p = strtok(sir, "|\n");

	printf("Numele persoanelor asociate asigurarilor gasite este: \n");
	while (p) {
		
		if (remember == 0) {
			strcpy(nume_client, p);
		}
		
		if (remember == 4) {
			pret_asigurare = atof(p);
		}

		remember++;
		if (remember == 5) {

			if (pret_asigurare == pret_citit) {
				printf("%s\n", nume_client);
			}

			remember = 0;
		}
		p = strtok(NULL, "|\n");
	}

	printf("\n");

	free(sir);
	fclose(fptr);
}

void exercitiul_7(int ******nr1, int ******nr2) {

	int***** aux = *nr1;
	*nr1 = *nr2;
	*nr2 = aux;
	
	int mask = 0b11111111000000000000000000000000;
	
	long x = (long)nr2 ^ mask;
	*nr2 = (int*****)x;

}


void main() {

	int nr_asigurari = get_lines_from_file("Asigurari.txt");
	insurance* asigurari = read_insurances("Asigurari.txt", nr_asigurari);
	print_insurances(asigurari, nr_asigurari);

	int nr_clienti = get_lines_from_file("Clienti.txt");
	nr_clienti = nr_clienti / 2;
	clients* clienti = read_clients("Clienti.txt", nr_clienti);
	print_names_with_two_surnames(clienti, nr_clienti);

	print_insurance_price_for_every_client(clienti, nr_clienti, asigurari, nr_asigurari);

	int pret_minim;
	int i;
	int nr_castigatori = 0;
	char** winners;
	printf("Introduceti pretul minim al asigurarii pentru tombola: ");
	scanf("%d", &pret_minim);
	get_winners(&winners, &nr_castigatori, "Clienti.txt", "Asigurari.txt", pret_minim);
	print_winners(winners, nr_castigatori);

	int nr_evidente = get_lines_from_file("RAR.txt");
	inspection* evidente = read_evidences("RAR.txt", nr_evidente);
	print_insurances_info("asigurari_incheiate.bin", clienti, nr_clienti, evidente, nr_evidente, asigurari, nr_asigurari);

	int pret_asigurare;
	printf("Introduceti pretul asigurarii: ");
	scanf("%d", &pret_asigurare);
	int length = find_lentgh_of_binary_file("asigurari_incheiate.bin");
	print_insurances_by_price("asigurari_incheiate.bin", length, pret_asigurare);

	int a = 5, b = 6;

	int***** nr1 = (int*****)&a;
	int***** nr2 = (int*****)&b;

	printf("Before change: 0x%x 0x%x\n", nr1, nr2);
	exercitiul_7(&nr1, &nr2);
	printf("After change: 0x%x 0x%x", nr1, nr2);

	#pragma region dezalocari

	free(asigurari);
	free(clienti);
	for (i = 0; i < nr_clienti; i++) {
		free(winners[i]);
	}
	free(winners);
	free(evidente);

	#pragma endregion

}