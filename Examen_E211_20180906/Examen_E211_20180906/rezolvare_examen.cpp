#define _CRT_SECURE_NO_WARNINGS

#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include<stdbool.h>

typedef struct {

	char nume_contact[25];
	char prenume_contact[25];
	char numar_telefon[15];
	char email[35];

}contact;

typedef struct {

	char denumire_contact[35];
	char denumire_fisier[35];
	contact contacte;

}agenda_telefonica;


int get_lines_from_file(const char* filename) {

	FILE* fptr = fopen(filename, "r");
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

agenda_telefonica* read_agenda(const char* filename, int nr_contacte) {

	FILE* fptr = fopen(filename, "r");
	FILE* f;
	int i, j;
	agenda_telefonica* agenda = (agenda_telefonica*)malloc(nr_contacte * sizeof(agenda_telefonica));

	for (i = 0; i < nr_contacte; i++) {
		
		fgets(agenda[i].denumire_contact, 35, fptr);
		agenda[i].denumire_contact[strlen(agenda[i].denumire_contact) - 1] = '\0';
		strcpy(agenda[i].denumire_fisier, agenda[i].denumire_contact);
		strcat(agenda[i].denumire_fisier, ".txt");
		
		
		f = fopen(agenda[i].denumire_fisier, "r");
		fgets(agenda[i].contacte.nume_contact, 25, f);
		fgets(agenda[i].contacte.prenume_contact, 25, f);
		fscanf(f, "%s%s", agenda[i].contacte.numar_telefon, agenda[i].contacte.email);
		agenda[i].contacte.nume_contact[strlen(agenda[i].contacte.nume_contact) - 1] = '\0';
		agenda[i].contacte.prenume_contact[strlen(agenda[i].contacte.prenume_contact) - 1] = '\0';
		fclose(f);

	}

	fclose(fptr);
	return agenda;
}

void print_agenda(agenda_telefonica* agenda, int nr_contacte) {

	int i;
	printf("Continutul agendei telefonice este: \n\n");

	for (i = 0; i < nr_contacte; i++) {
		printf("Denumire contact: %s\n", agenda[i].denumire_contact);
		printf("Nume contact: %s\n", agenda[i].contacte.nume_contact);
		printf("Prenume contact: %s\n", agenda[i].contacte.prenume_contact);
		printf("Numar telefon contact: %s\n", agenda[i].contacte.numar_telefon);
		printf("Email contact: %s\n\n", agenda[i].contacte.email);
	}

}

void find_contacts(agenda_telefonica* agenda, int nr_contacte) {

	int i, j;
	int lungime_prefix;
	char prefix[35];
	bool identice = true;
	
	printf("Introduceti un prefix pentru identificarea contactului dorit: ");
	fgets(prefix, 35, stdin);
	prefix[strlen(prefix) - 1] = '\0';
	lungime_prefix = strlen(prefix);

	printf("Contactele gasite sunt: \n");
	for (i = 0; i < nr_contacte; i++) {
		for (j = 0; j < lungime_prefix; j++) {
			if (prefix[j] != agenda[i].denumire_contact[j]) {
				identice = false;
				break;
			}
		}
		if (identice == true) {
			printf("%s\n", agenda[i].denumire_contact);
		}
		identice = true;
	}

	printf("\n");

}

void delete_contact(const char* filename, agenda_telefonica** agenda, int* nr_contacte) {

	char denumire_contact[35];
	bool gasit = false;
	printf("Introduceti denumirea contactului pe care doriti sa il stergeti: ");
	fgets(denumire_contact, 35, stdin);
	denumire_contact[strlen(denumire_contact) - 1] = '\0';

	int i;
	for (i = 0; i < *nr_contacte; i++) {
		if (strcmp((*agenda)[i].denumire_contact, denumire_contact) == 0) {
			(*agenda)[i].denumire_contact[0] = '\0';
			gasit = true;
			break;
		}
	}

	if (gasit == false) {
		printf("Nu am gasit contactul in agenda.");
		exit(0);
	}
	

	FILE* fptr = fopen(filename, "w");
	if (fptr == NULL) {
		printf("Eroare la deschiderea fisierului.");
		exit(0);
	}
	for (i = 0; i < *nr_contacte; i++) {
		if ((*agenda)[i].denumire_contact[0] != '\0') {
			fprintf(fptr, "%s\n", (*agenda)[i].denumire_contact);
		}
	}

	fclose(fptr);
	free(*agenda);
	*nr_contacte = *nr_contacte - 1;
	agenda_telefonica* agenda_tel = (agenda_telefonica*)malloc(*nr_contacte * sizeof(agenda_telefonica));
	agenda_tel = read_agenda(filename, *nr_contacte);
	*agenda = agenda_tel;

}

void modify_contact_number(agenda_telefonica* agenda, int nr_contacte) {

	FILE* fptr = NULL;
	char denumire_contact[35];
	int i;
	bool gasit = false;

	printf("Introduceti contactul al carui numar de telefon doriti sa il modificati: ");
	fgets(denumire_contact, 35, stdin);
	denumire_contact[strlen(denumire_contact) - 1] = '\0';

	// verificare existenta contact
	for (i = 0; i < nr_contacte; i++) {
		if (strcmp(denumire_contact, agenda[i].denumire_contact) == 0) {
			gasit = true;
		}
	}

	if (gasit == false) {
		printf("Nu am gasit contactul in agenda.\n");
		exit(0);
	}


	for (i = 0; i < nr_contacte; i++) {
		if (strcmp(denumire_contact, agenda[i].denumire_contact) == 0) {
			gasit = true;
			agenda[i].contacte.numar_telefon[0] = '\0';
			printf("Introduceti numarul de telefon modificat al contactului %s: ", agenda[i].contacte.numar_telefon);
			scanf("%s", agenda[i].contacte.numar_telefon);
			fptr = fopen(agenda[i].denumire_fisier, "w");
			if (fptr == NULL) {
				printf("Eroare la deschiderea fisierului.");
				exit(0);
			}
			fprintf(fptr, "%s\n%s\n%s\n%s\n", agenda[i].contacte.nume_contact, agenda[i].contacte.prenume_contact, agenda[i].contacte.numar_telefon,
			agenda[i].contacte.email);
			break;
		}
	}

	fclose(fptr);
}

void sort_agenda_alphabetically(agenda_telefonica** agenda, int nr_contacte) {

	int i, j;
	agenda_telefonica* agenda_modif = *agenda;
	agenda_telefonica agenda_aux;

	for (i = 0; i < nr_contacte - 1; i++) {
		for (j = i + 1; j < nr_contacte; j++) {
			if (strcmp(agenda_modif[i].denumire_contact, agenda_modif[j].denumire_contact) > 0) {
				agenda_aux = agenda_modif[i];
				agenda_modif[i] = agenda_modif[j];
				agenda_modif[j] = agenda_aux;
			}
		}
	}

	*agenda = agenda_modif;

}

void add_contact_to_agenda(const char* filename, agenda_telefonica** agenda, int* nr_contacte) {

	char denumire_contact[35];
	FILE* fptr;
	int i;

	printf("Introduceti denumirea contactului nou pe care doriti sa il introduceti in agenda: ");
	fgets(denumire_contact, 35, stdin);
	denumire_contact[strlen(denumire_contact) - 1] = '\0';

	*nr_contacte = *nr_contacte + 1;
	*agenda = (agenda_telefonica*)realloc(*agenda, *nr_contacte * sizeof(agenda_telefonica));

	strcpy((*agenda)[*nr_contacte - 1].denumire_contact, denumire_contact);
	strcpy((*agenda)[*nr_contacte - 1].denumire_fisier, denumire_contact);
	strcat((*agenda)[*nr_contacte - 1].denumire_fisier, ".txt");

	printf("Introduceti numele noului contact: ");
	fgets((*agenda)[*nr_contacte - 1].contacte.nume_contact, 25, stdin);
	(*agenda)[*nr_contacte - 1].contacte.nume_contact[strlen((*agenda)[*nr_contacte - 1].contacte.nume_contact) - 1] = '\0';

	printf("Introduceti prenumele noului contact: ");
	fgets((*agenda)[*nr_contacte - 1].contacte.prenume_contact, 25, stdin);
	(*agenda)[*nr_contacte - 1].contacte.prenume_contact[strlen((*agenda)[*nr_contacte - 1].contacte.prenume_contact) - 1] = '\0';

	printf("Introduceti numarul de telefon al noului contact: ");
	fgets((*agenda)[*nr_contacte - 1].contacte.numar_telefon, 15, stdin);
	(*agenda)[*nr_contacte - 1].contacte.numar_telefon[strlen((*agenda)[*nr_contacte - 1].contacte.numar_telefon) - 1] = '\0';

	printf("Introduceti email-ul noului contact: ");
	fgets((*agenda)[*nr_contacte - 1].contacte.email, 35, stdin);
	(*agenda)[*nr_contacte - 1].contacte.email[strlen((*agenda)[*nr_contacte - 1].contacte.email) - 1] = '\0';

	sort_agenda_alphabetically(agenda, *nr_contacte);

	// adaugarea in agenda a contactului nou

	fptr = fopen(filename, "w");
	for (i = 0; i < *nr_contacte; i++) {
		fprintf(fptr, "%s\n", (*agenda)[i].denumire_contact);
	}
	fclose(fptr);

	// creearea fisierului cu detaliile noului contact

	int pos = 0;
	for (i = 0; i < *nr_contacte; i++) {
		if (strcmp(denumire_contact, (*agenda)[i].denumire_contact) == 0) {
			pos = i;
			break;
		}
	}

	fptr = fopen((*agenda)[pos].denumire_fisier, "w");
	fprintf(fptr, "%s\n%s\n%s\n%s\n", (*agenda)[pos].contacte.nume_contact, (*agenda)[pos].contacte.prenume_contact, (*agenda)[pos].contacte.numar_telefon,
	(*agenda)[pos].contacte.email);

	fclose(fptr);
}

void sort_string_of_contacts_alphabetically(char*** string, int n) {

	int i, j;
	char** s = *string;
	char* aux = (char*)malloc(35 * sizeof(char));

	for (i = 0; i < n - 1; i++) {
		for (j = i + 1; j < n; j++) {
			if (strcmp(s[i], s[j]) > 0) {
				strcpy(aux, s[i]);
				strcpy(s[i], s[j]);
				strcpy(s[j], aux);
			}
		}
	}

	*string = s;
	free(aux);
}

void concateneaza(char* agenda1, char* agenda2) {

	FILE* fptr;
	int i;
	int index = 0;
	int nr_contacte_agenda1 = get_lines_from_file(agenda1);
	int nr_contacte_agenda2 = get_lines_from_file(agenda2);
	int nr_contacte = nr_contacte_agenda1 + nr_contacte_agenda2;
	
	char** agenda = (char**)malloc(nr_contacte * sizeof(char*));
	for (i = 0; i < nr_contacte; i++) {
		agenda[i] = (char*)malloc(35 * sizeof(char));
	}
	
	fptr = fopen(agenda1, "r");
	while(index < nr_contacte_agenda1){
		fgets(agenda[index], 35, fptr);
		agenda[index][strlen(agenda[index]) - 1] = '\0';
		index++;
	}
	fclose(fptr);

	fptr = fopen(agenda2, "r");
	while(index < nr_contacte){
		fgets(agenda[index], 35, fptr);
		agenda[index][strlen(agenda[index]) - 1] = '\0';
		index++;
	}
	fclose(fptr);

	sort_string_of_contacts_alphabetically(&agenda, nr_contacte);
	
	fptr = fopen(agenda1, "w");
	for (i = 0; i < nr_contacte; i++) {
		fprintf(fptr, "%s\n", agenda[i]);
	}
	fclose(fptr);
	
	#pragma region dezalocari
	for (i = 0; i < nr_contacte; i++) {
		free(agenda[i]);
	}
	free(agenda);
	#pragma endregion
}

void delete_contact_more_simple(const char* filename, agenda_telefonica** agenda, int* nr_contacte, char* denumire_contact) {

	int i;
	bool gasit = false;

	for (i = 0; i < *nr_contacte; i++) {
		if (strcmp((*agenda)[i].denumire_contact, denumire_contact) == 0) {
			(*agenda)[i].denumire_contact[0] = '\0';
			gasit = true;
			break;
		}
	}

	if (gasit == false) {
		printf("Nu am gasit contactul in agenda.");
		exit(0);
	}

	FILE* fptr = fopen(filename, "w");
	if (fptr == NULL) {
		printf("Eroare la deschiderea fisierului.");
		exit(0);
	}
	for (i = 0; i < *nr_contacte; i++) {
		if ((*agenda)[i].denumire_contact[0] != '\0') {
			fprintf(fptr, "%s\n", (*agenda)[i].denumire_contact);
		}
	}

	fclose(fptr);
	free(*agenda);
	*nr_contacte = *nr_contacte - 1;
	agenda_telefonica* agenda_tel = (agenda_telefonica*)malloc(*nr_contacte * sizeof(agenda_telefonica));
	agenda_tel = read_agenda(filename, *nr_contacte);
	*agenda = agenda_tel;

}

void change_email_of_a_contact(const char* filename, agenda_telefonica* agenda, int nr_contacte, int pos) {

	FILE* fptr = fopen(filename, "w");
	fprintf(fptr, "%s\n%s\n%s\n%s\n", agenda[pos].contacte.nume_contact, agenda[pos].contacte.prenume_contact, agenda[pos].contacte.numar_telefon,
	agenda[pos].contacte.email);

	fclose(fptr);
}

void eliminate_duplicates(const char* filename, agenda_telefonica** agenda, int *nr_contacte) {

	int i, j;
	char modify[40];

	for (i = 0; i < *nr_contacte - 1; i++) {
		for (j = i + 1; j < *nr_contacte; j++) {
			if (strcmp((*agenda)[i].contacte.email, (*agenda)[j].contacte.email) == 0) {
				printf("%s si %s au aceeasi adresa de email.\nIntroduceti S pentru stergere sau M [adresa_noua] pentru modificare: ",
				(*agenda)[i].denumire_contact, (*agenda)[j].denumire_contact);
				fgets(modify, 40, stdin);
				modify[strlen(modify) - 1] = '\0';
				if (modify[0] == 'S') {
					delete_contact_more_simple(filename, agenda, nr_contacte, (*agenda)[j].denumire_contact);
				}
				if (modify[0] == 'M') {
					char* adresa_noua = strtok(modify, " ");
					adresa_noua = strtok(NULL, " ");
					strcpy((*agenda)[j].contacte.email, adresa_noua);
					change_email_of_a_contact((*agenda)[j].denumire_fisier, *agenda, *nr_contacte, j);
				}
			}
		}
	}

}

void main() {

	int nr_contacte = get_lines_from_file("agenda.txt");
	agenda_telefonica* agenda = read_agenda("agenda.txt", nr_contacte);
	print_agenda(agenda, nr_contacte);

	char optiune_meniu;
	printf("MENIU AGENDA TELEFONICA: \n");
	printf("........................\n");
	printf("1.Cautare contact\n");
	printf("2.Stergere contact\n");
	printf("3.Modificare numar\n");
	printf("4.Adaugare contact\n");
	printf("........................\n\n");

	printf("Introduceti optiunea dorita: ");
	scanf("%c", &optiune_meniu);
	getc(stdin);

	if (optiune_meniu == '1') {
		find_contacts(agenda, nr_contacte);
	} else if (optiune_meniu == '2') {
		delete_contact("agenda.txt", &agenda, &nr_contacte);
	} else if (optiune_meniu == '3') {
		modify_contact_number(agenda, nr_contacte);
	} else if (optiune_meniu == '4') {
		add_contact_to_agenda("agenda.txt", &agenda, &nr_contacte);
	}
	else {
		printf("Aceasta optiune nu exista in meniu.\n");
	}
	
	char agenda1[35], agenda2[35];
	printf("Introduceti numele primei agende: ");
	scanf("%s", agenda1);
	printf("Introduceti numele celei de-a doua agende: ");
	scanf("%s", agenda2);
	strcat(agenda1, ".txt");
	strcat(agenda2, ".txt");
	concateneaza(agenda1, agenda2);

	eliminate_duplicates("agenda.txt", &agenda, &nr_contacte);

	free(agenda);
}