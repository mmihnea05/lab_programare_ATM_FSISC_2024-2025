#define _CRT_SECURE_NO_WARNINGS

#include<stdio.h>
#include<string.h>

struct elev {

	char nume[20];
	int numar;
	void* referinta;

};


int main() {

	struct elev elev1;
	strcpy(elev1.nume, "Student");
	elev1.numar = 10;

	elev1.referinta = (char*)&elev1.nume;
	elev1.referinta = (char*)elev1.referinta + 20;
	*(char*)(elev1.referinta) = 15;

	printf("Afisare: %s %d", elev1.nume, elev1.numar);

	return 0;
}