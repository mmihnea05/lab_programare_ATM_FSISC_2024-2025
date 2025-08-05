#define _CRT_SECURE_NO_WARNINGS

#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<stdbool.h>
#include<time.h>


typedef struct {

	int nr_ordine;
	int* vector;

}fisier_pattern;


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

int get_max_length_of_line(const char* filename) {

	int l = 0, lmax = 0;
	char ch;
	FILE* fptr = fopen(filename, "r");

	while((ch = getc(fptr)) != EOF){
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

bool check_if_pattern_file(const char* filename) {

	int nr_linii = get_lines_from_file("pattern.txt");
	int max_length = get_max_length_of_line("pattern.txt");

	FILE* fptr = NULL;
	int i;
	char** mat = (char**)malloc(nr_linii * sizeof(char*));
	char* p = NULL;
	int numar_ordine = -1;
	int count = 0;


	for (i = 0; i < nr_linii; i++) {
		mat[i] = (char*)malloc((max_length + 2) * sizeof(char));
	}

	fptr = fopen(filename, "r");
	for (i = 0; i < nr_linii; i++) {
		fgets(mat[i], max_length + 2, fptr);
		mat[i][strlen(mat[i]) - 1] = '\0';
		p = strtok(mat[i], " ");
		while (p) {
			if (numar_ordine == -1) {
				numar_ordine = atof(p);
			}
			else {
				count++;
			}
			p = strtok(NULL, " ");
		}
		if (numar_ordine != count) {
			printf("Fisierul %s nu respecta conditiile unui fisier pattern.\n\n", filename);
			return false;
		}
		p = NULL;
		count = 0;
		numar_ordine = -1;
	}


	#pragma region dezalocare
	for (i = 0; i < nr_linii; i++) {
		free(mat[i]);
	}
	free(mat);
#pragma endregion

	fclose(fptr);
	printf("Fisierul %s respecta conditiile unui fisier pattern.\n\n", filename);
	return true;
}

fisier_pattern* read_pattern_file(const char* filename, int nr_linii, int max_length) {

	FILE* fptr = fopen(filename, "r");
	fisier_pattern* pattern = (fisier_pattern*)malloc(nr_linii * sizeof(fisier_pattern));
	int i, j;

	for (i = 0; i < nr_linii; i++) {
		pattern[i].vector = (int*)malloc(max_length * sizeof(int));
		fscanf(fptr, "%d", &pattern[i].nr_ordine);
		for (j = 0; j < pattern[i].nr_ordine; j++) {
			fscanf(fptr, "%d", &pattern[i].vector[j]);
		}
	}

	fclose(fptr);
	return pattern;
}

int** create_matrix_by_pattern(fisier_pattern* pattern, int nr_linii) {

	int i, j;
	int** matrix = (int**)malloc(nr_linii * sizeof(int*));
	for (i = 0; i < nr_linii; i++) {
		matrix[i] = (int*)malloc(pattern[i].nr_ordine * sizeof(int));
		for (j = 0; j < pattern[i].nr_ordine; j++) {
			matrix[i][j] = pattern[i].vector[j];
		}
	}

	return matrix;
}

void print_pattern_matrix(fisier_pattern* pattern, int** matrix, int nr_linii) {
	
	int i, j;

	printf("Matricea afisata este: \n");
	for (i = 0; i < nr_linii; i++) {
		for (j = 0; j < pattern[i].nr_ordine; j++) {
			printf("%d ", matrix[i][j]);
		}
		printf("\n");
	}
	printf("\n");
}

void print_file(const char* filename) {

	FILE* fptr = fopen(filename, "r");
	char ch;

	printf("Fisierul %s are urmatorul continut: \n", filename);
	while ((ch = getc(fptr)) != EOF) {
		printf("%c", ch);
	}
	
	fclose(fptr);
}

void correct_director_file(const char* filename) {

	int i, j;
	int nr_linii = get_lines_from_file(filename);
	int max_length = get_max_length_of_line(filename);
	FILE* fptr = fopen(filename, "r");
	char** mat = (char**)malloc(nr_linii * sizeof(char*));

	for (i = 0; i < nr_linii; i++) {
		mat[i] = (char*)malloc((max_length + 2) * sizeof(char));
		fgets(mat[i], max_length + 2, fptr);
		mat[i][strlen(mat[i]) - 1] = '\0';
	}
	fclose(fptr);

	// verificam daca fisierele exista

	for (i = 0; i < nr_linii; i++) {
		FILE* fp = fopen(mat[i], "r");
		if (fp == NULL) {
			mat[i][0] = '\0';
		}
		else {
			fclose(fp);
		}
	}

	// eliminam duplicatele

	char* aux = (char*)malloc((max_length + 2) * sizeof(char));
	for (i = 0; i < nr_linii - 1; i++) {
		for (j = i + 1; j < nr_linii; j++) {
			if (strcmp(mat[i], mat[j]) > 0) {
				strcpy(aux, mat[i]);
				strcpy(mat[i], mat[j]);
				strcpy(mat[j], aux);
			}
		}
	}

	for (i = 0; i < nr_linii - 1; i++) {
		for (j = i + 1; j < nr_linii; j++) {
			if (strcmp(mat[i], mat[j]) == 0) {
				mat[j][0] = '\0';
			}
		}
	}

	fptr = fopen(filename, "w");
	for (i = 0; i < nr_linii; i++) {
		if (mat[i][0] != '\0') {
			fprintf(fptr, "%s\n", mat[i]);
		}
	}

	fclose(fptr);
	#pragma region dezalocari
	for (i = 0; i < nr_linii; i++) {
		free(mat[i]);
	}
	free(mat);
	free(aux);
	#pragma endregion
}

bool verify_director_file_and_pattern_file(const char* filename, fisier_pattern* pattern, int nr_linii) {

	int linii_fisier = get_lines_from_file(filename);

	if (linii_fisier != nr_linii) {
		return false;
	}

	int max_length = get_max_length_of_line(filename);
	int i;
	char* p = NULL;

	FILE* fptr = fopen(filename, "r");
	char** mat = (char**)malloc(nr_linii * sizeof(char*));
	for (i = 0; i < nr_linii; i++) {
		mat[i] = (char*)malloc((max_length + 2) * sizeof(char));
		fgets(mat[i], max_length + 2, fptr);
		mat[i][strlen(mat[i]) - 1] = '\0';
	}
	fclose(fptr);

	int numar_cuv = 0;
	int j = 0;

	for (i = 0; i < nr_linii; i++) {
		p = strtok(mat[i], " !?,:.");
		while (p) {
			numar_cuv++;
			if (strlen(p) != pattern[i].vector[j]) {
				return false;
			}
			j++;
			p = strtok(NULL, " !?,:.");
		}
		if (numar_cuv != pattern[i].nr_ordine) {
			return false;
		}
		numar_cuv = 0;
		j = 0;
	}


	#pragma region dezalocari
	for (i = 0; i < nr_linii; i++) {
		free(mat[i]);
	}
	free(mat);
	#pragma endregion

	return true;
}

void create_file(const char* filename) {

	FILE* fptr = fopen(filename, "w");
	fclose(fptr);

}

void print_in_out_file(const char* filename, const char* nume_fisier) {

	int nr_linii = get_lines_from_file(nume_fisier);
	int max_length = get_max_length_of_line(nume_fisier);
	int index = 0;
	char ch;
	char* s = (char*)malloc(((nr_linii * max_length) + 2) * sizeof(char));

	FILE* fptr = fopen(nume_fisier, "r");
	while ((ch = getc(fptr)) != EOF) {
		s[index] = ch;
		index++;
	}
	s[index] = '\0';
	fclose(fptr);

	fptr = fopen(filename, "a");
	fprintf(fptr, "%s\n", nume_fisier);
	fprintf(fptr, "%s\n", s);

	free(s);
	fclose(fptr);
}

void print_in_file_pattern_files(const char* filename, int nr_fisiere, fisier_pattern* pattern, int nr_linii) {

	int i;
	FILE* fptr = fopen(filename, "r");
	char nume_fisier[50];
	bool exista = false;

	for (i = 0; i < nr_fisiere; i++) {
		fgets(nume_fisier, 50, fptr);
		nume_fisier[strlen(nume_fisier) - 1] = '\0';
		if (verify_director_file_and_pattern_file(nume_fisier, pattern, nr_linii) == true) {
			print_in_out_file("out.txt", nume_fisier);
			exista = true;
		}
	}

	if (exista == false) {
		printf("Nu au fost gasite fisiere care sa respecte pattern-ul.\n\n");	
	}

	fclose(fptr);
}

bool check_vocals(char* string) {

	int length = strlen(string);
	int i;

	for (i = 0; i < length - 1; i++) {
		if (strchr("aeiou", string[i]) && strchr("aeiou", string[i + 1])) {
			return false;
		}
	}

	return true;
}

bool check_consons(char* string) {

	int i;
	int length = strlen(string);
	int num_of_consons = 0;

	for (i = 0; i < length - 1; i++) {
		if (strchr("aeiou", string[i]) == 0 && strchr("aeiou", string[i + 1]) == 0) {
			num_of_consons++;
			if (string[i] == string[i + 1]) {
				return false;
			}
		}

	}

	if (num_of_consons < 3) {
		return true;
	}
	else {
		return false;
	}

}

void generate_content(const char* pattern_file, char**** text, int* lines, int** wordsperline) {

	//rand() % (121 - 97 + 1) + 97

	srand(time(NULL));

	int i, j, k;
	int nr_linii = get_lines_from_file("pattern.txt");
	int max_length = get_max_length_of_line("pattern.txt");
	fisier_pattern* pattern = read_pattern_file("pattern.txt", nr_linii, max_length);

	*lines = nr_linii;

	// wordperline

	(*wordsperline) = (int*)malloc(nr_linii * sizeof(wordsperline));
	for (i = 0; i < nr_linii; i++) {
		(*wordsperline)[i] = pattern[i].nr_ordine;
	}
	
	// alocam matricea de cuvinte

	char*** cuv = (char***)malloc(nr_linii * sizeof(char**));
	for (i = 0; i < nr_linii; i++) {
		cuv[i] = (char**)malloc(pattern[i].nr_ordine * sizeof(char*));
		for (j = 0; j < pattern[i].nr_ordine; j++) {
			cuv[i][j] = (char*)malloc(max_length * sizeof(char));
		}
	}

	//generam cuvintele

	for (i = 0; i < nr_linii; i++) {
		for (j = 0; j < pattern[i].nr_ordine; j++) {
			while (1) {
				for (k = 0; k < pattern[i].vector[j]; k++) {
					cuv[i][j][k] = rand() % (121 - 97 + 1) + 97;
				}
				cuv[i][j][k] = '\0';
				if (check_consons(cuv[i][j]) == true && check_vocals(cuv[i][j]) == true) {
					break;
				}
				cuv[i][j][0] = '\0';
			}
		}
	}



	*text = cuv;

	#pragma region dezalocari
	for (i = 0; i < nr_linii; i++) {
		free(pattern[i].vector);
	}
	free(pattern);

	#pragma endregion
}

void print_random_pattern(char*** text, int lines, int* wordsperline) {

	int i, j;

	printf("\nTextul generat random conform cu pattern-ul citit este: \n");
	for (i = 0; i < lines; i++) {
		for (j = 0; j < wordsperline[i]; j++) {
			printf("%s ", text[i][j]);
		}
		printf("\n");
	}
	printf("\n");
}

int get_number_of_octets_from_file(const char* filename) {

	FILE* fptr = fopen(filename, "r");
	fseek(fptr, 0, 2);
	int length = ftell(fptr);

	fclose(fptr);
	return length;
}

char* read_old_key(const char* filename) {

	FILE* fptr = fopen(filename, "rb");
	int length = get_number_of_octets_from_file(filename);
	char* old_key = (char*)malloc((length + 2) * sizeof(char));
	fread(old_key, 1, length + 2, fptr);

	fclose(fptr);
	return old_key;
}

char* read_pattern_file(const char* filename) {

	FILE* fptr = fopen(filename, "r");
	int length = get_number_of_octets_from_file(filename);
	int max_length = get_max_length_of_line("pattern.txt");
	int nr_linii = get_lines_from_file(filename);
	char* pattern = (char*)malloc((length + 2) * sizeof(char));
	char* aux = (char*)malloc((max_length + 2) * sizeof(char));
	int i;

	pattern[0] = '\0';
	for (i = 0; i < nr_linii; i++) {
		fgets(aux, max_length + 2, fptr);
		strcat(pattern, aux);
		aux[0] = '\0';
	}

	fclose(fptr);
	free(aux);
	return pattern;
}

void rotate_right(char** old_key, int pos) {

	int i, j;
	char last_ch;
	int length = strlen(*old_key);

	for (i = 0; i < pos; i++) {
		last_ch = (*old_key)[length - 1];
		for (j = length - 1; j >= 0; j--) {
			(*old_key)[j] = (*old_key)[j - 1];
		}
		(*old_key)[0] = last_ch;
	}
}

char* create_new_key(char* pattern_file, int nr_linii, char* old_key, int key_length) {

	int old_key_dim = strlen(old_key);
	char* new_key = (char*)malloc(key_length * sizeof(char));
	int i;

	new_key[0] = '\0';
	for (i = 0; i < key_length; i++) {
		rotate_right(&old_key, i / old_key_dim);
	}

	return new_key;
}

int main(int argc, char** argv) {

	int i, j;
	bool check = check_if_pattern_file("pattern.txt");
	
	int nr_linii = get_lines_from_file("pattern.txt");
	int max_length = get_max_length_of_line("pattern.txt");
	fisier_pattern* pattern = read_pattern_file("pattern.txt", nr_linii, max_length);
	int** matrix = create_matrix_by_pattern(pattern, nr_linii);
	print_pattern_matrix(pattern, matrix, nr_linii);
	
	print_file(argv[1]);
	correct_director_file(argv[1]);

	int nr_fisiere = get_lines_from_file("fisier_director.txt");
	create_file("out.txt");
	print_in_file_pattern_files(argv[1], nr_fisiere, pattern, nr_linii);

	char*** text;
	int lines;
	int* wordsperline;
	generate_content("pattern.txt", &text, &lines, &wordsperline);
	print_random_pattern(text, lines, wordsperline);
	
	int key_length = get_number_of_octets_from_file("pattern.txt");
	char* old_key = read_old_key("key.bin");
	char* pattern_file = read_pattern_file("pattern.txt");


	#pragma region dezalocari
	for (i = 0; i < lines; i++) {
		for (j = 0; j < pattern[i].nr_ordine; j++) {
			free(text[i][j]);
		}
		free(text[i]);
	}
	free(text);
	for (i = 0; i < nr_linii; i++) {
		free(pattern[i].vector);
		free(matrix[i]);
	}
	free(pattern);
	free(matrix);
	free(wordsperline);
	free(old_key);
	free(pattern_file);
	#pragma endregion

	return 0;
}