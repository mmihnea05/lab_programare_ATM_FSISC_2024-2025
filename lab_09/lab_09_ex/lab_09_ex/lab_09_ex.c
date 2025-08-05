#define _CRT_SECURE_NO_WARNINGS
#define SIZE 51

#include<stdio.h>

// Exemple de folosire a pointerilor : 

// exemplul 1

/*

int main() {

	int firstvalue = 5, secondvalue = 15;
	int* p1, * p2;

	p1 = &firstvalue;
	p2 = &secondvalue;
	*p1 = 10; // firstvalue = 10
	*p2 = *p1; // secondvalue = 10
	
	p1 = p2; // p1 va începe să pointeze la aceeași adresă ca și p2, deci p1 -> secondvalue
	*p1 = 20; 
	
	printf("%d", firstvalue);
	printf("firstvalue:\t%d\n", firstvalue);
	printf("secondvalue:\t%d\n", secondvalue);

	return 0;
}

*/

// exemplul 2

/*

int main() {


	int numbers[5];
	int* p, i;
	p = numbers;
	*p = 10; // p[0] = 10
	p++;
	*p = 20; // p[1] = 20
	p = &numbers[2];
	*p = 30; // p[2] = 30
	p = numbers + 3;
	*p = 40; // p[3] = 40
	p = numbers;
	*(p + 4) = 50; // p[4] = 50

	for (i = 0; i < 5; i++)
		printf("%d ", numbers[i]);

	// afisare : 10 20 30 40 50

	return 0;
}

*/

// Exercitii : 

int mystrlen(char* src) {

	int lungime = 0;

	while (*src != '\0') {

		lungime++;
		src++;

	}

	return lungime;

}


char* mystrcpy(char* dest, char* src) {

	int index = 0;

	while (*(src + index) != '\0') {

		*(dest + index) = *(src + index);
		
		index++;

	}
	dest[index] = '\0';

	return dest;

}



char* mystrdel(char* src, int pos, int n) {

	int index = pos;

	while (*(src + index + n) != '\0') {

		*(src + index) = *(src + index + n);
		index++;

	}

	src[index] = '\0';

	return src;

}

char* mystrins(char* src, int pos, char* sins) {

	int index = pos;

	while (*(sins + index) != '\0') {
		
		*(src + index) = *(sins + index);
		index++;

	}

	src[index] = '\0';

	return src;

}


void second_MSB(int z) {

	unsigned int test = 1;
	unsigned char* p = (unsigned char*)&test;

	// Little - endian (majoritatea laptopurilor moderne) 
	//  stochează cel mai semnificativ octet la adresa de memorie cea mai mare, iar cel mai puțin semnificativ octet (LSB - Least Significant Byte) la adresa de memorie cea mai mică.

	// Big - endian (stochează cel mai semnificativ octet (MSB - Most Significant Byte) la adresa de memorie cea mai mică.)


	if (*p == 1) {

		printf("Sistemul este Little - endian\n");
		printf("Al doilea cel mai semnificativ octet al lui z este : 0x%X\n", (z >> 8) & 0xFF);
	
	}
	else {

		printf("Sistemul este Big - endian\n");
		printf("Al doilea cel mai semnificativ octet al lui z este : 0x%X\n", (z >> 16) & 0xFF);

	}

	return 0;

}



void rotire_stanga(int z) {

	int z_rotit = (z << 8 | ( (z >> 24) & 0xFF ));

	printf("Rotirea la stanga a numarului z cu 1 octet este: 0x%x\n", z_rotit);

}


void rotire_2_biti(int z) {

	/* (REZOLVARE INCORECTA, SE POATE PROPAGA BITUL DE SEMN !!!)

    char ultim_octet = z & 0xFF;
	printf("0x%x\n", ultim_octet);
	z = z >> 8;
	char penultim_octet = z & 0xFF;
	printf("0x%x\n", penultim_octet);
	z = z >> 8;

	int mask = 0b0011;
	
	char octet = z;
	printf("0x%x\n", octet);

	mask = mask & octet;
	mask = mask << 6;

	octet = octet >> 2;
	octet = octet ^ mask;

	z = (z >> 8) << 8;
	z = z ^ octet;

	

	z = z << 8;
	z = z ^ penultim_octet;

	z = z << 8;
	z = z ^ ultim_octet;

	*/

	
	char* octet = (char*)&z;
	char mask = 0b0011;

	*octet++;
	*octet++;

	mask = mask & *octet;
	mask = mask << 6;


	*octet = *octet >> 2;
	*octet = *octet ^ mask;

	
	printf("Valoarea lui z dupa rotirea la stanga a primilor 2 biti din octetul al 3 lea de la MSB este: 0x%X", z);

}


/*
                                  
0x12345678 = 00010010 00110100 01010110 01111000   

octet = 00110100
mask =  00000011

mask & *octet = 00110100 (mask)

mask << 6 : 00000000


00101011 01010010 11101010 01101011

octet : 10010100
mask :  10000000



*/







int main() {

    char src[SIZE + 1];
	char dest[SIZE + 1];
	char sins[SIZE + 1];
	int pos, n;
	int z;
	
	
	printf("Citeste primul sir de caractere: ");
	fgets(src, SIZE, stdin);
	dest[0] = NULL;

	printf("Citeste pozitia de unde incepe eliminarea caracterelor: ");
	scanf("%d", &pos);
	printf("Citeste numarul de caractere eliminate: ");
	scanf("%d", &n);

	printf("Citeste al doilea sir de caractere: ");
	getchar();
	fgets(sins, SIZE, stdin);
	
	printf("Introduceti numarul intreg z: ");
	scanf("%d", &z);
	
	printf("Lungimea sirului este: %d\n", mystrlen(src));
	printf("Sirul copiat este: %s", mystrcpy(dest, src));
	printf("Sirul de caractere modificat este: %s\n", mystrdel(src, pos, n));
	printf("Sirul de caractere remodificat este: %s", mystrins(src, pos, sins));
	second_MSB(z);
	rotire_stanga(z);
	rotire_2_biti(z);
	

	return 0;
}

