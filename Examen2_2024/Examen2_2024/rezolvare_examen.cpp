#define _CRT_SECURE_NO_WARNINGS

#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>
#include<stdbool.h>
#include<conio.h>
#include<time.h>



typedef struct {

	char nume_film[50];
	float nota_film;
	char nume_actor1[20];
	char nume_actor2[20];

}movies;

typedef struct {

	char nume_regizor[20];
	char** filme;
	int nr_filme;
	float medie_filme;

}director;

typedef struct {

	char nume_actor[20];
	int filme_jucate;

}actors;

typedef struct {

	int lungime_nume_utilizator;
	char* nume_utilizator_criptat;
	char* nume_utilizator_decriptat;
	int nota_atribuita_filmului;
	char* text_recenzie;

}opinion;


int get_lines_from_file(const char* nume_fisier) {

	FILE* fptr = fopen(nume_fisier, "r");
	char ch;
	int num_lines = 0;
	
	while ((ch = getc(fptr)) != EOF) {
		if (ch == '\n') {
			num_lines++;
		}
	}

	fclose(fptr);
	return num_lines;

}

int get_max_length_of_line(const char* nume_fisier) {

	FILE* fptr = fopen(nume_fisier, "r");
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

	return lmax;
	fclose(fptr);
}

movies* read_movies(const char* nume_fisier, int nr_filme, int max_length) {

	movies* filme = (movies*)malloc(nr_filme * sizeof(movies));
	char* aux = (char*)malloc((max_length + 2) * sizeof(aux));
	FILE* fptr = fopen(nume_fisier, "r");
	int i;
	int remember = 0;
	char* p = NULL;

	for (i = 0; i < nr_filme; i++) {
		
		fgets(aux, max_length + 2, fptr);
		aux[strlen(aux) - 1] = '\0';
		p = strtok(aux, ",");

		while (p) {
			if (remember == 0) {
				strcpy(filme[i].nume_film, p);
			}
			else if (remember == 1) {
				filme[i].nota_film = atof(p);
			}
			else if (remember == 2) {
				strcpy(filme[i].nume_actor1, p);
			}
			else if (remember == 3) {
				strcpy(filme[i].nume_actor2, p);
			}
			remember++;
			p = strtok(NULL, ",");
		}
		remember = 0;
		p = NULL;
	}

	fclose(fptr);
	free(aux);
	return filme;
}

void print_movies_and_grade(movies* filme, int nr_filme) {

	int i;

	for (i = 0; i < nr_filme; i++) {
		printf("%s : %.1f\n", filme[i].nume_film, filme[i].nota_film);
	}

}

int find_max_number_of_movies(const char* nume_fisier) {

	FILE* fptr = fopen(nume_fisier, "r");
	int i;
	int num_movies = 0, max_num_movies = 0;
	char ch;

	while ((ch = getc(fptr)) != EOF) {
		if (ch == ',') {
			num_movies++;
		}
		if (ch == '\n') {
			if (num_movies > max_num_movies) {
				max_num_movies = num_movies;
			}
			num_movies = 0;
		}
	}

	fclose(fptr);
	return max_num_movies;

}

director* read_directors(const char* nume_fisier, int nr_regizori, int max_num_movies, int max_length) {

	FILE* fptr = fopen(nume_fisier, "r");
	int i, j, k = 0;
	bool remember_director = false;
	director* regizori = (director*)malloc(nr_regizori * sizeof(director));
	char* aux = (char*)malloc((max_length + 2) * sizeof(char));
	char* p = NULL;

	for (i = 0; i < nr_regizori; i++) {
		
		regizori[i].filme = (char**)malloc(max_num_movies * sizeof(char*));
		for (j = 0; j < max_num_movies; j++) {
			regizori[i].filme[j] = (char*)malloc(max_length * sizeof(director));
		}
		regizori[i].nr_filme = 0;

		fgets(aux, max_length + 2, fptr);
		aux[strlen(aux) - 1] = '\0';
		p = strtok(aux, ",");

		while (p) {
			if (remember_director == false) {
				strcpy(regizori[i].nume_regizor, p);
				remember_director = true;
			}
			else {
				strcpy(regizori[i].filme[k], p);
				k++;
			}
			p = strtok(NULL, ",");
		}

		regizori[i].nr_filme = k;
		remember_director = false;
		p = NULL;
		aux[0] = '\0';
		k = 0;
	}

	printf("\n");

	free(aux);
	fclose(fptr);
	return regizori;
}

void print_arithmetical_mean(movies *filme, int nr_filme, director* regizori, int nr_regizori) {

	int i, j, k;
	float medie = 0.0;
	int num_movies = 0;

	for (i = 0; i < nr_regizori; i++) {
		regizori[i].medie_filme = 0.0;
		for (j = 0; j < regizori[i].nr_filme; j++) {
			for (k = 0; k < nr_filme; k++) {
				if (strcmp(regizori[i].filme[j], filme[k].nume_film) == 0) {
					regizori[i].medie_filme = regizori[i].medie_filme + filme[k].nota_film;
					num_movies++;
					break;
				}
			}
		}
		regizori[i].medie_filme = regizori[i].medie_filme / (float)num_movies;
		num_movies = 0;
	}

	for (i = 0; i < nr_regizori; i++) {
		printf("Regizor : %s | Media filmelor : %.1f\n", regizori[i].nume_regizor, regizori[i].medie_filme);
	}

	printf("\n");
}

actors* read_actors(movies* filme, int nr_filme, int nota, int *nr_actori) {

	int i, j = 0;
	(*nr_actori) = nr_filme * 2;

	char temp[20];
	temp[0] = '\0';

	char** aux = (char**)malloc((*nr_actori) * sizeof(char*));
	for (i = 0; i < nr_filme * 2; i++) {
		aux[i] = (char*)malloc(20 * sizeof(char));
	}


	for (i = 0; i < nr_filme; i++) {
		strcpy(aux[j], filme[i].nume_actor1);
		j++;
		strcpy(aux[j], filme[i].nume_actor2);
		j++;
	}


	for (i = 0; i < (*nr_actori) - 1; i++) {
		for (j = i + 1; j < (*nr_actori); j++) {
			if (strcmp(aux[i], aux[j]) > 0) {
				strcpy(temp, aux[i]);
				strcpy(aux[i], aux[j]);
				strcpy(aux[j], temp);
				temp[0] = '\0';
			}
		}
	}

	for (i = 0; i < (*nr_actori) - 1; i++) {
		if (strcmp(aux[i], aux[i + 1]) == 0) {
			aux[i][0] = '\0';
		}
	}

	actors* actori = (actors*)malloc((*nr_actori) * sizeof(actors));
	j = 0;

	for (i = 0; i < (*nr_actori); i++) {
		if (aux[i][0] != '\0') {
			strcpy(actori[j++].nume_actor, aux[i]);
		}
	}

	(*nr_actori) = j;


	for (i = 0; i < nr_filme; i++) {
		free(aux[i]);
	}
	free(aux);

	return actori;

}

void movies_played(movies* filme, int nr_filme, actors** actori, int nr_actori, int nota) {

	int i, j;
	int max_filme_jucate = 0;
	actors* actor = *actori;

	for (i = 0; i < nr_actori; i++) {
		actor[i].filme_jucate = 0;
	}

	for (i = 0; i < nr_filme; i++) {
		if (filme[i].nota_film >= nota) {
			for (j = 0; j < nr_actori; j++) {
				if (strcmp(actor[j].nume_actor, filme[i].nume_actor1) == 0 || strcmp(actor[j].nume_actor, filme[i].nume_actor2) == 0) {
					actor[j].filme_jucate++;
				}
			}
		}
	}

	for (i = 0; i < nr_actori; i++) {
		if (actor[i].filme_jucate > max_filme_jucate) {
			max_filme_jucate++;
		}
	}

	printf("Numele actorilor care au jucat in cele mai multe filme cu nota mai mare sau egala decat %d sunt: \n", nota);
	for (i = 0; i < nr_actori; i++) {
		if (actor[i].filme_jucate == max_filme_jucate) {
			printf("%s\n", actor[i].nume_actor);
		}
	}

	printf("\n");
	*actori = actor;

}

bool check_if_trilogy(char* movie, movies *filme, int nr_filme) {

	int i, j;
	int lungime = strlen(movie);
	int num_of_trilogies = 0;

	for (i = 0; i < nr_filme; i++) {
		for (j = 0; j < strlen(filme[i].nume_film); j++) {
			if (filme[i].nume_film[j] == ':') {
				num_of_trilogies++;
			}
		}
	}

	if (num_of_trilogies != 3) {
		return false;
	}

	for (i = 0; i < lungime; i++) {
		if (movie[i] == ':') {
			return true;
		}
	}
	
	return false;
}

void print_trilogies(movies* filme, int nr_filme, director* regizori, int nr_regizori) {

	int i, j, k;
	bool print_text = false;

	for (i = 0; i < nr_regizori; i++) {
		
		for (j = 0; j < regizori[i].nr_filme; j++) {
			for (k = 0; k < nr_filme; k++) {
				if (strcmp(regizori[i].filme[j], filme[k].nume_film) == 0 && check_if_trilogy(filme[k].nume_film, filme, nr_filme) == true) {
					if (print_text == false) {
						printf("Regizorul %s a regizat urmatoarele trilogii: \n", regizori[i].nume_regizor);
						print_text = true;
					}
					printf("%s\n",filme[k].nume_film);
				}
			}
		}
		if (print_text == true) {
			printf("\n");
		}
		print_text = false;
	}

}

void order_movies_by_grade(movies** filme, int nr_filme){

	int i, j;
	movies* movie = *filme;
	movies aux;

	for (i = 0; i < nr_filme - 1; i++) {
		for (j = i + 1; j < nr_filme; j++) {
			if (movie[i].nota_film < movie[j].nota_film) {
				aux = movie[i];
				movie[i] = movie[j];
				movie[j] = aux;
			}
		}
	}

	*filme = movie;

}

void find_movies(movies* filme, int nr_filme, int lungime_max) {

	int i, j, k;
	int index = 0;
	char ch, newline;
	char primul_film[50];
	bool film_gasit = true;
	bool first_movie = false;
	
	primul_film[0] = '\0';

	char* litere_cautate = (char*)malloc(lungime_max * sizeof(char));
	litere_cautate[index] = '\0';

	while (1) {
		
		if (litere_cautate[0] == '\0') {
			printf("Introduceti numele filmului pentru cautare: ");
			scanf("%c", &ch);
		}
		else {
			printf("Introduceti numele filmului pentru cautare: ");
			scanf("%c", &newline);

			for (k = 0; k < strlen(litere_cautate); k++) {
				printf("%c", litere_cautate[k]);
			}

			scanf("%c", &ch);

			if (ch == '\t') {
				system("cls");
				printf("Introduceti numele filmului pentru cautare: ");
				printf("%s\n", primul_film);
				break;
			}
		}

		primul_film[0] = '\0';
		litere_cautate[index] = ch;
		index++;
		litere_cautate[index] = '\0';

		system("cls");

		printf("Lista filmelor in baza cautarii este: \n");
		for (i = 0; i < nr_filme; i++) {
			for (j = 0; j < index && film_gasit == true; j++) {
				if (litere_cautate[j] != filme[i].nume_film[j]) {
					film_gasit = false;
				}
			}
			if (film_gasit == true) {
				printf("%s\n", filme[i].nume_film);
				if (first_movie == false) {
					strcpy(primul_film, filme[i].nume_film);
					first_movie = true;
				}
			}
			film_gasit = true;
		}
		first_movie = false;
	}

	free(litere_cautate);
}

void find_movies_without_newline(movies *filme, int nr_filme, int lungime_max) {

	int i, j, k;
	int index = 0;
	char ch;
	char primul_film[50];
	bool film_gasit = true;
	bool first_movie = false;

	primul_film[0] = '\0';

	char* litere_cautate = (char*)malloc(lungime_max * sizeof(char));
	litere_cautate[index] = '\0';

	while (1) {

		if (litere_cautate[0] == '\0') {
			printf("Introduceti numele filmului pentru cautare: ");
			ch = (char)_getch();
		}
		else {
			printf("Introduceti numele filmului pentru cautare: ");
			for (k = 0; k < strlen(litere_cautate); k++) {
				printf("%c", litere_cautate[k]);
			}

			ch = (char)_getch();

			if (ch == '\t') {
				system("cls");
				printf("Introduceti numele filmului pentru cautare: ");
				printf("%s\n", primul_film);
				break;
			}
		}

		primul_film[0] = '\0';
		litere_cautate[index] = ch;
		index++;
		litere_cautate[index] = '\0';

		system("cls");

		printf("Lista filmelor in baza cautarii este: \n");
		for (i = 0; i < nr_filme; i++) {
			for (j = 0; j < index && film_gasit == true; j++) {
				if (litere_cautate[j] != filme[i].nume_film[j]) {
					film_gasit = false;
				}
			}
			if (film_gasit == true) {
				printf("%s\n", filme[i].nume_film);
				if (first_movie == false) {
					strcpy(primul_film, filme[i].nume_film);
					first_movie = true;
				}
			}
			film_gasit = true;
		}
		first_movie = false;
	}

	free(litere_cautate);

}

int get_max_length_of_binary_file(const char* nume_fisier) {

	int l = 0;
	char ch;
	FILE* fptr = fopen(nume_fisier, "rb");

	while ((ch = getc(fptr)) != EOF) {
		l++;
	}

	fclose(fptr);
	return l;

}

char* get_info_from_file(const char* nume_fisier, int file_length) {

	FILE* fptr = fopen(nume_fisier, "rb");
	char* sir = (char*)malloc((file_length + 2) * sizeof(char));

	fread(sir, 1, file_length, fptr);
	sir[file_length - 2] = '\0';

	fclose(fptr);
	return sir;
}

int find_number_of_opinions(char* info, int file_length) {

	int i;
	int num_of_opinions = 0;

	for (i = 0; i < file_length - 2; i++) {
		if (info[i] == 'Ç' && info[i + 1] == 'È') {
			num_of_opinions++;
		}
	}

	num_of_opinions++;
	return num_of_opinions;
}

opinion* find_reviews(char* info, int file_length, int num_of_opinions) {

	int i;
	int remember = 0;

	opinion* recenzii = (opinion*)malloc(num_of_opinions * sizeof(opinion));
	char* p = NULL;

	//delimitam recenziile

	char** opinions = (char**)malloc(num_of_opinions * sizeof(char**));
	for (i = 0; i < num_of_opinions; i++) {
		opinions[i] = (char*)malloc(file_length * sizeof(char));
	
	}

	i = 0;

	p = strtok(info, "ÇÈ");
	while (p) {
		strcpy(opinions[i], p);
		i++;
		p = strtok(NULL, "ÇÈ");
	}

	//introducem in structura
	
	for (i = 0; i < num_of_opinions; i++) {

		p = strtok(opinions[i], "|");

		while (p) {
			if (remember == 0) {
				recenzii[i].lungime_nume_utilizator = atof(p);
			} 
			if (remember == 1) {
				recenzii[i].nume_utilizator_criptat = _strdup(p);
				recenzii[i].nume_utilizator_decriptat = _strdup(p);
			}
			if (remember == 2) {
				recenzii[i].nota_atribuita_filmului = atof(p);
			}
			if (remember == 3) {
				recenzii[i].text_recenzie = (char*)malloc((strlen(p) + 2) * sizeof(char));
				strcpy(recenzii[i].text_recenzie, p);
			}
			remember++;
			p = strtok(NULL, "|");
		}

		remember = 0;
	}


	for (i = 0; i < num_of_opinions; i++) {
		free(opinions[i]);
	}
	free(opinions);

	return recenzii;

}

void reorder_bits(opinion** recenzii, int num_of_opinions) {

	int i, j;
	opinion* opinii = *recenzii;


	for (i = 0; i < num_of_opinions; i++) {

		for (j = 0; j < opinii[i].lungime_nume_utilizator; j++) {

			unsigned char first_four_bits = 0b0;
			unsigned char last_three_bits = 0b0;

			last_three_bits = last_three_bits | opinii[i].nume_utilizator_criptat[j];
			last_three_bits = last_three_bits >> 5;
			last_three_bits = last_three_bits << 5;
			last_three_bits = last_three_bits >> 5;

			first_four_bits = first_four_bits | opinii[i].nume_utilizator_criptat[j];
			first_four_bits = first_four_bits << 3;

			opinii[i].nume_utilizator_criptat[j] = 0b0;
			opinii[i].nume_utilizator_criptat[j] = first_four_bits | last_three_bits;
		}
	}

	*recenzii = opinii;

}

void find_decryption_key(opinion** recenzii, int num_of_opinions) {

	int* index;
	int size;
	int i, j;
	int AI = 0b0;
	int BI = 0b0;
	int OKI;
	
	opinion* opinii = *recenzii;
	srand(time(NULL));

	for (i = 0; i < num_of_opinions; i++) {

		size = opinii[i].lungime_nume_utilizator;
		index = (int*)malloc(size * sizeof(int));
		for (j = 0; j < size; j++) {
			index[j] = rand() % (size + 1);
		}

		//aflam AI si BI

		unsigned char b0 = 0b0001;
		unsigned char b1 = 0b0010;
		unsigned char b2 = 0b0100;
		unsigned char b3 = 0b1000;
		unsigned char b4 = 0b10000;
		unsigned char b7 = 0b10000000;

		for (j = 0; j < size; j++) {
			
			b0 = b0 ^ (unsigned char)index[j];
			b0 = (b0 << 7) >> 7;
			b1 = b1 ^ (unsigned char)index[j];
			b1 = (b1 << 6) >> 7;
			b2 = b2 ^ (unsigned char)index[j];
			b2 = (b2 << 5) >> 7;
			b3 = b3 ^ (unsigned char)index[j];
			b3 = (b3 << 4) >> 7;
			b4 = b4 ^ (unsigned char)index[j];
			b4 = (b4 << 3) >> 7;
			b7 = b7 ^ (unsigned char)index[j];

			//aflam octetul cheii de decriptare

			AI = b0 & b1 & b2;
			BI = b3 | b4;

			OKI = (b7 ^ 0xCC) | (AI & BI);

			//aflam octetul rezultat in urma operatiei de decriptare
			
			opinii[i].nume_utilizator_decriptat[j] = opinii[i].nume_utilizator_criptat[j] ^ OKI;

		}


		free(index);
	}

	*recenzii = opinii;
}

void print_reviews(opinion* recenzii, int num_of_opinions) {

	int i;

	printf("\nRecenziile cu numele utilizatorului decriptat sunt: \n");
	for (i = 0; i < num_of_opinions; i++) {
		printf("%d\t%s\t%d\t%s\n", recenzii[i].lungime_nume_utilizator, recenzii[i].nume_utilizator_decriptat, recenzii[i].nota_atribuita_filmului,
			recenzii[i].text_recenzie);
	}

}

int main(int argc, char **argv) {

	int i, j;

	int nr_filme = get_lines_from_file("Filme.txt");
	int max_length = get_max_length_of_line("Filme.txt");
	movies* filme = read_movies("Filme.txt", nr_filme, max_length);
	print_movies_and_grade(filme, nr_filme);

	int nr_regizori = get_lines_from_file("Regizori.txt");
	int max_num_movies = find_max_number_of_movies("Regizori.txt");
	int l_max_regizori = get_max_length_of_line("Regizori.txt");
	director* regizori = read_directors("Regizori.txt", nr_regizori, max_num_movies, l_max_regizori);
	print_arithmetical_mean(filme, nr_filme, regizori, nr_regizori);

	int n = atof(argv[1]);
	int nr_actori;
	actors* actori = read_actors(filme, nr_filme, n, &nr_actori);
	movies_played(filme, nr_filme, &actori, nr_actori, n);
	
	print_trilogies(filme, nr_filme, regizori, nr_regizori);

	order_movies_by_grade(&filme, nr_filme);
	//find_movies(filme, nr_filme, max_length);
	find_movies_without_newline(filme, nr_filme, max_length);

	char nume_fisier[20];
	printf("Introduceti numele fisierului de la tastatura: ");
	scanf("%s", nume_fisier);
	int file_length = get_max_length_of_binary_file(nume_fisier);
	char* info = get_info_from_file(nume_fisier, file_length);
	file_length = strlen(info);
	int num_of_opinions = find_number_of_opinions(info, file_length);
	opinion* recenzii = find_reviews(info, file_length, num_of_opinions);
	reorder_bits(&recenzii, num_of_opinions);
	find_decryption_key(&recenzii, num_of_opinions);
	print_reviews(recenzii, num_of_opinions);

	#pragma region dezalocari

	for (i = 0; i < nr_regizori; i++) {
		for (j = 0; j < max_num_movies; j++) {
			free(regizori[i].filme[j]);
		}
	}
	free(regizori);
	free(filme);
	free(actori);
	free(info);
	for (i = 0; i < num_of_opinions; i++) {
		free(recenzii[i].nume_utilizator_criptat);
		free(recenzii[i].nume_utilizator_decriptat);
		free(recenzii[i].text_recenzie);
	}
	free(recenzii);

	#pragma endregion

	return 0;
} 