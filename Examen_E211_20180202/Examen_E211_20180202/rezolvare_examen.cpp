#define _CRT_SECURE_NO_WARNINGS

#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include<time.h>
#include<stdbool.h>

typedef struct {

	char private_key[10];
	char public_key[10];

}keys;

typedef struct {

	char transaction_type[10];
	float num_of_coins;
	char public_key[10];

}transactions;


void check_file(FILE* fptr) {
	if (fptr == NULL) {
		printf("Eroare la deschiderea fisierului.");
		EXIT_FAILURE;
	}
}

void check_dynamic_allocation(void* allocated_thing) {
	if (allocated_thing == NULL) {
		printf("Eroare la alocarea dinamica.");
		EXIT_FAILURE;
	}
}

int get_lines_from_file(const char* filename) {

	FILE* fptr = fopen(filename, "r");
	int num_of_lines = 0;
	char ch;
	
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
	char ch;
	int l = 0, lmax = 0;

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

	fclose(fptr);
	return lmax;
}

keys* generate_pairs_of_keys(int num_keys) {
	
	//srand(time(NULL));
	keys* key = (keys*)malloc(num_keys * sizeof(keys));
	check_dynamic_allocation(key);
	int i, j;

	for (i = 0; i < num_keys; i++) {
		for (j = 0; j < 9; j++) {
			key[i].private_key[j] = rand() % (126 - 33 + 1) + 33;
			key[i].public_key[j] = rand() % (126 - 33 + 1) + 33;
		}
		key[i].private_key[9] = '\0';
		key[i].public_key[9] = '\0';
	}
	
	return key;
}

void print_pairs_of_keys_in_file(const char* filename, keys* key, int num_keys) {

	FILE* fptr = fopen(filename, "w");
	check_file(fptr);
	int i;

	fprintf(fptr, "%d\n", num_keys);
	for (i = 0; i < num_keys; i++) {
		fprintf(fptr, "%s %s\n", key[i].private_key, key[i].public_key);
	}

	fclose(fptr);
}

void print_pairs_of_keys(keys* key, int num_keys) {

	int i;

	for (i = 0; i < num_keys; i++) {
		printf("%s\t%s\n", key[i].private_key, key[i].public_key);
	}
	printf("\n");
}

bool check_alphanumerical_character(char ch) {

	if ('a' <= ch && ch <= 'z') {
		return true;
	}

	if ('A' <= ch && ch <= 'Z') {
		return true;
	}

	if (strchr("0123456789", ch)) {
		return true;
	}

	return false;
}

void print_ofuscated_keys(keys* key, int num_keys) {

	int i, j;
	int private_key_length;

	for (i = 0; i < num_keys; i++) {
		private_key_length = strlen(key[i].private_key);
		printf("PrivateKey: ");
		for (j = 0; j < private_key_length; j++) {
			if (check_alphanumerical_character(key[i].private_key[j]) == true) {
				printf("*");
			}
			else {
				printf("+");
			}
		}
		printf(", PublicKey: %s\n", key[i].public_key);
	}

	printf("\n");
}

char* read_key_from_file(const char* filename) {

	FILE* fptr = fopen(filename, "r");
	check_file(fptr);
	char* cheie_pers = (char*)malloc(10 * sizeof(char));
	check_dynamic_allocation(cheie_pers);
	fscanf(fptr, "%s", cheie_pers);
	fclose(fptr);
	return cheie_pers;

}

transactions* read_transactions(const char* filename, int num_transactions) {

	transactions* tranzactii = (transactions*)malloc(num_transactions * sizeof(transactions));
	FILE* fptr = fopen(filename, "r");
	check_file(fptr);
	int length = get_max_length_of_a_line(filename);
	char* sir = (char*)malloc((length + 2) * sizeof(char));
	check_dynamic_allocation(sir);
	int i;

	for (i = 0; i < num_transactions; i++) {
		fgets(sir, length + 2, fptr);
		sir[strcspn(sir, "\n")] = '\0';
		sscanf(sir, "%[^:]: (%f) %[^\n]", tranzactii[i].transaction_type, &tranzactii[i].num_of_coins, tranzactii[i].public_key);
		sir[0] = '\0';
	}


	fclose(fptr);
	free(sir);

	return tranzactii;
}

float find_number_of_coins_of_a_person(transactions* tranzactii, int num_transactions, char *cheie_pers, keys* key, int num_keys) {

	float num_coins = 0.0;
	int i;

	//aflam cheia publica coresp. cheii private
	char cheie_publica[10];

	cheie_publica[0] = '\0';
	for (i = 0; i < num_keys; i++) {
		if (strcmp(cheie_pers, key[i].private_key) == 0) {
			strcpy(cheie_publica, key[i].public_key);
			break;
		}
	}

	if (cheie_publica[0] != '\0') {
		for (i = 0; i < num_transactions; i++) {
			if (strcmp(cheie_publica, tranzactii[i].public_key) == 0) {
				if (strcmp("Send", tranzactii[i].transaction_type) == 0) {
					num_coins = num_coins - tranzactii[i].num_of_coins;
				}
				if (strcmp("Receive", tranzactii[i].transaction_type) == 0) {
					num_coins = num_coins + tranzactii[i].num_of_coins;
				}
			}
		}
	}
	return num_coins;
}

float find_num_coins_after_recalculation(transactions* tranzactii, int num_transactions, char* cheie_pers, keys* key, int num_keys) {

	int i;
	float num_coins = 0.0;

	//aflam cheia publica coresp. cheii private
	char cheie_publica[10];

	cheie_publica[0] = '\0';
	for (i = 0; i < num_keys; i++) {
		if (strcmp(cheie_pers, key[i].private_key) == 0) {
			strcpy(cheie_publica, key[i].public_key);
			break;
		}
	}

	if (cheie_publica[0] != '\0') {
		for (i = 0; i < num_transactions; i++) {
			if (strcmp(cheie_publica, tranzactii[i].public_key) == 0) {
				if (strcmp("Send", tranzactii[i].transaction_type) == 0) {
					num_coins = num_coins - (tranzactii[i].num_of_coins + 0.01 * tranzactii[i].num_of_coins);
				}
				if (strcmp("Receive", tranzactii[i].transaction_type) == 0) {
					num_coins = num_coins + tranzactii[i].num_of_coins;
				}
			}
		}
	}

	return num_coins;

}

float calculate_taxes(transactions* tranzactii, int num_transactions) {

	float val_taxe = 0.0;
	int i;

	for (i = 0; i < num_transactions; i++) {
		if (strcmp("Send", tranzactii[i].transaction_type) == 0) {
			val_taxe = val_taxe + 0.01 * tranzactii[i].num_of_coins;
		}
	}

	return val_taxe;
}

int main(int argc, char** argv) {


	int num_keys = atof(argv[1]);
	keys* key = generate_pairs_of_keys(num_keys);
	print_pairs_of_keys_in_file("keys.txt", key, num_keys);
	print_pairs_of_keys(key, num_keys);
	print_ofuscated_keys(key, num_keys);
	
	char *cheie_pers = read_key_from_file("Bob.txt");
	int num_transactions = get_lines_from_file("transactions.txt");
	transactions* tranzactii = read_transactions("transactions.txt", num_transactions);
	float num_coins = find_number_of_coins_of_a_person(tranzactii, num_transactions, cheie_pers, key, num_keys);
	printf("Numarul de monede al lui Bob este: %.2f\n\n", num_coins);
	num_coins = find_num_coins_after_recalculation(tranzactii, num_transactions, cheie_pers, key, num_keys);
	printf("Numarul de monede al lui Bob dupa recalculare este: %.2f\n\n", num_coins);
	float val_taxe = calculate_taxes(tranzactii, num_transactions);
	printf("Valoarea in monezi virtuale a tuturor taxelor incasate este: %.2f\n\n", val_taxe);


	#pragma region dezalocari
	free(key);
	free(cheie_pers);
	free(tranzactii);
	#pragma endregion

	return 0;
}