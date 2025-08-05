#define _CRT_SECURE_NO_WARNINGS

#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<time.h>
#include<ctype.h>
#include"struct.h"
#include<stdbool.h>

void generare_chei(int n, FILE *fptr);
void citeste_chei(int n, FILE* fptr, pereche **nr_perechi);
void obfuscare_chei(int n, pereche* nr_perechi);
void generare_chei_tranzactii(int n, pereche* nr_perechi, num** nr_tranzactii);
void generare_numar_monezi(pereche* nr_perechi, num** nr_tranzactii);
void generare_tip_tr(pereche* nr_perechi, num** nr_tranzactii);
void print_transactions(num* nr_tranzactii, FILE* fptr);
void recognize_private_key(int n, pereche* nr_perechi, char cheie_salvata[10], FILE* fptr);
void print_monezi_Bob(num* nr_tranzactii, char cheie_salvata[10]);
void recalculari_tranzactii(num** nr_tranzactii, float *taxe_incasate, char cheie_salvata[10]);
void save_string(FILE* fptr, char* string_file, int lungime);
char* codificare(char* string_file, int lungime, int* lungime_cod);
char* decodificare(char* encoded_data, int lungime_cod, int* lungime);


static const char base64_chars[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";

int main(int argc, char **argv) {

	int n = atoi(argv[1]);
	srand(time(NULL));
	

    //printf("Introduceti numarul de chei: ");
	//scanf("%d", &n);

	FILE* fptr = fopen("keys.txt", "w");

	if (fptr == NULL) {
		printf("Eroare la deschiderea fisierului.");
		exit(0);
	}
	
	pereche *nr_perechi;

	generare_chei(n, fptr);
	citeste_chei(n, fptr, &nr_perechi);
	obfuscare_chei(n, nr_perechi);

	fptr = NULL;
	fptr = fopen("Bob.txt", "w");

	if (fptr == NULL) {
		printf("Eroare la deschiderea fisierului.");
		exit(1);
	}

	fprintf(fptr, "%s", nr_perechi[0].cheie_privata);

	fclose(fptr);


	num* nr_tranzactii = (num*)malloc(6 * sizeof(num));

	if (nr_tranzactii == NULL) {
		printf("Eroare la alocarea dinamica.");
		exit(2);
	}

	generare_chei_tranzactii(n, nr_perechi, &nr_tranzactii);
	generare_numar_monezi(nr_perechi, &nr_tranzactii);
	generare_tip_tr(nr_perechi, &nr_tranzactii);

	fptr = NULL;

	fptr = fopen("transaction.txt", "w");
	if (fptr == NULL) {
		printf("Eroare la citirea fisierului.");
		exit(3);
	}

	print_transactions(nr_tranzactii, fptr);


	fptr = fopen("Bob.txt", "r");
	char cheie_salvata[10];

	recognize_private_key(n, nr_perechi, cheie_salvata, fptr);
	print_monezi_Bob(nr_tranzactii, cheie_salvata);

	float taxe_incasate = 0.0;

	recalculari_tranzactii(&nr_tranzactii, &taxe_incasate, cheie_salvata);
	print_monezi_Bob(nr_tranzactii, cheie_salvata);

	printf("Valoarea tuturor taxelor incasate in monezi virtuale este: %.2f\n", taxe_incasate);
	
/*
	fptr = NULL;

	fptr = fopen("file.bin", "r");

	if (fptr == NULL) {
		printf("Eroare la deschiderea fisierului.");
		exit(4);
	}

	fseek(fptr, 0, 2);
	int lungime = ftell(fptr);
	rewind(fptr);

	char* string_file = (char*)malloc((lungime + 1) * sizeof(char));
	int lungime_cod = 0;
	if (string_file == NULL) {
		printf("Eroare la alocarea dinamica.");
		exit(5);
	}

	save_string(fptr, string_file, lungime);

	char* encoded_data = codificare(string_file, lungime, &lungime_cod);

	char* decoded = decodificare(encoded_data, lungime_cod, &lungime);

	printf("%s", decoded);

	free(nr_perechi);
	free(string_file);
	free(encoded_data);
*/
	return 0;
}


void generare_chei(int n, FILE *fptr) {

	int numar = 0, i, j;
	char cheie[10];
	cheie[0] = '\0';

	fprintf(fptr, "%d\n", n);

	for (i = 0; i < n; i++) {
		
		for (j = 0; j < 9; j++) {
			cheie[j] = rand() % (126 - 33 + 1) + 33;
		}
		cheie[j] = '\0';
		fprintf(fptr, "%s \t ", cheie);

		for (j = 0; j < 9; j++) {
			cheie[j] = rand() % (126 - 33 + 1) + 33;
		}
		cheie[j] = '\0';
		fprintf(fptr, "%s\n", cheie);
		cheie[0] = '\0';

	}
	
	fclose(fptr);
}

void citeste_chei(int n, FILE* fptr, pereche **nr_perechi) {

	int i;

	fptr = fopen("keys.txt", "r");

	if (fptr == NULL) {
		printf("Eroare la deschiderea fisierului.");
		exit(0);
	}
    
	*nr_perechi = (pereche*)malloc((n + 1) * sizeof(pereche));

	if (nr_perechi == NULL) {
		printf("Eroare la alocarea dinamica.");
		exit(1);
	}

	int temp;
	fscanf(fptr, "%d", &temp);
	fseek(fptr, 1, 1);

	for (i = 0; i < n; i++) {
		fscanf(fptr, "%s", (*nr_perechi)[i].cheie_privata);
		fscanf(fptr, "%s", (*nr_perechi)[i].cheie_publica);
	}

	fclose(fptr);

}

void obfuscare_chei(int n, pereche* nr_perechi) {

	int i, j;
	int lungime;

	for (i = 0; i < n; i++) {

		lungime = strlen(nr_perechi[i].cheie_privata);
		printf("PrivateKey: ");

		for (j = 0; j < lungime; j++) {
			if (isalnum(nr_perechi[i].cheie_privata[j])) {
				printf("*");
			}
			else {
				printf("+");
			}
		}
		printf(", PublicKey :%s \n", nr_perechi[i].cheie_publica);
	}

}

void generare_chei_tranzactii(int n, pereche* nr_perechi, num** nr_tranzactii) {

	int i;
	int j;
	int index;

	for (i = 0; i < 5; i++) {
	    index = rand() % n;
		strcpy((*nr_tranzactii)[i].cheia_publica, nr_perechi[index].cheie_publica);

	}


}

void generare_numar_monezi(pereche* nr_perechi, num** nr_tranzactii) {

	float c1, c2;
	float impartire = 0;
	int i;
	
	for (i = 0; i < 5; i++) {

		c1 = rand() % 10;
		c2 = rand() % 10;
		impartire = rand() % 3;

		if (impartire == 0) {
			(*nr_tranzactii)[i].numar_monezi = (float)c1 * 10 + c2;
		}
		else if (impartire == 1) {
			(*nr_tranzactii)[i].numar_monezi = (float)(c1 * 10 + c2) / 10.0;
		}
		else if (impartire == 2) {
			(*nr_tranzactii)[i].numar_monezi = (float)(c1 * 10 + c2 * 10) / 100.0;
		}

	}

}

void generare_tip_tr(pereche* nr_perechi, num** nr_tranzactii) {

	bool var = 0;
	int i;

	for (i = 0; i < 5; i++) {

		var = rand() % 2;

		if (var == 0) {
			strcpy((*nr_tranzactii)[i].tip_tr, "Send");
		}
		else if (var == 1) {
			strcpy((*nr_tranzactii)[i].tip_tr, "Receive");
		}
	}

}

void print_transactions(num* nr_tranzactii, FILE *fptr) {

	int i;

	for (i = 0; i < 5; i++) {
		fprintf(fptr, "%s: (%.2f) %s\n", nr_tranzactii[i].tip_tr, nr_tranzactii[i].numar_monezi, nr_tranzactii[i].cheia_publica);
	}

	fclose(fptr);

}

void recognize_private_key(int n, pereche* nr_perechi, char cheie_salvata[10], FILE* fptr) {

	int i;
	char cheie_prv[10];

	fscanf(fptr, "%s", cheie_prv);
	fclose(fptr);

	for (i = 0; i < n; i++) {
		if (strcmp(cheie_prv, nr_perechi[i].cheie_privata) == 0) {
			strcpy(cheie_salvata, nr_perechi[i].cheie_publica);
			break;
		}
	}

	
}

void print_monezi_Bob(num* nr_tranzactii, char cheie_salvata[10]) {

	int i;
	
	float suma = 0;

	
	for (i = 0; i < 5; i++) {
		if (strcmp(nr_tranzactii[i].cheia_publica, cheie_salvata) == 0) {
			if (strcmp(nr_tranzactii[i].tip_tr, "Send") == 0) {
				suma -= nr_tranzactii[i].numar_monezi;
			}
			else {
				suma += nr_tranzactii[i].numar_monezi;
			}
		}
	}
	
	printf("Bob detine %.2f monezi virtuale.\n", suma);
}

void recalculari_tranzactii(num** nr_tranzactii, float *taxe_incasate, char cheie_salvata[10]) {

	int i;

	for (i = 0; i < 5; i++) {

		if (strcmp((*nr_tranzactii)[i].tip_tr, "Send") == 0) {
			*taxe_incasate = *taxe_incasate + (*nr_tranzactii)[i].numar_monezi * 0.01;
			(*nr_tranzactii)[i].numar_monezi = (*nr_tranzactii)[i].numar_monezi - (*nr_tranzactii)[i].numar_monezi * 0.01;	
		}

	}

}

void save_string(FILE* fptr, char *string_file, int lungime) {

	char ch;
	int n = 0;
	int i = 0;

	fscanf(fptr, "%c", &ch);

	while (i < lungime) {
		string_file[n] = ch;
		n++;
		i++;
		fscanf(fptr, "%c", &ch);
	}
	
	string_file[n - 2] = '\0';	

}

char* codificare(char* string_file, int lungime, int *lungime_cod) {

	int encoded_length = 4 * ((lungime + 2) / 3);
	char* encoded_data = (char *)malloc(encoded_length + 1);
	if (encoded_data == NULL) {
		printf("Eroare la alocarea dinamica.");
		return 0;
	}

	int i, j;

	for (i = 0, j = 0; i < lungime;) {
		unsigned int octet_a = i < lungime ? string_file[i++] : 0;
		unsigned int octet_b = i < lungime ? string_file[i++] : 0;
		unsigned int octet_c = i < lungime ? string_file[i++] : 0;

		unsigned int triple = (octet_a << 16) | (octet_b << 8) | octet_c;
		
		encoded_data[j++] = base64_chars[(triple >> 18) & 0x3F];
		encoded_data[j++] = base64_chars[(triple >> 12) && 0x3F];
		encoded_data[j ++] = (i > lungime + 1) ? '=' : base64_chars[(triple >> 6) & 0x3F];
		encoded_data[j++] = (i > lungime) ? '=' : base64_chars[triple & 0x3F];
	
	}
	encoded_data[encoded_length] = '\0';

	if (lungime_cod) {
		*lungime_cod = encoded_length;
	}

	return encoded_data;

}

char* decodificare(char* encoded_data, int lungime_cod, int* lungime) {

	if (lungime_cod % 4) {
		return 0;
	}

	int decoded_length = lungime_cod / 4 * 3;
	if (encoded_data[lungime_cod - 1] == '=') {
		lungime_cod--;
	}
	if (encoded_data[lungime_cod - 2] == '=') {
		lungime_cod--;
	}

	char* decoded_data = (char*)malloc(lungime_cod);
	if (decoded_data == NULL) {
		return 0;
	}

	unsigned int sextet_a, sextet_b, sextet_c, sextet_d;
	unsigned int triple;
	int i, j;

	for (i = 0, j = 0; i < lungime_cod;) {
		sextet_a = encoded_data[i] == '=' ? 0 & i++ : strchr(base64_chars, encoded_data[i++]) - base64_chars;
		sextet_b = encoded_data[i] == '=' ? 0 & i++ : strchr(base64_chars, encoded_data[i++]) - base64_chars;
		sextet_c = encoded_data[i] == '=' ? 0 & i++ : strchr(base64_chars, encoded_data[i++]) - base64_chars;
		sextet_d = encoded_data[i] == '=' ? 0 & i++ : strchr(base64_chars, encoded_data[i++]) - base64_chars;

		triple = (sextet_a << 18) | (sextet_b << 12) | (sextet_c << 6) | sextet_d;

		if (j < decoded_length) decoded_data[j++] = (triple >> 16) & 0xFF;
		if (j < decoded_length) decoded_data[j++] = (triple >> 8) & 0xFF;
		if (j < decoded_length) decoded_data[j++] = triple & 0xFF;
	}

	if (lungime) *lungime = decoded_length;
	return decoded_data;

}