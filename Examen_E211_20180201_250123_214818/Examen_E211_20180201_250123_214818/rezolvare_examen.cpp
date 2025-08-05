#define _CRT_SECURE_NO_WARNINGS

#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<stdbool.h>

typedef struct {

	int numar_tricou;
	char nume_jucator[30];
	int nr_faulturi;
	bool puncte;
	bool recuperari;
	bool pase_decisive;

	int nr_puncte;
	int nr_recuperari;
	int nr_pase_decisive;

}player;


typedef struct {

	char nume_echipa[50];
	player *jucator;
	int scor_final;

}team;


typedef struct {

	char evenim_generat;
	int nr_jucator;
	char eveniment[10];
	int nr_puncte;

}events;


typedef struct {

	int sig_len;
	char* sig_data;

}signatures;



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

team read_team(const char* filename, int nr_jucatori) {

	FILE* fptr = fopen(filename, "r");
	team echipa;
	int i;
	

	fgets(echipa.nume_echipa, 50, fptr);
	echipa.nume_echipa[strlen(echipa.nume_echipa) - 1] = '\0';
	
	echipa.jucator = (player*)malloc(nr_jucatori * sizeof(player));
	
	for (i = 0; i < nr_jucatori; i++) {
		fscanf(fptr, "%d", &echipa.jucator[i].numar_tricou);
		fseek(fptr, 1, 1);
		fgets(echipa.jucator[i].nume_jucator, 50, fptr);
		echipa.jucator[i].nume_jucator[strlen(echipa.jucator[i].nume_jucator) - 1] = '\0';
	}

	fclose(fptr);
	return echipa;
}

void print_players_of_a_team(team echipa, int nr_jucatori) {

	int i;

	printf("Echipa %s are %d jucatori: \n", echipa.nume_echipa, nr_jucatori);
	for (i = 0; i < nr_jucatori; i++) {
		printf("%s\n", echipa.jucator[i].nume_jucator);
	}

	printf("\n");
}

events* read_match(const char* filename, int nr_evenimente) {

	FILE* fptr = fopen(filename, "r");
	int i;

	events* evenimente_meci = (events*)malloc(nr_evenimente * sizeof(events));

	for (i = 0; i < nr_evenimente; i++) {

		fscanf(fptr, "%c\t%d\t%s", &evenimente_meci[i].evenim_generat, &evenimente_meci[i].nr_jucator, evenimente_meci[i].eveniment);
		
		if (strcmp(evenimente_meci[i].eveniment, "Points")) {
			fseek(fptr, 2, 1);
		}

		if (strcmp(evenimente_meci[i].eveniment, "Points") == 0) {
			fscanf(fptr, "\t%d\n", &evenimente_meci[i].nr_puncte);
		}
		
	}

	fclose(fptr);
	return evenimente_meci;
}

void eliminate_tab_from_playername(team* echipa, int nr_jucatori) {

	int i, j;
	
	team echipa_schimbata = *echipa;

	for (i = 0; i < nr_jucatori; i++) {
		for (j = 0; j < strlen(echipa_schimbata.jucator[i].nume_jucator); j++) {
			if (echipa_schimbata.jucator[i].nume_jucator[j] == '\t') {
				echipa_schimbata.jucator[i].nume_jucator[j] = ' ';
				break;
			}
		}
	}

	*echipa = echipa_schimbata;

}

void print_events(events *evenimente_meci, int nr_evenimente, team echipa1, int nr_jucatori_echipa1, team echipa2, int nr_jucatori_echipa2) {

	int i, j;
	char jucator_implicat[30];
	jucator_implicat[0] = '\0';

	for (i = 0; i < nr_evenimente; i++) {
		if (evenimente_meci[i].evenim_generat == 'G') {
			for (j = 0; j < nr_jucatori_echipa1; j++) {
				if (evenimente_meci[i].nr_jucator == echipa1.jucator[j].numar_tricou) {
					strcpy(jucator_implicat, echipa1.jucator[j].nume_jucator);
					break;
				}
			}
		}
		if (evenimente_meci[i].evenim_generat == 'O') {
			for (j = 0; j < nr_jucatori_echipa2; j++) {
				if (evenimente_meci[i].nr_jucator == echipa2.jucator[j].numar_tricou) {
					strcpy(jucator_implicat, echipa2.jucator[j].nume_jucator);
					break;
				}
			}
		}
		if (strcmp(evenimente_meci[i].eveniment, "Fault") == 0) {
			printf("%s a faultat.\n", jucator_implicat);
		}
		if (strcmp(evenimente_meci[i].eveniment, "Rebound") == 0) {
			printf("%s a recuperat.\n", jucator_implicat);
		}
		if (strcmp(evenimente_meci[i].eveniment, "Assist") == 0) {
			printf("%s a realizat o paza decisiva.\n", jucator_implicat);
		}
		if (strcmp(evenimente_meci[i].eveniment, "Points") == 0) {
			printf("%s a marcat un cos de %d punct(e).\n", jucator_implicat, evenimente_meci[i].nr_puncte);
		}

		jucator_implicat[0] = '\0';
	}


	printf("\n");

}

void find_final_score_of_a_match(events* evenimente_meci, int nr_evenimente, team echipa1, team echipa2) {

	int i;
	
	echipa1.scor_final = 0;
	echipa2.scor_final = 0;

	printf("Scorul final al meciului dintre %s si %s este: ", echipa1.nume_echipa, echipa2.nume_echipa);
	for (i = 0; i < nr_evenimente; i++) {
		if (evenimente_meci[i].evenim_generat == 'G' && strcmp(evenimente_meci[i].eveniment, "Points") == 0) {
			echipa1.scor_final = echipa1.scor_final + evenimente_meci[i].nr_puncte;
		}
		if (evenimente_meci[i].evenim_generat == 'O' && strcmp(evenimente_meci[i].eveniment, "Points") == 0) {
			echipa2.scor_final = echipa2.scor_final + evenimente_meci[i].nr_puncte;
		}
	}
	printf("%d - %d\n", echipa1.scor_final, echipa2.scor_final);

	printf("\n");
}

void print_eliminated_players(events* evenimente_meci, int nr_evenimente, team echipa1, int nr_jucatori_echipa1, team echipa2, int nr_jucatori_echipa2) {

	int i, j;

	for (i = 0; i < nr_jucatori_echipa1; i++) {
		echipa1.jucator[i].nr_faulturi = 0;
	}
	for (i = 0; i < nr_jucatori_echipa2; i++) {
		echipa2.jucator[i].nr_faulturi = 0;
	}
	
	for (i = 0; i < nr_evenimente; i++) {
		if (evenimente_meci[i].evenim_generat == 'G' && strcmp(evenimente_meci[i].eveniment, "Fault") == 0) {
			for (j = 0; j < nr_jucatori_echipa1; j++) {
				if (evenimente_meci[i].nr_jucator == echipa1.jucator[j].numar_tricou) {
					echipa1.jucator[j].nr_faulturi++;
					break;
				}
			}
		}
		if (evenimente_meci[i].evenim_generat == 'O' && strcmp(evenimente_meci[i].eveniment, "Fault") == 0) {
			for (j = 0; j < nr_jucatori_echipa2; j++) {
				if (evenimente_meci[i].nr_jucator == echipa2.jucator[j].numar_tricou) {
					echipa2.jucator[j].nr_faulturi++;
					break;
				}
			}
		}
	}

	printf("Jucatorii eliminati sunt: \n");
	for (i = 0; i < nr_jucatori_echipa1; i++) {
		if (echipa1.jucator[i].nr_faulturi > 2) {
			printf("%s\n", echipa1.jucator[i].nume_jucator);
		}
	}
	for (i = 0; i < nr_jucatori_echipa2; i++) {
		if (echipa2.jucator[i].nr_faulturi > 2) {
			printf("%s\n", echipa2.jucator[i].nume_jucator);
		}
	}
	
	printf("\n");

}

void print_who_made_a_triple_double(events* evenimente_meci, int nr_evenimente, team echipa1, int nr_jucatori_echipa1, team echipa2, int nr_jucatori_echipa2) {

	int i, j;

	for (i = 0; i < nr_jucatori_echipa1; i++) {
		echipa1.jucator[i].puncte = false;
		echipa1.jucator[i].recuperari = false;
		echipa1.jucator[i].pase_decisive = false;
	}

	for (j = 0; j < nr_jucatori_echipa2; j++) {
		echipa1.jucator[j].puncte = false;
		echipa1.jucator[j].recuperari = false;
		echipa1.jucator[j].pase_decisive = false;
	}

	for (i = 0; i < nr_evenimente; i++) {
		if (evenimente_meci[i].evenim_generat == 'G') {
			for (j = 0; j < nr_jucatori_echipa1; j++) {
				if (evenimente_meci[i].nr_jucator == echipa1.jucator[j].numar_tricou) {
					if (strcmp(evenimente_meci[i].eveniment, "Points") == 0) {
						echipa1.jucator[j].puncte = true;
					}
					if (strcmp(evenimente_meci[i].eveniment, "Rebound") == 0) {
						echipa1.jucator[j].recuperari = true;
					}
					if (strcmp(evenimente_meci[i].eveniment, "Assist") == 0) {
						echipa1.jucator[j].pase_decisive = true;
					}
					break;
				}
			}
		}
		if (evenimente_meci[i].evenim_generat == 'O') {
			for (j = 0; j < nr_jucatori_echipa2; j++) {
				if (evenimente_meci[i].nr_jucator == echipa2.jucator[j].numar_tricou) {
					if (strcmp(evenimente_meci[i].eveniment, "Points") == 0) {
						echipa2.jucator[j].puncte = true;
					}
					if (strcmp(evenimente_meci[i].eveniment, "Rebound") == 0) {
						echipa2.jucator[j].recuperari = true;
					}
					if (strcmp(evenimente_meci[i].eveniment, "Assist") == 0) {
						echipa2.jucator[j].pase_decisive = true;
					}
					break;
				}
			}
		}
	}

	printf("Jucatorii care au facut triple-double sunt: \n");
	for (i = 0; i < nr_jucatori_echipa1; i++) {
		if (echipa1.jucator[i].puncte == true && echipa1.jucator[i].recuperari == true && echipa1.jucator[i].pase_decisive == true) {
			printf("%s\n", echipa1.jucator[i].nume_jucator);
		}
	}
	for (i = 0; i < nr_jucatori_echipa2; i++) {
		if (echipa2.jucator[i].puncte == true && echipa2.jucator[i].recuperari == true && echipa2.jucator[i].pase_decisive == true) {
			printf("%s\n", echipa2.jucator[i].nume_jucator);
		}
	}

	printf("\n");

}

void print_best_players_of_the_match(events* evenimente_meci, int nr_evenimente, team echipa1, int nr_jucatori_echipa1, team echipa2, int nr_jucatori_echipa2) {

	int i, j, k;

	for (i = 0; i < nr_jucatori_echipa1; i++) {
		echipa1.jucator[i].nr_puncte = 0;
		echipa1.jucator[i].nr_recuperari = 0;
		echipa1.jucator[i].nr_pase_decisive = 0;
	}

	for (i = 0; i < nr_jucatori_echipa2; i++) {
		echipa2.jucator[i].nr_puncte = 0;
		echipa2.jucator[i].nr_recuperari = 0;
		echipa2.jucator[i].nr_pase_decisive = 0;
	}

	for (i = 0; i < nr_jucatori_echipa1; i++) {
		for (j = 0; j < nr_evenimente; j++) {
			if (evenimente_meci[j].evenim_generat == 'G' && evenimente_meci[j].nr_jucator == echipa1.jucator[i].numar_tricou) {
				if (strcmp(evenimente_meci[j].eveniment, "Points") == 0) {
					echipa1.jucator[i].nr_puncte = echipa1.jucator[i].nr_puncte + evenimente_meci[j].nr_puncte;
				}
				if (strcmp(evenimente_meci[j].eveniment, "Rebound") == 0) {
					echipa1.jucator[i].nr_recuperari = echipa1.jucator[i].nr_recuperari + 1;
				}
				if (strcmp(evenimente_meci[j].eveniment, "Assist") == 0) {
					echipa1.jucator[i].nr_pase_decisive = echipa1.jucator[i].nr_pase_decisive + 1;
				}
			}
		}
	}
	
	for (i = 0; i < nr_jucatori_echipa2; i++) {
		for (j = 0; j < nr_evenimente; j++) {
			if (evenimente_meci[j].evenim_generat == 'O' && evenimente_meci[j].nr_jucator == echipa2.jucator[i].numar_tricou) {
				if (strcmp(evenimente_meci[j].eveniment, "Points") == 0) {
					echipa2.jucator[i].nr_puncte = echipa2.jucator[i].nr_puncte + evenimente_meci[j].nr_puncte;
				}
				if (strcmp(evenimente_meci[j].eveniment, "Rebound") == 0) {
					echipa2.jucator[i].nr_recuperari = echipa2.jucator[i].nr_recuperari + 1;
				}
				if (strcmp(evenimente_meci[j].eveniment, "Assist") == 0) {
					echipa2.jucator[i].nr_pase_decisive = echipa2.jucator[i].nr_pase_decisive + 1;
				}
			}
		}
	}

	//determinare nr maxim puncte, recuperari, pase decisive pentru fiecare echipa in parte

	int max_points_team1 = 0, max_rebounds_team1 = 0, max_assists_team1 = 0;
	int max_points_team2 = 0, max_rebounds_team2 = 0, max_assists_team2 = 0;

	for (i = 0; i < nr_jucatori_echipa1; i++) {
		if (echipa1.jucator[i].nr_puncte > max_points_team1) {
			max_points_team1 = echipa1.jucator[i].nr_puncte;
		}
		if (echipa1.jucator[i].nr_recuperari > max_rebounds_team1) {
			max_rebounds_team1 = echipa1.jucator[i].nr_recuperari;
		}
		if (echipa1.jucator[i].nr_pase_decisive > max_assists_team1) {
			max_assists_team1 = echipa1.jucator[i].nr_pase_decisive;
		}
	}

	for (i = 0; i < nr_jucatori_echipa2; i++) {
		if (echipa2.jucator[i].nr_puncte > max_points_team2) {
			max_points_team2 = echipa2.jucator[i].nr_puncte;
		}
		if (echipa2.jucator[i].nr_recuperari > max_rebounds_team2) {
			max_rebounds_team2 = echipa2.jucator[i].nr_recuperari;
		}
		if (echipa2.jucator[i].nr_pase_decisive > max_assists_team2) {
			max_assists_team2 = echipa2.jucator[i].nr_pase_decisive;
		}
	}

	//afisarea propriu-zisa a statisticilor pentru ambele echipe

	bool points = false, rebounds = false, assists = false;

	printf("%s: \n", echipa1.nume_echipa);
	for (i = 0; i < nr_jucatori_echipa1 && points == false; i++) {
		if (echipa1.jucator[i].nr_puncte == max_points_team1 && points == false) {
			printf("Points %d %s\n", echipa1.jucator[i].nr_puncte, echipa1.jucator[i].nume_jucator);
			points = true;
		}
	}
	for (i = 0; i < nr_jucatori_echipa1 && rebounds == false; i++) {
		if (echipa1.jucator[i].nr_recuperari == max_rebounds_team1 && rebounds == false) {
			printf("Rebounds %d %s\n", echipa1.jucator[i].nr_recuperari, echipa1.jucator[i].nume_jucator);
			rebounds = true;
		}
	}
	for (i = 0; i < nr_jucatori_echipa1 && assists == false; i++) {
		if (echipa1.jucator[i].nr_pase_decisive == max_assists_team1 && assists == false) {
			printf("Assists %d %s\n", echipa1.jucator[i].nr_pase_decisive, echipa1.jucator[i].nume_jucator);
			assists = true;
		}
	}

	points = false, rebounds = false, assists = false;

	printf("\n%s: \n", echipa2.nume_echipa);
	for (i = 0; i < nr_jucatori_echipa2 && points == false; i++) {
		if (echipa2.jucator[i].nr_puncte == max_points_team2 && points == false) {
			printf("Points %d %s\n", echipa2.jucator[i].nr_puncte, echipa2.jucator[i].nume_jucator);
			points = true;
		}
	}
	for (i = 0; i < nr_jucatori_echipa2 && rebounds == false; i++) {
		if (echipa2.jucator[i].nr_recuperari == max_rebounds_team2 && rebounds == false) {
			printf("Rebounds %d %s\n", echipa2.jucator[i].nr_recuperari, echipa2.jucator[i].nume_jucator);
			rebounds = true;
		}
	}
	for (i = 0; i < nr_jucatori_echipa2 && assists == false; i++) {
		if (echipa2.jucator[i].nr_pase_decisive == max_assists_team2 && assists == false) {
			printf("Assists %d %s\n", echipa2.jucator[i].nr_pase_decisive, echipa2.jucator[i].nume_jucator);
			assists = true;
		}
	}

	printf("\n");

}

int find_number_of_signatures(const char* filename) {

	FILE* fptr = fopen(filename, "rb");
	int length;
	int nr_semnaturi = 0;
	fseek(fptr, 0, 2);
	length = ftell(fptr);
	fseek(fptr, 0, 0);

	char* sir = (char*)malloc((length + 2) * sizeof(char));
	fread(sir, 1, length, fptr);
	
	char* p = strtok(sir, "||");

	while (p) {
		nr_semnaturi++;
		p = strtok(NULL, "||");
	}

	nr_semnaturi /= 2;

	free(sir);
	fclose(fptr);

	return nr_semnaturi;
}

signatures* read_signatures(const char* filename, int nr_semnaturi) {
	
	FILE* fptr = fopen(filename, "rb");
	char* sir;
	fseek(fptr, 0, 2);
	int length = ftell(fptr);
	fseek(fptr, 0, 0);

	sir = (char*)malloc(length * sizeof(char));
	fread(sir, 1, length, fptr);

	char* p = strtok(sir, "||");
	int remember = 0;
	int index = 0;

	signatures* semnatura = (signatures*)malloc(nr_semnaturi * sizeof(signatures));
	
	while (p && index < nr_semnaturi) {
		if (remember == 0) {
			semnatura[index].sig_len = atof(p);
			remember = 1;
		} else if (remember == 1) {
			semnatura[index].sig_data = (char*)malloc((semnatura[index].sig_len + 2) * sizeof(char));
			strcpy(semnatura[index].sig_data, p);
			index++;
			remember = 0;
		}

		p = strtok(NULL, "||");
	}

	free(sir);
	fclose(fptr);

	return semnatura;
}

void check_if_binary_file_is_infected(const char* filename, signatures* semnatura, int nr_semnaturi) {

	FILE* fptr = fopen(filename, "rb");
	int i;
	bool infectat = false;

	fseek(fptr, 0, 2);
	int length = ftell(fptr);
	fseek(fptr, 0, 0);

	char* sir = (char*)malloc(length * sizeof(char));
	fread(sir, 1, length, fptr);
	length = strlen(sir);

	for (i = 0; i < nr_semnaturi && infectat == false; i++) {
		if (strstr(sir, semnatura[i].sig_data)) {
			printf("Fisierul %s este infectat!\n", filename);
			infectat = true;
			break;
		}
	}
	
	if (infectat == false) {
		printf("Fisierul %s nu este infectat!\n", filename);
	}

	printf("\n");

	free(sir);
	fclose(fptr);
}

void rotate_one_byte_to_left(char** semnatura) {

	char* signature = *semnatura;
	int i;
	char last_ch = signature[strlen(signature) - 1];

	for (i = strlen(signature) - 1; i >= 0; i--) {
		signature[i] = signature[i - 1];
	}
	signature[0] = last_ch;

	*semnatura = signature;

}

void rotate_one_byte_to_right(char** semnatura) {

	char* signature = *semnatura;
	int i;
	char first_ch = signature[0];

	strcpy(signature, signature + 1);
	signature[strlen(signature)] = first_ch;

	*semnatura = signature;

}

void check_binary_file_more_complex(const char* filename, signatures* semnatura, int nr_semnaturi) {

	FILE* fptr = fopen(filename, "rb");
	int i, j, k;
	int i1, j1;
	int index = 0;

	fseek(fptr, 0, 2);
	int length = ftell(fptr);
	fseek(fptr, 0, 0);

	char* sir = (char*)malloc(length * sizeof(char));
	fread(sir, 1, length, fptr);
	length = strlen(sir);

	char* check = (char*)malloc(length * sizeof(char));

	for (k = 0; k < length; k++) {
		for (i = k; i < length; i++) {
			
			for (j = k; j < i; j++) {
				check[index] = sir[j];
				index++;
			}

			check[index] = '\0';

			for (i1 = 0; i1 < index; i1++) {
				rotate_one_byte_to_left(&check);
				for (j1 = 0; j1 < nr_semnaturi; j1++) {
					if (strcmp(check, semnatura[j1].sig_data) == 0) {
						printf("Fisierul %s este infectat!\n", filename);
						exit(0);
					}
				}
			}

			for (i1 = 0; i1 < index; i1++) {
				rotate_one_byte_to_right(&check);
				for (j1 = 0; j1 < nr_semnaturi; j1++) {
					if (strcmp(check, semnatura[j1].sig_data) == 0) {
						printf("Fisierul %s este infectat!\n", filename);
						exit(0);
					}
				}
			}
			index = 0;
			check[0] = '\0';
		}
	}

	printf("Fisierul %s nu este infectat!\n", filename);

	printf("\n");

	free(sir);
	free(check);
	fclose(fptr);
}

int main(int argc, char **argv) {

	char* nume_echipa = (char*)malloc((strlen(argv[1]) + 5) * sizeof(char));
	strcpy(nume_echipa, argv[1]);
	strcat(nume_echipa, ".txt");
	int nr_jucatori = get_lines_from_file(nume_echipa);
	nr_jucatori--;

	int i;
	team echipa = read_team(nume_echipa, nr_jucatori);
	print_players_of_a_team(echipa, nr_jucatori);


	char nume_echipa1[50];
	char nume_echipa2[50];
	char nume_meci[50];
	printf("Introduceti prima echipa: ");
	scanf("%s", nume_echipa1);
	printf("Introduceti a doua echipa: ");
	scanf("%s", nume_echipa2);
	nume_meci[0] = '\0';
	strcpy(nume_meci, nume_echipa1);
	strcat(nume_meci, "-");
	strcat(nume_meci, nume_echipa2);
	strcat(nume_meci, ".txt");
	strcat(nume_echipa1, ".txt");
	strcat(nume_echipa2, ".txt");
	int nr_jucatori_echipa1 = get_lines_from_file(nume_echipa1);
	int nr_jucatori_echipa2 = get_lines_from_file(nume_echipa2);
	nr_jucatori_echipa1--;
	nr_jucatori_echipa2--;
	team echipa1 = read_team(nume_echipa1, nr_jucatori_echipa1);
	team echipa2 = read_team(nume_echipa2, nr_jucatori_echipa2);
	int nr_evenimente = get_lines_from_file(nume_meci);
	eliminate_tab_from_playername(&echipa1, nr_jucatori_echipa1);
	eliminate_tab_from_playername(&echipa2, nr_jucatori_echipa2);
	events* evenimente_meci = read_match(nume_meci, nr_evenimente);
	print_events(evenimente_meci, nr_evenimente, echipa1, nr_jucatori_echipa1, echipa2, nr_jucatori_echipa2);

	find_final_score_of_a_match(evenimente_meci, nr_evenimente, echipa1, echipa2);
	print_eliminated_players(evenimente_meci, nr_evenimente, echipa1, nr_jucatori_echipa1, echipa2, nr_jucatori_echipa2);
	print_who_made_a_triple_double(evenimente_meci, nr_evenimente, echipa1, nr_jucatori_echipa1, echipa2, nr_jucatori_echipa2);
	print_best_players_of_the_match(evenimente_meci, nr_evenimente, echipa1, nr_jucatori_echipa1, echipa2, nr_jucatori_echipa2);

	int nr_semnaturi = find_number_of_signatures("signatures.bin");
	signatures* semnatura = read_signatures("signatures.bin", nr_semnaturi);
	check_if_binary_file_is_infected("file.bin", semnatura, nr_semnaturi);
	check_binary_file_more_complex("file.bin", semnatura, nr_semnaturi);

	#pragma region dezalocari

		free(nume_echipa);
		free(echipa.jucator);
		free(echipa1.jucator);
		free(echipa2.jucator);
		free(evenimente_meci);
		for (i = 0; i < nr_semnaturi; i++) {
			free(semnatura[i].sig_data);
		}
		free(semnatura);

	#pragma endregion

	return 0;
}