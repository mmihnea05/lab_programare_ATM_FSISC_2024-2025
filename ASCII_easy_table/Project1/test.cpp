#include<stdio.h>


int main() {


	char c;
	int i;

	printf("   ASCII TABLE\n");
	printf(".................\n");
	printf("dec    hex    char\n");
	printf(".................\n");
	for (i = 0; i < 128; i++) {
	
		printf("%d\t%x\t%c\n", i, i, i, i);
		printf(".................\n");
	}


	return 0;
}


/*
   %o - baza8
   %x - baza16
   \t - tab 

*/