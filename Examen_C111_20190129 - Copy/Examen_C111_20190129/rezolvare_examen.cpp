#define _CRT_SECURE_NO_WARNINGS

#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include"structs.h"
#include<stdbool.h>


void problema_fibo();
void afisare_pachete(FILE* fptr);
void read_firewall(rules** reguli, int *nr_reguli);
void read_traffic(network_traffic** traffic, int* nr_pachete);
void where_is_BLOCK_ALL(rules* reguli, int nr_reguli, int* where);
bool verify_by_firewall(rules* reguli, int nr_reguli, network_traffic traffic, int where);
bool verify(char *address_rules, char *address_traffic);
bool verify_by_firewall_more_complex(rules* reguli, int nr_reguli, network_traffic traffic, int where);


int main() {

	problema_fibo();

	FILE* fptr = fopen("traffic.txt", "r");
	if (fptr == NULL) {
		printf("Eroare la deschiderea fisierului.");
		exit(0);
	}
	

	afisare_pachete(fptr);

	rules* reguli = NULL;
	int nr_reguli = 0;
	read_firewall(&reguli, &nr_reguli);

	network_traffic* traffic = NULL;
	int nr_pachete = 0;
	read_traffic(&traffic, &nr_pachete);

	int i;
	int where = 0;

	where_is_BLOCK_ALL(reguli, nr_reguli, &where);

	printf("Pachetele care trec de firewall sunt: \n");
	for (i = 0; i < nr_pachete; i++) {
		bool val = verify_by_firewall(reguli, nr_reguli, traffic[i], where);
		if (val == 1) {
			printf("%s -> %s [%s]\n", traffic[i].ip_sursa, traffic[i].ip_destinatie, traffic[i].protocol);
		}
	}

	
	printf("\nPachetele dupa trecerea prin firewall cu reguli mai cuprinzatoare sunt: \n");
	for (i = 0; i < nr_pachete; i++) {
		bool val = verify_by_firewall_more_complex(reguli, nr_reguli, traffic[i], where);
		if (val == 1) {
			printf("%s -> %s [%s]\n", traffic[i].ip_sursa, traffic[i].ip_destinatie, traffic[i].protocol);
		}
	}
	

	free(reguli);
	free(traffic);

	return 0;
}



void problema_fibo() {

	int n;
	int i, j;

	printf("Introduceti numarul n: ");
	scanf("%d", &n);

	int** mat = (int**)malloc((n + 1) * sizeof(int *));
	if (mat == NULL) {
		printf("Eroare la alocarea dinamica.");
		exit(0);
	}

	for (i = 0; i < n; i++) {
		mat[i] = (int*)malloc((n + 1) * sizeof(int));
	}

	int a = 0, b = 1, c = 1;
	mat[0][0] = 1;

	for (i = 0; i < n; i++) {
		if (i == 0) {
			for (j = 1; j < n; j++) {
				mat[i][j] = c % 10;
				a = b;
				b = c;
				c = a + b;
			}
		}
		else {
			for (j = 0; j < n; j++) {
				mat[i][j] = c % 10;
				a = b;
				b = c;
				c = a + b;
			}
		}
	}
	
	printf("Cerinta 1: \n");
	for (i = 0; i < n; i++) {
		for (j = 0; j < n; j++) {
			printf("%d ", mat[i][j]);
		}
		printf("\n");
	}


#pragma region dezalocari

	for (i = 0; i < n; i++) {
		free(mat[i]);
	}
	free(mat);

#pragma endregion


}

void afisare_pachete(FILE* fptr) {

	printf("\nCerinta 2: \n");

	char ip_sursa[20], ip_destinatie[20], protocol[5];

	ip_sursa[0] = '\0';
	ip_destinatie[0] = '\0';
	protocol[0] = '\0';

	char ch;
	int nr_linii = 0;
	int i;

	while ((ch = getc(fptr)) != EOF) {
		if (ch == '\n') {
			nr_linii++;
		}
	}
	nr_linii++;
	rewind(fptr);

	for (i = 0; i < nr_linii; i++) {
		fscanf(fptr, "%s %s %s", ip_sursa, ip_destinatie, protocol);
		printf("%s -> %s [%s]\n", ip_sursa, ip_destinatie, protocol);
	}
	printf("\n");

	fclose(fptr);
}

void read_firewall(rules** reguli, int *nr_reguli) {

	FILE *fp = fopen("reguli.txt", "r");
	if (fp == NULL) {
		printf("Eroare la deschiderea fisierului.");
		exit(0);
	}

	int i;
	char ch;

	while ((ch = getc(fp)) != EOF) {
		if (ch == '\n') {
			*nr_reguli = *nr_reguli + 1;
		}
	}
	rewind(fp);

	*reguli = (rules*)malloc((*nr_reguli) * sizeof(rules));
	if (*reguli == NULL) {
		printf("Eroare la alocarea dinamica.");
		exit(1);
	}

	for (i = 0; i < *nr_reguli; i++) {
		fscanf(fp, "%s %s %s %s", (*reguli)[i].permission, (*reguli)[i].address_source, (*reguli)[i].address_ip, (*reguli)[i].protocol);
		if (strcmp((*reguli)[i].address_source, "ALL") == 0) {
			(*reguli)[i].address_source[0] = '\0';
			strcat((*reguli)[i].permission, " ALL");
		}
	}
	
	fclose(fp);
}

void read_traffic(network_traffic** traffic, int* nr_pachete) {

	FILE* fp = fopen("traffic.txt", "r");
	if (fp == NULL) {
		printf("Eroare la alocarea dinamica.");
		exit(0);
	}

	int i; 
	char ch;

	while ((ch = getc(fp)) != EOF) {
		if (ch == '\n') {
			*nr_pachete = *nr_pachete + 1;
		}
	}
	rewind(fp);

	*traffic = (network_traffic*)malloc((*nr_pachete) * sizeof(network_traffic));
	if (*traffic == NULL) {
		printf("Eroare la alocarea dinamica.");
		exit(1);
	}

	for (i = 0; i < *nr_pachete; i++) {
		fscanf(fp, "%s %s %s", (*traffic)[i].ip_sursa, (*traffic)[i].ip_destinatie, (*traffic)[i].protocol);
	}

	fclose(fp);

}

void where_is_BLOCK_ALL(rules* reguli, int nr_reguli, int* where) {

	int i;

	for (i = 0; i < nr_reguli; i++) {
		if (strcmp(reguli[i].permission, "BLOCK ALL") == 0) {
			*where = i;
			break;
		}
	}

}

bool verify_by_firewall(rules* reguli, int nr_reguli, network_traffic traffic, int where) {

	int i;

	for (i = 0; i < nr_reguli; i++) {

		if (where == i){
			return 0;
		}

		if (strcmp(reguli[i].permission, "ALLOW") == 0) {

			if (strcmp(reguli[i].address_source, "OUTBOUND") == 0) {
				if (strcmp(reguli[i].address_ip, traffic.ip_destinatie) == 0 && strcmp(reguli[i].protocol, traffic.protocol) == 0) {
					return 1;
				}
			}
			else {

				if (strcmp(reguli[i].address_ip, traffic.ip_sursa) == 0 && strcmp(reguli[i].protocol, traffic.protocol) == 0) {
					return 1;
				}

			}

		}
		else if(strcmp(reguli[i].permission, "BLOCK") == 0){

			if (strcmp(reguli[i].address_source, "OUTBOUND") == 0) {
				if (strcmp(reguli[i].address_ip, traffic.ip_destinatie) == 0 && strcmp(reguli[i].protocol, traffic.protocol) == 0) {
					return 0;
				}
			}
			else {

				if (strcmp(reguli[i].address_ip, traffic.ip_sursa) == 0 && strcmp(reguli[i].protocol, traffic.protocol) == 0) {
					return 0;
				}

			}

		}

	}


}

bool verify(char *address_rules, char *address_traffic) {

	
	int i, j, n = 0, m = 0;
	int lungime_rules = strlen(address_rules);
	int lungime_traffic = strlen(address_traffic);

	i = 0, j = 0;


		while (i < lungime_rules) {
			
			char numar[5];
			char nr[5];
			numar[0] = '\0';

			while (address_rules[i] != '.') {
				if (address_rules[i] == '\0') {
					break;
				}
				numar[n] = address_rules[i];
				i++;
				n++;
			}
			numar[n] = '\0';

			while (j < lungime_traffic) {

				nr[0] = '\0';

				while (address_traffic[j] != '.') {
					if (address_traffic[j] == '\0') {
						break;
					}
					nr[m] = address_traffic[j];
					j++;
					m++;
				}
				nr[m] = '\0';
				break;
			}
		

			if (strcmp(numar, "*") == 0) {
				int val = atoi(nr);
				if (val < 0 || val > 255) {
					return false;
				}
			}
			else {

				if (strcmp(numar, nr)) {
					return false;
				}

			}
			i++;
			j++;
			n = 0;
			m = 0;
		}

		return true;

}

bool verify_by_firewall_more_complex(rules* reguli, int nr_reguli, network_traffic traffic, int where) {

	int i;

	for (i = 0; i < nr_reguli; i++) {
		
		if (where == i) {
			return 0;
		}

		if (strcmp(reguli[i].permission, "ALLOW") == 0) {

			if (strcmp(reguli[i].address_source, "OUTBOUND") == 0) {
				
				bool var = verify(reguli[i].address_ip, traffic.ip_destinatie);
				if (var != 0 && strcmp(reguli[i].protocol, traffic.protocol) == 0) {
					return 1;
				}

			}
			else {

				bool var = verify(reguli[i].address_ip, traffic.ip_sursa);
				if (var != 0 && strcmp(reguli[i].protocol, traffic.protocol) == 0) {
					return 1;
				}

			}

		}
		else if (strcmp(reguli[i].permission, "BLOCK") == 0) {

			if (strcmp(reguli[i].address_source, "OUTBOUND") == 0) {
				
				bool var = verify(reguli[i].address_ip, traffic.ip_destinatie);
				if (var == 0 && strcmp(reguli[i].protocol, traffic.protocol) == 0) {
					return 0;
				}

			}
			else {

				bool var = verify(reguli[i].address_ip, traffic.ip_sursa);
				if (var == 0 && strcmp(reguli[i].protocol, traffic.protocol) == 0) {
					return 0;
				}

			}

		}

	}

}



