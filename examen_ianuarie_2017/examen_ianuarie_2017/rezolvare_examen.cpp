#define _CRT_SECURE_NO_WARNINGS

#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<stdbool.h>

typedef struct {

	char nume_utilizator[25];
	char parola[50];

}user;

typedef struct {

	char nume_utilizator[25];
	char** parola;
	int nr_parole;

}user_advanced;


void check_file(FILE* fptr) {
	if (fptr == NULL) {
		printf("Eroare la deschiderea fisierului.");
		EXIT_FAILURE;
	}
}

void check_dynamic_allocation1(void* dynamic_thing) {
	if (dynamic_thing == NULL) {
		printf("Eroare la alocarea dinamica.");
		EXIT_FAILURE;
	}
}

int get_lines_from_file(const char* filename) {

	FILE* fptr = fopen(filename, "r");
	check_file(fptr);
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

user* read_users(const char* filename, int nr_useri) {
	
	FILE* fptr = fopen(filename, "r");
	check_file(fptr);
	int i;
	user* users = (user*)malloc(nr_useri * sizeof(user));
	check_dynamic_allocation1(users);

	for (i = 0; i < nr_useri; i++) {
		fscanf(fptr, "%s %s\n", users[i].nume_utilizator, users[i].parola);
	}

	fclose(fptr);
	return users;
}

void print_users(user* users, int nr_useri) {

	int i;
	printf("Utilizatorii sistemului IT sunt: \n");
	for (i = 0; i < nr_useri; i++) {
		printf("%s\n", users[i].nume_utilizator);
	}
	printf("\n");

}

void check_credentials(user* users, int nr_useri, char* nume_utilizator, char* parola) {

	bool exista = false;
	int i;

	for (i = 0; i < nr_useri && exista == false; i++) {
		if (strcmp(nume_utilizator, users[i].nume_utilizator) == 0 && strcmp(parola, users[i].parola) == 0) {
			printf("Seria de credentiale exista in fisier.\n\n");
			exista = true;
		}
	}

	if (exista == false) {
		printf("Seria de credentiale nu exista in fisier.\n\n");
	}

}

void create_file(const char* filename) {

	FILE* fptr = fopen(filename, "w");
	check_file(fptr);
	fclose(fptr);
}

void add_total_users_in_file(const char* filename, int nr_useri) {

	FILE* fptr = fopen(filename, "a");
	check_file(fptr);
	fprintf(fptr, "Numarul total de utilizatori este: %d\n", nr_useri);
	fclose(fptr);

}

int find_number_of_users_with_same_name(user* users, int nr_useri) {

	int i, j;
	int count = 0;

	for (i = 0; i < nr_useri - 1; i++) {
		for (j = i + 1; j < nr_useri; j++) {
			if (strcmp(users[i].nume_utilizator, users[j].nume_utilizator) == 0) {
				count++;
			}
		}
		
	}
	
	return count;
}

void add_number_of_same_users_in_file(const char* filename, int same_users) {
	
	FILE* fptr = fopen(filename, "a");
	check_file(fptr);
	fprintf(fptr, "Numarul de utilizatori al caror nume se repeta este: %d\n", same_users);
	fclose(fptr);

}

void print_same_users_and_passwords(const char* filename, user* users, int nr_useri) {

	FILE* fptr = fopen(filename, "a");
	check_file(fptr);
	int i, j, k;
	user* users_aux = read_users("accounts.txt", nr_useri);
	check_dynamic_allocation1(users_aux);

	for (i = 0; i < nr_useri - 1; i++) {
		for (j = i + 1; j < nr_useri; j++) {
			if (strcmp(users_aux[i].nume_utilizator, users_aux[j].nume_utilizator) == 0) {
				fprintf(fptr, "Numele utlizatorului cu mai multe parole este: %s\n", users_aux[i].nume_utilizator);
				fprintf(fptr, "Parolele sunt: \n");
				for (k = 0; k < nr_useri; k++) {
					if (strcmp(users_aux[i].nume_utilizator, users_aux[k].nume_utilizator) == 0) {
						fprintf(fptr, "%s\n", users_aux[k].parola);
					}
				}
				for (k = 1; k < nr_useri; k++) {
					if (strcmp(users_aux[i].nume_utilizator, users_aux[k].nume_utilizator) == 0) {
						users_aux[k].nume_utilizator[0] = '\0';
					}
				}
			}
		}
	}
	
	free(users_aux);
	fclose(fptr);
}

void modify_user(const char* filename, user** users, int nr_useri) {

	char nume_utilizator[25];
	int i;
	char optiune;
	user* users_modify = read_users(filename, nr_useri);
	check_dynamic_allocation1(users_modify);

	printf("Introduceti numele utilizatorului a caror detalii doriti sa le modificati: ");
	scanf("%s", nume_utilizator);
	getc(stdin);
	
	for (i = 0; i < nr_useri; i++) {
		if (strcmp(nume_utilizator, users_modify[i].nume_utilizator) == 0) {
			
			printf("Utilizator gasit in baza de date.\n");
			printf("Ce credentiale doriti sa modificati?\n");
			printf("1.nume utilizator\n");
			printf("2.parola\n");
			printf("3.nume utilizator si parola\n");
			
			printf("Introduceti optiunea dorita: ");
			scanf("%c", &optiune);
			if (optiune == '1') {
				users_modify[i].nume_utilizator[0] = '\0';
				printf("Introduceti noul nume de utilizator: ");
				scanf("%s", users_modify[i].nume_utilizator);
			}
			else if (optiune == '2') {
				users_modify[i].parola[0] = '\0';
				printf("Introduceti noua parola a utilizatorului: ");
				scanf("%s", users_modify[i].parola);
			}
			else if (optiune == '3') {
				users_modify[i].nume_utilizator[0] = '\0';
				printf("Introduceti noul nume de utilizator: ");
				scanf("%s", users_modify[i].nume_utilizator);
				users_modify[i].parola[0] = '\0';
				printf("Introduceti noua parola a utilizatorului: ");
				scanf("%s", users_modify[i].parola);
			}
			else {
				printf("Aceasta optiune nu exista.");
				exit(0);
			}
		}
	}

	*users = users_modify;

}

void print_users_to_file(const char* filename, user* users, int nr_useri) {

	FILE* fptr = fopen(filename, "w");
	check_file(fptr);
	int i;

	for (i = 0; i < nr_useri; i++) {
		fprintf(fptr, "%s %s\n", users[i].nume_utilizator, users[i].parola);
	}

	fclose(fptr);
}

user_advanced* select_accounts(user* users, int nr_useri, int nr_useri2, const char* filename) {

	int i, j;
	int index = 0;
	int nr_parole = 0;
	int nr_utilizatori_id = 0;
	user_advanced* users2 = (user_advanced*)malloc((nr_useri2 + 1) * sizeof(user_advanced));
	user* users_aux1 = read_users(filename, nr_useri);
	check_dynamic_allocation1(users_aux1);
	user* users_aux2 = read_users(filename, nr_useri);
	check_dynamic_allocation1(users_aux2);

	// introducem utilizatorii in users2

	for (i = 0; i < nr_useri; i++) {
		if (users_aux1[i].nume_utilizator[0] != '\0') {
			strcpy(users2[index].nume_utilizator, users_aux1[i].nume_utilizator);
			index++;
			for (j = 1; j < nr_useri; j++) {
				if (strcmp(users_aux1[i].nume_utilizator, users_aux1[j].nume_utilizator) == 0 && i != j) {
					users_aux1[j].nume_utilizator[0] = '\0';
				}
			}
			users_aux1[i].nume_utilizator[0] = '\0';
		}
	}

	// introducem parolele in structura noua 

	index = 0;
	for (i = 0; i < nr_useri2; i++) {
		for (j = 0; j < nr_useri; j++) {
			if (strcmp(users2[i].nume_utilizator, users_aux2[j].nume_utilizator) == 0) {
				nr_parole++;
			}
		}
		users2[i].parola = (char**)malloc(nr_parole * sizeof(char*));
		if (users2[i].parola == NULL) {
			printf("Eroare la alocarea dinamica.");
			EXIT_FAILURE;
		}
		users2[i].nr_parole = nr_parole;
		for (j = 0; j < nr_parole; j++) {
			users2[i].parola[j] = (char*)malloc(50 * sizeof(char));
			if (users2[i].parola[j] == NULL) {
				printf("Eroare la alocarea dinamica.");
				EXIT_FAILURE;
			}
		}
		for (j = 0; j < nr_useri; j++) {
			if (strcmp(users2[i].nume_utilizator, users_aux2[j].nume_utilizator) == 0) {
				strcpy(users2[i].parola[index], users_aux2[j].parola);
				index++;
			}
		}
		nr_parole = 0;
		index = 0;
	}

	
	free(users_aux1);
	free(users_aux2);
	return users2;
}

void order_selected_accounts(user_advanced** users2, int nr_useri2) {

	int i, j;
	user_advanced* user_aux = *users2;
	user_advanced aux;
	
	for (i = 0; i < nr_useri2 - 1; i++) {
		for (j = i + 1; j < nr_useri2; j++) {
			if (strcmp(user_aux[i].nume_utilizator, user_aux[j].nume_utilizator) > 0) {
				aux = user_aux[i];
				user_aux[i] = user_aux[j];
				user_aux[j] = aux;
			}
		}
	}

	*users2 = user_aux;

}

bool check_password(char* password) {

	bool litere_mari = false;
	bool litere_mici = false;
	bool cifre = false;
	int length = strlen(password);
	int i;

	for (i = 0; i < length; i++) {
		if ('A' <= password[i] && password[i] <= 'Z') {
			litere_mari = true;
		}
		if ('a' <= password[i] && password[i] <= 'z') {
			litere_mici = true;
		}
		if (strchr("0123456789", password[i])) {
			cifre = true;
		}
	}
	
	if (litere_mari == true && litere_mici == true && cifre == true) {
		return true;
	}

	return false;
}

void print_selected_accounts_in_file(const char* filename, user_advanced* users2, int nr_useri2) {

	FILE* fptr = fopen(filename, "w");
	check_file(fptr);
	int i, j, k;
	int length = 0;
	bool inregistrat = false;
	int conturi_neinregistrate = 0;

	for (i = 0; i < nr_useri2; i++) {
		for (j = 0; j < users2[i].nr_parole; j++) {
			if (strlen(users2[i].parola[j]) > length) {
				length = strlen(users2[i].parola[j]);
			}
		}
		for (j = 0; j < users2[i].nr_parole; j++) {
			if (strlen(users2[i].parola[j]) == length && check_password(users2[i].parola[j]) == true) {
				fprintf(fptr, "Nume utilizator: %s\n", users2[i].nume_utilizator);
				fprintf(fptr, "Parola: %s\n", users2[i].parola[j]);
				inregistrat = true;
				break;
			}
		}
		if (inregistrat == false) {
			conturi_neinregistrate++;
		}
		length = 0;
		inregistrat = false;
	}
	
	fprintf(fptr, "Numarul de conturi neinregistrate este: %d\n", conturi_neinregistrate);
	fclose(fptr);
}

int find_length_of_key(const char* filename) {

	FILE* fptr = fopen(filename, "rb");
	check_file(fptr);
	fseek(fptr, 0, 2);
	int length = ftell(fptr);
	fclose(fptr);
	return length;
	
}

char* read_key(const char* filename, int key_length) {

	char* key = (char*)malloc(key_length * sizeof(char));
	check_dynamic_allocation1(key);
	FILE* fptr = fopen(filename, "rb");
	check_file(fptr);
	fread(key, 1, key_length, fptr);
	fclose(fptr);

	return key;
}


void add(bool a, bool b, bool carry_in, bool* suma, bool* carry_out)
{
	*suma = a ^ b ^ carry_in;
	*carry_out = (a & b) | ((a | b) & carry_in);
}

void add_8bit(int num1, int num2, int* result) {
	bool carry_in = false, suma = false, carry_out = false;
	*result = 0;

	for (int i = 0; i < 8; i++) {
		bool bit1 = (num1 >> i) & 1;
		bool bit2 = (num2 >> i) & 1;

		add(bit1, bit2, carry_in, &suma, &carry_out);
		*result |= (suma << i);

		carry_in = carry_out;
	}

	// Adaugam eventualul carry out pe bitul al 9-lea
	if (carry_out) {
		*result |= (1 << 8);
	}
}

int main(int argc, char** argv) {

	int i, j;
	int nr_useri = get_lines_from_file("accounts.txt");
	user* users = read_users("accounts.txt", nr_useri);
	print_users(users, nr_useri);

	char* nume_utilizator = _strdup(argv[1]);
	char* parola = _strdup(argv[2]);
	check_credentials(users, nr_useri, nume_utilizator, parola);

	create_file("out.txt");
	add_total_users_in_file("out.txt", nr_useri);
	int same_users = find_number_of_users_with_same_name(users, nr_useri);
	add_number_of_same_users_in_file("out.txt", same_users);
	print_same_users_and_passwords("out.txt", users, nr_useri);
	modify_user("accounts.txt", &users, nr_useri);
	print_users_to_file("accounts.txt", users, nr_useri);

	int nr_useri2 = nr_useri - same_users;
	user_advanced* users2 = select_accounts(users, nr_useri, nr_useri2, "accounts.txt");
	order_selected_accounts(&users2, nr_useri2);
	print_selected_accounts_in_file("passw.in", users2, nr_useri2);

	int key_length = find_length_of_key("key.bin");
	char* key = read_key("key.bin", key_length);


	#pragma region dezalocari
	free(users);
	free(nume_utilizator);
	free(parola);
	for (i = 0; i < nr_useri2; i++) {
		for (j = 0; j < users2[i].nr_parole; j++) {
			free(users2[i].parola[j]);
		}
		free(users2[i].parola);
	}
	free(users2);
	free(key);
	#pragma endregion

	return 0;
}
