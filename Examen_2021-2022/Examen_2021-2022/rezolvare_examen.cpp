#define _CRT_SECURE_NO_WARNINGS

#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include<stdbool.h>

typedef struct {

	char nume_producator[20];
	char nume_pilot1[20];
	char nume_pilot2[20];

	int varsta_pilot1;
	int varsta_pilot2;

}teams;


typedef struct {

	char nume_pilot[20];
	char nume_producator[20];
	char eveniment[20];

}events;



int get_number_of_teams(FILE* fptr) {

	fptr = fopen("Echipe.txt", "r");
	int nr_echipe = 0;

	fscanf(fptr, "%d", &nr_echipe);
	
	fclose(fptr);
	return nr_echipe;

}

teams* citeste_echipe(FILE* fptr, int nr_echipe) {

	teams* echipe = (teams*)malloc(nr_echipe * sizeof(teams));
	int var;
	int index = 0;

	fptr = fopen("Echipe.txt", "r");
	fscanf(fptr, "%d", &var);

	while ((!feof(fptr))) {
		fscanf(fptr, "%s", echipe[index].nume_producator);
		fscanf(fptr, "%s%d", echipe[index].nume_pilot1, &echipe[index].varsta_pilot1);
		fscanf(fptr, "%s%d", echipe[index].nume_pilot2, &echipe[index].varsta_pilot2);
		index++;
	}

	fclose(fptr);
	return echipe;

}

void print_teams(teams* echipe, int nr_echipe) {

	int i;

	printf("Echipele participante sunt: \n\n");
	for (i = 0; i < nr_echipe; i++) {
		printf("%s\n%s\n%s\n\n", echipe[i].nume_producator, echipe[i].nume_pilot1, echipe[i].nume_pilot2);
	}

}

int get_number_of_events(FILE* fptr) {

	fptr = fopen("Evenimente_cursa.txt", "r");
	
	char ch;
	int nr_events = 0;

	while ((ch = getc(fptr)) != EOF) {
		if (ch == '\n') {
			nr_events++;
		}
	}
	fclose(fptr);
	return nr_events;
}

events* citeste_evenimente(FILE* fptr, int nr_evenimente) {

	int index = 0;
	events* evenimente = (events*)malloc(nr_evenimente * sizeof(events));

	fptr = fopen("Evenimente_cursa.txt", "r");

	while ((!feof(fptr))) {
		fscanf(fptr, "%s%s%s", evenimente[index].nume_pilot, evenimente[index].nume_producator, evenimente[index].eveniment);
		index++;
	}

	fclose(fptr);
	return evenimente;
}

void print_nr_evenimente_depasire(events* evenimente, int nr_evenimente) {

	int i;
	int nr_depasiri = 0;

	for (i = 0; i < nr_evenimente; i++) {
		if (strcmp(evenimente[i].eveniment, "Depasire") == 0) {
			nr_depasiri++;
		}
	}

	printf("Numarul de evenimente de tipul Depasire este: %d\n\n", nr_depasiri);

}

bool check_consecutive_letters(char* nume_pilot) {

	int i;
	int lungime_nume = strlen(nume_pilot);
	int consecutive = 1;

	for (i = 1; i < lungime_nume; i++) {

		if (nume_pilot[i] == nume_pilot[i - 1]) {
			consecutive++;
		}
		else {
			if (consecutive > 2) {
				return false;
			}
			consecutive = 1;
		}

	}

	return true;

}

bool verify_consons_and_vocals(char* nume_pilot) {

	int i;
	int nr_vocale = 0;
	int nr_consoane = 0;
	int lungime_nume = strlen(nume_pilot);

	for (i = 0; i < lungime_nume; i++) {
		if (strchr("aeiouAEIOU", nume_pilot[i])) {
			nr_vocale++;
		}
		else {
			nr_consoane++;
		}
	}

	if (nr_vocale > nr_consoane) {
		return true;
	}
	else {
		return false;
	}

}

bool check_existence_of_text(char* nume_pilot, char* sablon) {

	int i, j;
	int lungime_nume = strlen(nume_pilot);
	int lungime_sablon = strlen(sablon);
	bool ok = true;

	for (i = 0; i < lungime_nume - lungime_sablon; i++) {
		for (j = 0; j < lungime_sablon; j++) {
			if (nume_pilot[i + j] != sablon[j]) {
				ok = false;
			}
		}
		if (ok == true) {
			return true;
		}
		ok = true;
	}
	
	return false;
}

void afiseaza_piloti(teams* echipe, int nr_echipe) {

	int i;
	int lungime_sablon;

	printf("Introduceti lungimea sablonului: ");
	scanf("%d", &lungime_sablon);
	getchar();

	char* sablon = (char*)malloc((lungime_sablon + 2) * sizeof(char));
	printf("Introduceti sablonul: ");
	fgets(sablon, lungime_sablon + 2, stdin);
	sablon[strlen(sablon) - 1] = '\0';

	printf("\n");

	printf("Pilotii cu numele complet sunt: \n");
	for (i = 0; i < nr_echipe; i++) {

		if (check_consecutive_letters(echipe[i].nume_pilot1) == true && verify_consons_and_vocals(echipe[i].nume_pilot1) == true
			&& check_existence_of_text(echipe[i].nume_pilot1, sablon) == false) {
			printf("%s\n", echipe[i].nume_pilot1);
		}

		if (check_consecutive_letters(echipe[i].nume_pilot2) == true && verify_consons_and_vocals(echipe[i].nume_pilot2) == true
			&& check_existence_of_text(echipe[i].nume_pilot2, sablon) == false) {
			printf("%s\n\n", echipe[i].nume_pilot2);
		}

	}


	free(sablon);
}

int get_max_length_of_event(FILE* fptr, const char *filename_evenimente) {

	char ch;
	int l = 0, lmax = 0;

	fptr = fopen(filename_evenimente, "r");

	while ((ch = getc(fptr)) != EOF) {
		l++;
		if (ch == '\n') {
			if (l > lmax) {
				lmax = l;
			}
			l = 0;
		}
	}

	fclose(fptr);
	return lmax;
}

bool get_drivers_events(char*** evenim , int* nr, const char* filename_echipe, const char* filename_evenimente) {

	FILE* fptr = NULL;
	int varsta;
	int event_length = 0;
	int i, j;
	
	printf("Introduceti varsta: ");
	scanf("%d", &varsta);


	*nr = get_number_of_events(fptr);
	event_length = get_max_length_of_event(fptr, filename_evenimente);

	*evenim = (char**)malloc((*nr) * sizeof(char**));
	for (i = 0; i < *nr; i++) {
		(*evenim)[i] = (char*)malloc((event_length + 2) * sizeof(char));
	}

	fptr = fopen(filename_evenimente, "r");
	for (i = 0; i < *nr; i++) {
		fgets((*evenim)[i], event_length + 2, fptr);
		(*evenim)[i][strlen((*evenim)[i]) - 1] = '\0';
	}
	fclose(fptr);

	int nr_echipe = get_number_of_teams(fptr);
	teams* echipe = (teams*)malloc(nr_echipe * sizeof(teams));
	echipe = citeste_echipe(fptr, nr_echipe);

	events* evenimente = (events*)malloc(*nr * sizeof(events));
	evenimente = citeste_evenimente(fptr, *nr);

	printf("\nToate evenimentele in care sunt implicati pilotii cu varsta sub valoarea citita sunt: \n\n");
	for (i = 0; i < nr_echipe; i++) {
		if (echipe[i].varsta_pilot1 < varsta) {
			for (j = 0; j < *nr; j++) {
				if (strcmp(echipe[i].nume_pilot1, evenimente[j].nume_pilot) == 0) {
					printf("%s\n", (*evenim)[j]);
				}
			}
		}
		if (echipe[i].varsta_pilot2 < varsta) {
			for (j = 0; j < *nr; j++) {
				if (strcmp(echipe[i].nume_pilot2, evenimente[j].nume_pilot) == 0) {
					printf("%s\n", (*evenim)[j]);
				}
			}
		}
	}

	printf("\n");

	#pragma region dezalocari

	for (i = 0; i < *nr; i++) {
		free((*evenim)[i]);
	}
	free(*evenim);
	free(echipe);
	free(evenimente);

#pragma endregion

	return true;

}

void print_results(FILE *fptr) {

	char ch;
	fptr = fopen("Rezultate_calificari.txt", "r");

	printf("Rezultatele calificarii sunt: \n\n");
	while ((ch = getc(fptr)) != EOF) {
		printf("%c", ch);
	}
	
	fclose(fptr);
	printf("\n");

}

void print_events_that_took_place(events* evenimente, int nr_evenimente) {

	int i;
	
	printf("Evenimentele care au luat loc sunt: \n");
	for (i = 0; i < nr_evenimente; i++) {
		if (strcmp(evenimente[i].eveniment, "Depasire") == 0 && i < nr_evenimente) {
			printf("Pilotul %s din echipa %s l-a depasit pe pilotul %s din echipa %s.\n", evenimente[i].nume_pilot, evenimente[i].nume_producator,
			evenimente[i + 1].nume_pilot, evenimente[i + 1].nume_producator);
		}
		else if (strcmp(evenimente[i].eveniment, "Abandon") == 0) {
			printf("Pilotul %s din echipa %s a abandonat cursa.\n", evenimente[i].nume_pilot, evenimente[i].nume_producator);
		}
		else if (strcmp(evenimente[i].eveniment, "Schimbare_pneuri") == 0) {
			printf("Pilotul %s din echipa %s si-a schimbat pneurile si a fost depasit de pilotul %s din echipa %s.\n", evenimente[i].nume_pilot,
			evenimente[i].nume_producator, evenimente[i - 1].nume_pilot, evenimente[i - 1].nume_producator);
		}
	}

	printf("\n");

}

int get_max_length_of_string(FILE* fptr, const char *filename) {
	
	int max_length = 0;

	fptr = fopen(filename, "r");
	fseek(fptr, 0, 2);

	max_length = ftell(fptr);
	
	fclose(fptr);
	return max_length;

}

void get_string_from_file(FILE* fptr, char **sir_in, int* n) {

	char ch;

	fptr = fopen("in.txt", "r");

	while ((ch = getc(fptr)) != EOF) {
		(*sir_in)[*n] = ch;
		*n = *n + 1;
	}

	fclose(fptr);
	(*sir_in)[*n] = '\0';

}

void rotate_byte(char** sir_in, int position1, int position2) {

	int i;
	char ch = (*sir_in)[position1];


	for (i = position1; i < position2; i++) {
		(*sir_in)[i] = (*sir_in)[i + 1];
	}

	(*sir_in)[i] = ch;

}

void change_byte(char** sir_in, int pos) {

	int i;

	char first_byte = (*sir_in)[pos];
	char second_byte = (*sir_in)[pos + 1];
	char third_byte = (*sir_in)[pos + 2];
	char forth_byte = (*sir_in)[pos + 3];

	(*sir_in)[pos] = second_byte;
	(*sir_in)[pos + 1] = forth_byte;
	(*sir_in)[pos + 2] = first_byte;
	(*sir_in)[pos + 3] = third_byte;

}

char* read_session_key(const char* filename) {

	FILE* fptr = fopen(filename, "rb");
	fseek(fptr, 0, 2);
	int length = ftell(fptr);
	rewind(fptr);

	char* key = (char*)malloc((length + 1) * sizeof(char));
	fread(key, 1, length, fptr);
	key[length] = '\0';

	fclose(fptr);

	return key;
}

void encrypt_input(FILE* fptr, int n, char *sir_in, char *key) {

	int i, j = 1;
	int key_length = strlen(key);

	fptr = fopen("output.bin", "wb");

	for (i = 1; i < n; i++) {
		if (j < key_length) {
			sir_in[i] = sir_in[i] ^ key[j];
			j++;
		}
		else {
			j = 1;
			sir_in[i] = sir_in[i] ^ key[j];
			j++;
		}
	}

	fwrite(sir_in, 1, n, fptr);

	fclose(fptr);
}

void problema_6(FILE* fptr) {

	int k;
	int i, j;
	int n = 0;
	char ch;
	int max_length = 0;
	char* sir_in;

	fptr = fopen("in.txt", "r");
	
	max_length = get_max_length_of_string(fptr, "in.txt");

	sir_in = (char*)malloc(max_length * sizeof(char));
	sir_in[0] = '\0';

	get_string_from_file(fptr, &sir_in, &n);
	k = sir_in[0];
	
	for (i = 6; i < n; i += 7) {
		for (j = 0; j < k; j++) {
			rotate_byte(&sir_in, i - 6, i);
		}
	}

	for (i = 3; i < n; i += 4) {
		change_byte(&sir_in, i - 3);
	}
	
	if (n % 4 != 0) {
		for (i = n - 3; i < n; i++) {
			sir_in[i] = '=';
		}
	}

	
	char* key = read_session_key("session_key.bin");
	encrypt_input(fptr, n, sir_in, key);

	
	free(sir_in);
	free(key);
}

// ++ decriptare ???


int main() {

	FILE* fptr = NULL;
	int nr_echipe, nr_evenimente;

	nr_echipe = get_number_of_teams(fptr);
	
	teams* echipe;
	echipe = citeste_echipe(fptr, nr_echipe);
	print_teams(echipe, nr_echipe);

	events* evenimente;
	nr_evenimente = get_number_of_events(fptr);
	evenimente = citeste_evenimente(fptr, nr_evenimente);
	print_nr_evenimente_depasire(evenimente, nr_evenimente);

	afiseaza_piloti(echipe, nr_echipe);
	
	char** events;
	int num_of_events = 0;

	bool driver_events = get_drivers_events(&events, &num_of_events, "Echipe.txt", "Evenimente_cursa.txt");

	print_results(fptr);
	print_events_that_took_place(evenimente, nr_evenimente);

	problema_6(fptr);



	free(echipe);
	free(evenimente);

	return 0;
}