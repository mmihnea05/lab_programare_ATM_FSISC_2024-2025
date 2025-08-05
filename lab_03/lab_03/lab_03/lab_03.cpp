/*

// generare numar aleatoriu

#include<stdio.h>
#include<stdlib.h>
#include<time.h>


int main() {

	// Inițializează generatorul de numere pseudoaleatoare folosind ora curentă în secunde.
	srand(time(NULL));
	

	// Returneaza un numar intre 0 si RAND_MAX = 32767 - constanta din biblioteca stdlib.h
	int numar_aleator = rand();


	// Afisare numar aleatoriu
	printf("Numarul aleator este: %d", numar_aleator);



	return 0;
}

 ex 1:

#include<stdio.h>

int main() {

	

	printf("%d\n", sizeof(char));
	printf("%d\n", sizeof(unsigned char));
	printf("%d\n", sizeof(signed char));
	printf("%d\n", sizeof(int));
	printf("%d\n", sizeof(unsigned int));
	printf("%d\n", sizeof(short));
	printf("%d\n", sizeof(unsigned short));
	printf("%d\n", sizeof(long));
	printf("%d\n", sizeof(unsigned long));
	printf("%d\n", sizeof(long long));
	printf("%d\n", sizeof(unsigned long long));
	printf("%d\n", sizeof(float));
	printf("%d\n", sizeof(double));


	return 0;
}


  ex 2:

#include<stdio.h>
#define M_PI 3.1415926535

void conversie(float x) {

	float parte_frac;
	int minute, secunde;

	x = x * (float)(180.0 / M_PI);
	parte_frac = x - (int)x;

	minute = (int) (parte_frac * 60);
	
	
	parte_frac = (parte_frac * 60) - minute;

	secunde =(int)(parte_frac * 60);

	printf("%d° %d' %d\\", (int)x, minute, secunde);
}


int main() {

	float x;
	scanf_s("%f", &x);
	conversie(x);

	return 0;
}

  ex.3:

#include<stdio.h>
#include<stdlib.h>
#include<time.h>

int main() {

	srand(5);

	for (int i = 0; i < 5; i++) {
		printf("%d %d %d\n", rand(), rand(), rand());
	}

	// in momentul in care nu schimbam seed - ul, numerele aleatorii afisate prima oara
	// vor ramane aceleasi ori de cate ori am rula programul
	// cand schimbam seed-ul, implicit valorile aleatorii se schimba si ele

	return 0;

}


    ex.4 - cel de sus

    ex. 5:
	indicatii: rand() % a ---> numar aleatoriu intre [0, a - 1]
	           rand() % (b + a + 1) - a ---> numar aleatoriu intre [0, b + a]
			   dar [0, b + a] - a  == [-a, b]
			   a + rand() % (b - a + 1) ---> numar aleat intre [0, b - a] + a ==> [a, b]

#include<stdio.h>
#include<stdlib.h>
#include<time.h>

int main() {

	 int a, b;
	scanf_s("%d %d", &a, &b);

	srand(time(NULL));
	printf("%d\n", rand()%a);
	printf("%d\n", rand()%(b + a + 1) - a);
	printf("%d\n", a + rand()%(b - a + 1));
	printf("%f", (double)rand() / RAND_MAX * (b + a) - a);

	return 0;
}


    ex.6 :
	 
	secventa 1 :

	   x = 1
	   rez_x = -1
	   y = -1

	   afis: 1
	         -1
			 -1

	 secventa 2:

	   x = 1
	   rez_x = 0
	   y = 1

	   afis: 1
	         0
			 1
 
   - rezultatele diferite sunt obtinute din cauza incrementarii postfixate, respectiv
   - celei prefixate

   
   */
//laborator3.cpp

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include<math.h>
   
  


#define MSG_FOUND "Felicitari! Ai ghicit numarul!"


int main()
{
	int numar_ascuns = 0b00000101;
	int numar_introdus;

	
	srand(time(NULL));
	

	
	numar_ascuns = rand() % 100;


	

	int contor = 1, bit_eronat = 0, contor1 = 1, cont = 0;
	int nr_ascuns, nr_introdus;

	do
	{
		printf("Numarul incercat:");

		
		scanf("%d", &numar_introdus);

		


		
	      if (numar_ascuns == numar_introdus) {
			printf(MSG_FOUND);
			return 0;
		}
		else {
			nr_ascuns = numar_ascuns;
			nr_introdus = numar_introdus;

			while ((nr_ascuns % 2) ^ (nr_introdus % 2) == 0) {
				
				contor++;
				nr_ascuns /= 2;
				nr_introdus /= 2;
				bit_eronat = nr_introdus % 2;
				cont++;

			}
			
			printf("Bitul eronat este %d, iar el este al %d bit din reprezentare\n", bit_eronat, cont);
		}
		  
        contor1++;
		cont = 0;
		// 5 - 0000 0101
		// 13 -0000 1101
		//2 ^ 4 = 16
		//2 ^ 3 = 8
		
	} while (numar_ascuns != numar_introdus && contor1 <= 10);

	if (contor1 == 11) {
		printf("Ai atins limita de incercari.");
	}
	

	return 0;
}   



