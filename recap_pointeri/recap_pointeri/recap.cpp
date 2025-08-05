#define _CRT_SECURE_NO_WARNINGS
#define SIZE 101

#include<stdio.h>
#include<string.h>
#include<stdbool.h>

void ex1() {

	int x = 5;
	unsigned char* p = (unsigned char*)&x;
	char c[] = { 'm', 'i', 'h', 'n', 'e', 'a' };
	float y = 5.1;

	printf("Stackframe-ul este : ");

	while (p < (unsigned char *) &y) {

		printf("0x%x ", *p);
		p = p + 1;
	}
    
	printf("\n");

}

void prbl_6_ptr() {

	char s[] = { 'r','a','d','a','r','\0'};
	char* p = (char*) & s;

	bool ok = true;
	int lungime = strlen(s);

	for (int i = 0; i < lungime / 2; i++) {
		
		if (*(p + i) != *(p + (lungime - i - 1))){
			ok = false;
		}
	}

	if (ok == true) {
		printf("Sirul este palindrom.");
	}
	else {
		printf("Sirul nu este palindrom.");
	}

	printf("\n");

}

void concatenate_string() {

	char s1[15] = { 'M', 'i', 'h', 'n', 'e', 'a'};
	char s2[15] = { 'M','a','i','a'};

	unsigned char* p = (unsigned char*)&(s2[0]);
	int c = 0;
	int lungime = strlen(s2);

	p = p - 42;

	for (int i = 0; i < strlen(s2); i++) {
		*p = s2[i];
		p = p + 1;
	}

	printf("Sirul concatenat este: %s", s1);
	printf("\n");
}

void del_array_element() {

	int n, k;
	int v[SIZE] = { 0 };
	int i;
	
	printf("Introduceti numarul n: ");
	scanf("%d", &n);

	printf("Introduceti numarul k: ");
	scanf("%d", &k);

	printf("Introduceti cele n elemente: ");
	for (i = 0; i < n; i++) {
		scanf("%d", &v[i]);
	}

	int* p = (int*)&v[k];


	for (int i = k + 1; i < n; i++) {
		*p = v[i];
		p = p + 1;

	}

	n = n - 1;

	for (int i = 0; i < n; i++) {
		printf("%d ", v[i]);
	}
}

int main() {

	ex1();
	prbl_6_ptr();
	concatenate_string();
	del_array_element();
	return 0;
}