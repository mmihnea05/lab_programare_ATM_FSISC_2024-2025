#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

/*
	De aceastã datã, Bob are nevoie de un program
	care sã detecteze maximul a 5 numere.
	Acestea vor fi introduse de la tastaturã.
*/

void main()
{

	//to do 1

	/*
	int x, index = 0, max_num = 0;


	do {

	  scanf("%d", &x);
	  if (x > max_num) {
		  max_num = x;
	  }

		index++;

	} while (index < 5);

	printf("Numarul maxim dintre cele 5 este %d", max_num);

	*/

	//to do 2
	/*
	int x, index = 0, max_num = 0;

	while (index < 5) {

		scanf("%d", &x);

		if (x > max_num) {
			max_num = x;
		}

		index++;
	}
	
	printf("Numarul maxim dintre cele 5 este %d", max_num);
	*/

	//to do 3

	int x, i = 0, max_num = 0;

	for (i = 0; i < 5; i++) {
		
		scanf("%d", &x);
		
		if (x > max_num) {
			max_num = x;
		}
	}

	printf("Numarul maxim dintre cele 5 este %d", max_num);
}

//To do 1: implementati programul folosind o bucla do while.
//To do 2: realizati aceleasi functionalitati, utilizand bucla while
//To do 3: realizati aceleasi functionalitati, utilizand bucla for


/*
 a = 10
 b = 12 
 c = 7
 d = 21
 e = 2

 d > b > a > c > e

*/