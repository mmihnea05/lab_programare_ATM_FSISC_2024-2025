#define _CRT_SECURE_NO_WARNINGS
#include<stdio.h>
#include<stdlib.h>
#include <string.h>
#include<time.h>
#include<ctype.h>

struct KeyPair {
	char priv[10];
	char pub[10];
};
struct transaction {
	char type[10];
	float sum;
	char pubkey[10];
};
void generate_key(char key[10])
{
	int c;
	for (int i = 0; i < 9; i++)
	{
		c = (rand() % 94) + 33;
		key[i] = (char)c;
	}
	key[9] = '\0';
}

void generateKeyFile(const char* filename, int n)
{
	FILE* f = fopen(filename, "w");
	fprintf(f, "%d\n", n);
	char key[10];
	for (int i = 0; i < n; i++)
	{
		generate_key(key);
		fprintf(f, "%s ", key);
		generate_key(key);
		if(i==n-1)
			fprintf(f, "%s", key);
		else
			fprintf(f, "%s\n", key);
	}
	fclose(f);
}
void construct_from_file(KeyPair** K, const char* filename, int* nk)
{
	FILE* f = fopen(filename, "r");
	fscanf(f, "%d", nk);
	*K = (KeyPair*)malloc(sizeof(KeyPair) * (*nk));
	for (int i = 0; i < *nk; i++)
	{
		fscanf(f, "%s", (*K)[i].priv);
		fscanf(f, "%s", (*K)[i].pub);
	}
	fclose(f);
}

void print_obfuscated(char key[])
{
	for (int i = 0; i < strlen(key); i++)
	{
		if ((isalpha(key[i])) || ((isdigit(key[i]))))
			printf("*");
		else
			printf("+");
	}
}
void print_elements(struct KeyPair* K, int n)
{
	for (int i = 0; i < n; i++)
	{
		print_obfuscated(K[i].priv);
		printf(" %s\n", K[i].pub);
	}
}
int countlines(const char* filename)
{
	FILE* f = fopen(filename, "r");
	char buff[200];
	int count = 0;
	while (!feof(f))
	{
		fgets(buff, 200, f);
		count++;
	}
	fclose(f);
	return count;
}
float stringsumtofloat(char* sir)
{
	char* p = (char*)malloc(strlen(sir) + 1);
	strcpy(p, sir);
	p[strlen(p) - 1] = '\0';
	char* q = (char*)malloc(strlen(p));
	strcpy(q, p + 1);
	return atof(q);
}
void read_transactions(transaction** T, int* n, const char* filename)
{
	*n = countlines(filename);
	*T = (transaction*)malloc(sizeof(transaction) * (*n));
	FILE* f = fopen(filename, "r");
	char buff[200];
	char* p, del[] = " \n";
	int i = 0;
	char stringsum[30];
	while (!feof(f))
	{
		fgets(buff, 200, f);
		p = strtok(buff, del);
		strcpy((*T)[i].type, p);
		p = strtok(NULL, del);
		strcpy(stringsum, p);
		(*T)[i].sum = stringsumtofloat(stringsum);
		p = strtok(NULL, del);
		strcpy((*T)[i].pubkey, p);
		i++;
	}
	fclose(f);
}

void read_privatekey(const char* filename, char key[10])
{
	FILE* f = fopen(filename, "r");
	fscanf(f, "%s", key);
	fclose(f);
}

void find_publickey(KeyPair *K, int n,  char priv[], char pub[10])
{
	for (int i = 0; i < n; i++)
	{
		if (strcmp(K[i].priv, priv) == 0)
		{
			strcpy(pub, K[i].pub);
			break;
		}
	}
}

float sold(transaction* T, int nt, KeyPair k)
{
	float sum = 0;
	for (int i = 0; i < nt; i++)
	{
		if (strcmp(T[i].pubkey, k.pub) == 0)
		{
			if (strcmp(T[i].type, "Send:") == 0)
				sum = sum - T[i].sum;
			if (strcmp(T[i].type, "Receive:") == 0)
				sum = sum + T[i].sum;
		}
	}
	return sum;
}
float sold_taxes(transaction* T, int nt, KeyPair k)
{
	float sum = 0;
	for (int i = 0; i < nt; i++)
	{
		if (strcmp(T[i].pubkey, k.pub) == 0)
		{
			if (strcmp(T[i].type, "Send:") == 0)
				sum = sum - (0.01*T[i].sum) -T[i].sum;
			if (strcmp(T[i].type, "Receive:") == 0)
				sum = sum + T[i].sum;
		}
	}
	return sum;
}
float gain_taxes(transaction* T, int nt)
{
	float sum = 0;
	for (int i = 0; i < nt; i++)
	{
		if (strcmp(T[i].type, "Send:") == 0)
			sum = sum + T[i].sum * 0.01;
	}
	return sum;
}

void encode_base64(const char* file1, const char* file2)
{
	char base64[64] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+";
	unsigned char* input = NULL;
	unsigned char* coded = NULL;
	int i;
	FILE* f = fopen(file1, "rb");
	fseek(f, 0, SEEK_END);
	int l = ftell(f);
	int dim1;
	if (l % 3 != 0) {
		dim1 = l + 3 - (l % 3);
	}
	else {
		dim1 = l;
	}
	int dim2 = (dim1 / 3) * 4; //dimensiunea pentru coded
	input = (unsigned char*)malloc(dim1 * sizeof(unsigned char));
	coded = (unsigned char*)malloc(dim2 * sizeof(unsigned char) + 1);
	rewind(f);
	fread(input, l, 1, f);
	fclose(f);
	for (i = l; i < dim1; i++)
		input[i] = 0;
	unsigned char cod1, cod2, cod3, cod4;
	int j = 0;
	i = 0;
	while ((i < dim1) && (j < dim2))
	{
		//input[i], input[i+1], input[i+2]
		cod1 = input[i] >> 2;
		cod2 = ((input[i] & 3) << 4) | (input[i + 1] >> 4);
		cod3 = ((input[i + 1] & 15) << 2) | (input[i + 2] >> 6);
		unsigned char x = input[i + 2] << 2;
		cod4 = x >> 2;
		coded[j++] = base64[(int)cod1];
		coded[j++] = base64[(int)cod2];
		coded[j++] = base64[(int)cod3];
		coded[j++] = base64[(int)cod4];
		//printf("%c%c%c%c", base64[(int)cod1], base64[(int)cod2], base64[(int)cod3], base64[(int)cod4]);
		i = i + 3;
	}
	if (l % 3 != 0) {
		int padding = 3 - l % 3;
		for (i = dim2 - 1; i > dim2 - 1 - padding; i--)
			coded[i] = '=';
	}
	coded[dim2] = '\0';
	f = fopen(file2, "wb");
	//printf("%s", coded);
	fwrite(coded, dim2, 1, f);
	fclose(f);
}
unsigned char index(unsigned char code)
{
	char base64[64] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+";
	int i, j=0;
	for (i = 0; i < 63; i++)
		if (base64[i] == code)
			j = i;
	return j;
}
void decode_base64(const char* file)
{
	
	unsigned char* output = NULL;
	unsigned char* coded = NULL;
	int i, padding=0;
	FILE* f = fopen(file, "r");
	fseek(f,SEEK_SET, SEEK_END);
	int l = ftell(f);
	rewind(f);
	coded = (unsigned char*)malloc(l * sizeof(unsigned char));
	fread(coded, l, 1, f);
	fclose(f);
	int dim1;
	dim1 = (l / 4) * 3;  //nr de octeti din output cu padding
	output = (unsigned char*)malloc(dim1 * sizeof(unsigned char));
	i = l - 1;
	while (coded[i] == '=')
	{
		padding++;
		coded[i] = 0;
		i--;
	}
	//dim2 = dim1 - padding;
	i = 0;
	int j = 0, cod1, cod2, cod3, cod4;
 	while ((i < l)&&(j<dim1))
	{
		cod1 = index(coded[i]);
		cod2 = index(coded[i + 1]);
		cod3= index(coded[i + 2]);
		cod4=index(coded[i + 3]);
		output[j++] = (cod1 << 2) |(cod2 >> 4);
		output[j++] = (cod2 << 4) | (cod3>> 2);
		output[j++] = (cod3 << 6) | cod4;
		i = i + 4;
	}
	/*i = dim1-1;
	while (output[i] == 0)
	{
		output[i] = '\0';
		i--;
	}*/
	
	printf("%s", output);

}
int main(int argc, char* argv[])
{
	//srand(time(NULL));
	//int n;
	//n = atoi(argv[1]);
	////generateKeyFile("keys.txt", n);
	//KeyPair* K;
	//int nk;
	//construct_from_file(&K, "keys.txt", &nk);
	///*for (int i = 0; i < nk; i++)
	//	printf("%s\t%s\n", K[i].priv, K[i].pub);*/
	//print_elements(K, nk);

	//transaction* T;
	//int nT;
	//read_transactions(&T, &nT, "transactions.txt");
	//KeyPair Bob;
	//read_privatekey("Bob.txt", Bob.priv);
	//find_publickey(K, nk, Bob.priv, Bob.pub);
	//printf("%s - %s sold: %.2f\n", Bob.priv, Bob.pub, sold(T, nT, Bob));
	//printf("Soldul lui Bob dupa taxe este: %.3f\n ", sold_taxes(T, nT, Bob));
	//printf("Totalul taxelor incasate este: %.4f\n", gain_taxes(T, nT));

	encode_base64("input.in", "code.in");
	decode_base64("code.in");

}