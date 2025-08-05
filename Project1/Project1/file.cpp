#define _CRT_SECURE_NO_WARNINGS

#include<stdio.h>
#include<string.h>
#include<stdlib.h>

void main() {

	char s[100] = "receive:  (243) ,  (43.53)";
	char type[10];
	int num;
	float num1;

	sscanf(s, "%[^:]: (%d) , (%f)", type, &num, &num1);
	printf("%s %d %.2f", type, num, num1);

}