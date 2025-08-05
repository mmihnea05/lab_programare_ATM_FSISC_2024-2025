#define _CRT_SECURE_NO_WARNIGNS_

#include<stdio.h>
#include<string.h>;
#include<stdlib.h>


void citeste_vector_din_fisier(int* v, FILE *ptr, int n) {

	int i;
	for (i = 0; i < n; i++) {
		fscanf(ptr, "%d", &v[i]);
		printf("%d ", v[i]);
	}

}

void main() {

	char text[] = "DEADBEEF";
	int beef = 0xdeadbeef;
	int beef1 = 0xDEADBEEF;

	FILE* ptr = fopen("file1.txt", "w");

	if (ptr == NULL) {
		printf("Eroare la deschiderea fisierului.");
		exit(0);
	}

	fprintf(ptr, "%s", text);

	fclose(ptr);

	ptr = NULL;

	ptr = fopen("file2.bin", "wb");

	if (ptr == NULL) {
		printf("Eroare la deschiderea fisierului.");
		exit(1);
	}
	
	fwrite(&beef, sizeof(beef), 1, ptr);

	fclose(ptr);

	ptr = NULL;

	ptr = fopen("file3.txt", "r");

	if (ptr == NULL) {
		printf("Eroare la alocarea dinamica.");
		exit(2);
	}

	int n;

	printf("Introduceti numarul n: ");
	scanf("%d", &n);

	int* v = (int*)malloc(n * sizeof(int));

	if (v == NULL) {
		printf("Eroare la alocarea dinamica.");
		exit(3);
	}

	citeste_vector_din_fisier(v, ptr, n);

	fclose(ptr);
	free(v);

	ptr = fopen("file3.txt", "a");

	if (ptr == NULL) {
		printf("Eroare la deschiderea fisierului.");
		exit(4);
	}

	perror("Am o eroare.");
	
}