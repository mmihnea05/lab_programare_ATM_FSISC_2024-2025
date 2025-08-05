/****************************
Alice i-a trimis un e-mail lui Bob in graba. Continutul accestui e-mail ar trebui sa cuprinda un text inteligibil, insa
Bob observa ca unele cuvinte au caractere suplimentare altele decat cele din alfabetul standard. Bob se hotaraste sa
corecteze greselie din email-ul trimis de Alice. Ajutati-l pe Bob sa corecteze continutul primit.
****************************/

/****************************
	1. Mesajul de e-mail primit de Bob se regaseste in fisierul mail.txt. Bob trebuie sa citeasca mai intai intreg continutul
	acestui fisier si sa il stocheze pentru prelucrare ulterioara intr-o variabila de tip sir de caractere (char* mail).
	To do: implementati o functie care sa aloce mai intai spatiu suficient pentru citirea intregului mesaj de email in cadrul
	variabilei de tip sir de caractere si apoi sa citeasca si sa retina continutul fisierului mail.bin.
****************************/

/****************************
	2. Bob corecteaza textul citit din e-mail, astfel: parcurge textul cuvant cu cuvant si daca gaseste un cuvant care pe langa
	litere are si cifre, el elimina cifrele. In cazul in care gaseste un cuvant format doar din cifre, pastreaza acel cuvant,
	considerandu-l un numar din interiorul textului. Dupa ce termina de analizat astfel fiecare cuvant, Bob construieste un nou
	sir de caractere care sa fie reprezentat de continutul corectat al e-mailului (char* new_mail).
	To do: Scrieti o functie (sau mai multe functii) care sa permita realizarea prelucrarilor descrise la acest punct si sa
	produca in final continutul corectat al email-ului primit initial de Bob.
****************************/

/****************************
	3. Dupa ce opereaza corecturile, Bob ii trimite inapoi lui Alice un alt mail in care introduce textul corectat.
	To do: Scrieti o functie prin care sa creati un nou fisier, denumit new_mail.txt, in care sa introduceti sirul de caractere
	obtinut in urma prelucrarilor de la exercitul 2.
****************************/

#define _CRT_SECURE_NO_WARNINGS

#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<conio.h>
#include<stdbool.h>

void numar(char* p) {

	int i = 0;
	bool nr = 0, ch = 0;

	for (i = 0; i < strlen(p); i++) {
		if (strchr("0123456789", p[i])) {
			nr = 1;
		}
		else {
			ch = 1;
		}
	}

	if(nr == 1 && ch == 1){
		i = 0;
		while (i < strlen(p)) {
			if (strchr("0123456789", p[i])) {
				strcpy(p + i, p + i + 1);
			}
			else {
				i++;
			}
		}
	}
	

}

void aloca(char** mail) {

	FILE* ptr;
	ptr = fopen("mail.txt", "r");

	if (ptr == NULL) {
		printf("Eroare la deschiderea fisierului.");
		exit(1);
	}

	int lungime;

	fseek(ptr, 0, 2);
	lungime = ftell(ptr);
	rewind(ptr);

	char* email = (char*)malloc((lungime + 1) * sizeof(char));

	if (email == NULL) {
		printf("Eroare la alocarea dinamica.");
		exit(2);
	}

	char* mesaj = (char*)malloc((lungime + 1) * sizeof(char));

	if (mesaj == NULL) {
		printf("Eroare la alocarea dinamica.");
		exit(3);
	}

	mesaj[0] = '\0';
	email[0] = '\0';

	char ch;
	int linii = 0, i = 0;

	while ((ch = getc(ptr)) != EOF) {
		if (ch == '\n') {
			linii++;
		}
	}

	linii++;
	rewind(ptr);
	printf("%d", linii);
	while (i < linii) {
		fgets(email, lungime, ptr);
		strcat(mesaj, email);
		i++;
	}
    
	printf("%s", mesaj);

	*mail = mesaj;
	fclose(ptr);
}

void binary(char* mail) {

	FILE* fptr;
	fptr = fopen("mail.bin", "wb");

	if (fptr == NULL) {
		printf("Eroare la deschiderea fisierului.");
		exit(3);
	}

	fwrite(mail, strlen(mail), 1, fptr);
	fclose(fptr);

}

void corectare_text(char* mail, char **new_mail) {

	char* email_nou = (char*)malloc((strlen(mail) + 1) * sizeof(char));

	if (email_nou == NULL) {
		printf("Eroare la alocarea dinamica.");
		exit(1);
	}

	email_nou[0] = '\0';

	char* p = strtok(mail, " ");
	int i;
	bool ok = 0;

	while (p) {
		numar(p);
		strcat(email_nou, p);
		strcat(email_nou, " ");
		p = strtok(NULL, " ");
	}
	
	email_nou[strlen(email_nou) - 1] = '\0';
	*new_mail = email_nou;
}

void trimite_mail(char* new_mail) {

	FILE* fptr;
	fptr = fopen("new_mail.txt", "w");
	
	if (fptr == NULL) {
		printf("Eroare la deschiderea fisierului.");
		exit(1);
	}

	fprintf(fptr, "%s", new_mail);
	fclose(fptr);

}

//Functia principala a programului
void main()
{
	char* mail = NULL;
	char* new_mail = NULL;
	//To do: apelul functiei pentru exercitiul 1
	aloca(&mail);
	binary(mail);
	//To do: apelul functiei pentru exercitiul 2.
	corectare_text(mail, &new_mail);
	//To do: apelul functiei pentru exercitiul 3. 
	trimite_mail(new_mail);

	// dezalocari 

	free(mail);
	free(new_mail);


	printf("\nPress any key to continue...");
	_getch();


}