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

//Functia principala a programului
void main()
{
	char *mail=NULL;
	char *new_mail=NULL;
	//To do: apelul functiei pentru exercitiul 1

	//To do: apelul functiei pentru exercitiul 2.

	//To do: apelul functiei pentru exercitiul 3. 

	printf("\nPress any key to continue...");
	_getch();


}