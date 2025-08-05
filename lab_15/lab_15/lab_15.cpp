#define _CRT_SECURE_NO_WARNIGNS_

#include<stdio.h>
#include<stdlib.h>

// "wb" - open for writing in binary mode
// numarul de octeti dintr-un fisier
// size_t = un tip de date (asem. void) care poate lua val max a oricarui tip de date din c
// exemplu fread

/*

int main() {

	FILE* pfile;
	long lSize;
	char* buffer;
	size_t result;

	pfile = fopen("in.bin", "rb");

	if (pfile == NULL) {
		fputs("eroare", stderr);
		exit(1);
	}

	fseek(pfile, 0, SEEK_END);
	lSize = ftell(pfile);
	rewind(pfile);

	buffer = (char*)malloc(lSize * sizeof(char));


	if (buffer == NULL) {
		fputs("Eroare la alocarea dinamica", stderr);
		exit(2);
	}

	result = fread(buffer, 1, lSize, pfile);

	printf("%d", result);

	if (result != lSize) {
		fputs("Eroare citire fisier", stderr);
		exit(3);
	}
	
	fclose(pfile);
	free(buffer);

	return 0;
}

*/

int main() {

	FILE* pFile;
	int ch = 'a';

	pFile = fopen("myfile.txt", "w");
	
	if (pFile == NULL) {
		fputs("Eroare fisier", stderr);
		exit(1);
	}
	
	while (ch = getc(stdin) != EOF) {
		fputc(ch, pFile);
	}
	fclose(pFile);

	return 0;
}
