#define _CRT_SECURE_NO_WARNINGS

#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include<stdbool.h>

typedef struct {

	char** vector;
	int dimension;
	int index;

}buffer;

typedef struct {

	char* language;
	int grad_similitudine;

}language;


typedef struct {

	char* language;
	int fakeness_score;
	char* expression;
	int score;

}fake;


void add_words_to_file(const char* nume_fisier, int argc, char** argv) {

	int i;
	FILE* fptr;
	fptr = fopen(nume_fisier, "w");

	for (i = 2; i < argc; i++) {
		fprintf(fptr, "%s\n", argv[i]);
	}

	fclose(fptr);
}

int get_lines_from_file(const char* nume_fisier) {
	
	FILE* fptr = fopen(nume_fisier, "r");
	int num_lines = 0;
	char ch;
	
	while ((ch = getc(fptr)) != EOF) {
		if (ch == '\n') {
			num_lines++;
		}
	}

	fclose(fptr);
	return num_lines;
	
}

int get_max_length_from_file(const char* nume_fisier) {
	
	FILE* fptr = fopen(nume_fisier, "r");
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

	fclose(fptr);
	return lmax;

}

char** add_words_to_string(const char* nume_fisier, int nr_linii, int lmax) {

	char** string = (char**)malloc(nr_linii * sizeof(char *));
	FILE* fptr = fopen(nume_fisier, "r");
	int i;

	for (i = 0; i < nr_linii; i++) {
		string[i] = (char*)malloc((lmax + 2) * sizeof(char));
		fgets(string[i], lmax + 2, fptr);
		string[i][strlen(string[i]) - 1] = '\0';
	}


	fclose(fptr);
	return string;
}

void initialize(buffer *buffer, const char *nume_fisier) {

	FILE* fptr = fopen(nume_fisier, "r");

	int nr_linii = get_lines_from_file(nume_fisier);
	int lungime = get_max_length_from_file(nume_fisier);
	int i;

	buffer->vector = (char**)malloc(nr_linii * sizeof(char*));
	
	for (i = 0; i < nr_linii; i++) {
		buffer->vector[i] = (char*)malloc((lungime + 2) * sizeof(char));
	}

	buffer->dimension = nr_linii;
	buffer->index = 0;
}

bool check_consons(char* cuvant) {

	int consons = 0;
	int lungime = strlen(cuvant);
	int i;

	for (i = 0; i < lungime - 1; i++) {
		if (strchr("aeiouAEIOU", cuvant[i]) == 0 && strchr("aeiouAEIOU", cuvant[i + 1]) == 0) {
			consons++;
		}
		else {
			if (consons >= 2) {
				return false;
			}
			consons = 0;
		}
	}

	if (consons >= 2) {
		return false;
	}

	return true;

}

void remove(buffer** buffer, int lmax, int pos) {

	int i;

	(*buffer)->vector[pos][0] = '\0';
	(*buffer)->index--;

	if ((*buffer)->index < (*buffer)->dimension - 0.4 * (*buffer)->dimension) {

		(*buffer)->dimension = (*buffer)->dimension - 0.2 * (*buffer)->dimension;
		printf("Dimensiunea vectorului a scazut cu 20%%.\n");
		#pragma region realocare
		(*buffer)->vector = (char**)realloc((*buffer)->vector, (*buffer)->dimension * sizeof(char*));
		for (i = 0; i < (*buffer)->dimension; i++) {
			(*buffer)->vector[i] = (char*)realloc((*buffer)->vector[i], (lmax + 2) * sizeof(char));
		}

#pragma endregion

	}

}

void insert(buffer *buffer, char** string, int lmax, int pos) {

	int i;

	if (check_consons(string[pos]) == true && strncmp(string[pos], "res", 3)) {
		if (buffer->index < buffer->dimension) {
			strcpy(buffer->vector[buffer->index], string[pos]);
			buffer->index++;
		}
	}
	else {
		if (buffer->index > 0) {
			remove(&buffer, lmax, pos);
		}
	}

	if (buffer->index == buffer->dimension) {

		buffer->dimension = buffer->dimension + 0.4 * buffer->dimension;
		printf("Dimensiunea vectorului a crescut cu 40%%.\n");
		#pragma region realocare
		buffer->vector = (char**)realloc(buffer->vector, buffer->dimension * sizeof(char*));
		for (i = 0; i < buffer->index; i++) {
			buffer->vector[i] = (char*)realloc(buffer->vector[i], (lmax + 2) * sizeof(char));
		}
		for (i = buffer->index; i < buffer->dimension; i++) {
			buffer->vector[i] = (char*)malloc((lmax + 2) * sizeof(char));
		}
		#pragma endregion

	}

}

void change_buffer(buffer* buffer, int lmax) {

	int i, j;
	char* aux = (char*)malloc(lmax * sizeof(char));

	for (i = 0; i < buffer->index - 1; i++) {
		for (j = i + 1; j < buffer->index; j++) {
			if (strcmp(buffer->vector[i], buffer->vector[j]) > 0) {
				strcpy(aux, buffer->vector[i]);
				strcpy(buffer->vector[i], buffer->vector[j]);
				strcpy(buffer->vector[j], aux);
			}
		}
	}

	for (i = 0; i < buffer->index - 1; i++) {
		if (strcmp(buffer->vector[i], buffer->vector[i + 1]) == 0) {
			buffer->vector[i][0] = '\0';
		}
	}


	free(aux);
}

language* get_languages(const char* nume_fisier, int nr_limbi, int lmax) {

	FILE* fptr = fopen(nume_fisier, "r");
	int i;
	language* limbi = (language*)malloc(nr_limbi * sizeof(language));
	
	for (i = 0; i < nr_limbi; i++) {
		limbi[i].language = (char*)malloc((lmax + 5) * sizeof(char));
		fscanf(fptr, "%s", limbi[i].language);
		strcat(limbi[i].language, ".txt");
	}

	fclose(fptr);
	return limbi;
}

int check_similarity(buffer *buffer, language *limbi, const char* nume_fisier, int pos) {

	FILE* fptr = fopen(nume_fisier, "r");
	int i, j, k;
	int similaritate = 0;
	int lungime_max = get_max_length_from_file(nume_fisier);
	int nr_linii = get_lines_from_file(nume_fisier);

	char* s = (char*)malloc((lungime_max + 2) * sizeof(char));

	for (i = 0; i < nr_linii; i++) {

		fgets(s, lungime_max + 2, fptr);
		s[strlen(s) - 1] = '\0';
		
		char* p = strtok(s, " ,?!.:");
		while (p) {
			for (j = 0; j < buffer->index; j++) {
				for (k = 0; k < strlen(buffer->vector[j]); k++) {
					if ('A' <= buffer->vector[j][k] && buffer->vector[j][k] <= 'Z') {
						buffer->vector[j][k] += 32;
					}
				}
				for (k = 0; k < strlen(p); k++) {
					if ('A' <= p[k] && p[k] <= 'Z') {
						p[k] += 32;
					}
				}
				if (strcmp(buffer->vector[j], p) == 0 && buffer->vector[j][0] != '\0') {
					similaritate++;
				}
			}
			p = strtok(NULL, " ,?!.:");
		}

		s[0] = '\0';
	}

	fclose(fptr);
	free(s);

	return similaritate;

}

language* detect_language(buffer buffer, const char* nume_fisier) {

	int nr_limbi = get_lines_from_file(nume_fisier);
	int lmax = get_max_length_from_file(nume_fisier);
	int i;

	language* limbi = get_languages(nume_fisier, nr_limbi, lmax);

	for (i = 0; i < nr_limbi; i++) {
		limbi[i].grad_similitudine = 0;
		limbi[i].grad_similitudine = check_similarity(&buffer, limbi, limbi[i].language, i);
	}

	return limbi;
	
}

void find_language(language* limbi, int nr_limbi) {

	int i;
	int similitudine = 0;
	int pos_limba = 0;

	for (i = 0; i < nr_limbi; i++) {
		if (limbi[i].grad_similitudine > similitudine) {
			similitudine = limbi[i].grad_similitudine;
			pos_limba = i;
		}
	}

	
	printf("Limba in care sunt scrise cuvintele din vector este: ");
	int lungime = strlen(limbi[pos_limba].language);
	for (i = 0; i < lungime - 4; i++) {
		printf("%c", limbi[pos_limba].language[i]);
	}
	printf("\n");
}

int find_number_of_languages(const char* nume_fisier) {
	
	FILE* fptr = fopen(nume_fisier, "r");
	int num_languages = 0;
	
	char ch;

	while ((ch = getc(fptr)) != EOF) {
		if (ch == '\n') {
			num_languages++;
		}
	}

	num_languages /= 3;

	fclose(fptr);
	return num_languages;

}

fake* read_possible_fake_news(const char* nume_fisier, int num_languages, int lungime_max) {

	FILE* fptr = fopen(nume_fisier, "r");
	int i;
	fake* fakenews = (fake*)malloc(num_languages * sizeof(fake));

	for (i = 0; i < num_languages; i++) {
		fakenews[i].language = (char*)malloc((lungime_max + 5) * sizeof(char));
		fakenews[i].expression = (char*)malloc((lungime_max + 5) * sizeof(char));
		fscanf(fptr, "%s %d", fakenews[i].language, &fakenews[i].fakeness_score);
		getc(fptr);
		fgets(fakenews[i].expression, lungime_max + 5, fptr);
		fakenews[i].expression[strlen(fakenews[i].expression) - 1] = '\0';
	}
	
	fclose(fptr);
	return fakenews;
}

int get_number_of_words(char* sentence) {

	char* p = strtok(sentence, " ,?!.:");
	int num_of_words = 0;

	while (p) {
		num_of_words++;
		p = strtok(NULL, " ,?!.:");
	}

	return num_of_words;

}

void check_fakeness(fake** fakenews, int num_languages) {

	FILE* fptr;
	int i, j, k;
	int l;
	bool same = true;

	fake* news = *fakenews;
	char* aux;

	for (i = 0; i < num_languages; i++) {
		
		strcat(news[i].language, ".txt");
		int nr_linii = get_lines_from_file(news[i].language);
		int lmax = get_max_length_from_file(news[i].language);
		aux = (char*)malloc((lmax + 2) * sizeof(char));
		news[i].score = 0;
		fptr = fopen(news[i].language, "r");
		for (l = 0; l < nr_linii; l++) {
			fgets(aux, lmax + 2, fptr);
			aux[strlen(aux) - 1] = '\0';
			for (j = 0; j < strlen(aux); j++) {
				if ('A' <= aux[j] && aux[j] <= 'Z') {
					aux[j] += 32;
				}
			}
			for (j = 0; j < strlen(news[i].expression); j++) {
				if ('A' <= news[i].expression[j] && news[i].expression[j] <= 'Z') {
					news[i].expression[j] += 32;
				}
			}
			for (j = 0; j < strlen(aux); j++) {
				for (k = 0; k < strlen(news[i].expression) && same == true; k++) {
					if (aux[j + k] != news[i].expression[k]) {
						same = false;
					}
				}
				if (same == true) {
					news[i].score = news[i].score + news[i].fakeness_score;
					int nr_cuv_sentence = get_number_of_words(aux);
					int nr_cuv_expresie = get_number_of_words(news[i].expression);
					if (i == num_languages - 1) {
						nr_cuv_sentence--;
					}
					int percentage = (100 / (nr_cuv_sentence)) * nr_cuv_expresie;
					news[i].score = news[i].score * percentage / 100;
				}
				same = true;
			}
			
			aux[0] = '\0';
		}
		free(aux);
		fclose(fptr);
	}

	*fakenews = news;

}

void which_is_fake(fake* fakenews, int num_languages) {

	int i;

	for (i = 0; i < num_languages; i++) {
		if (fakenews[i].score > 60) {
			printf("In fisierul %s exista fake-news.\n", fakenews[i].language);
		}
	}

}

void order_fakenews(fake** fakenews, int num_languages) {

	int i, j;
	fake* news = (*fakenews);
	fake aux;
	

	for (i = 0; i < num_languages - 1; i++) {
		for (j = i + 1; j < num_languages; j++) {
			if (news[i].score < news[j].score) {
				aux = news[i];
				news[i] = news[j];
				news[j] = aux;
			}
		}
	}

	*fakenews = news;

}

int main(int argc, char **argv) {

	char* nume_fisier = _strdup(argv[1]);
	add_words_to_file(nume_fisier, argc, argv);

	int nr_linii, lmax, i;
	nr_linii = get_lines_from_file(nume_fisier);
	lmax = get_max_length_from_file(nume_fisier);

	buffer buffer;
	initialize(&buffer, nume_fisier);

	char** string = add_words_to_string(nume_fisier, nr_linii, lmax);

	int pos = 0;
	
	for (pos = 0; pos < nr_linii; pos++) {
		insert(&buffer, string, lmax, pos);
	}

	int nr_limbi = get_lines_from_file("limbi.txt");
	change_buffer(&buffer, lmax);
	language *limbi = detect_language(buffer, "limbi.txt");
	find_language(limbi, nr_limbi);

	int num_languages = find_number_of_languages("fakenews_db.txt");
	int lungime_max = get_max_length_from_file("fakenews_db.txt");
	fake* fakenews = read_possible_fake_news("fakenews_db.txt", num_languages, lungime_max);
	check_fakeness(&fakenews, num_languages);
	which_is_fake(fakenews, num_languages);
	order_fakenews(&fakenews, num_languages);

	for (i = 0; i < num_languages; i++) {
		printf("%s : %d\n", fakenews[i].language, fakenews[i].score);
	}

	#pragma region dezalocari

	free(nume_fisier);
	for (i = 0; i < nr_linii; i++) {
		free(string[i]);
	}
	for (i = 0; i < buffer.dimension; i++) {
		free(buffer.vector[i]);
	}
	free(buffer.vector);
	free(string);
	for (i = 0; i < nr_limbi; i++) {
		free(limbi[i].language);
	}
	free(limbi);
	for (i = 0; i < num_languages; i++) {
		free(fakenews[i].language);
		free(fakenews[i].expression);
	}
	free(fakenews);
	#pragma endregion

	return 0;
}