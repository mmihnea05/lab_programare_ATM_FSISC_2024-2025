#define _CRT_SECURE_NO_WARNINGS
#define SIZE 101
#define SIZE_V 11

#include<stdio.h>
#include<math.h>
#include<stdbool.h>
#include<string.h>

void adunare_numere(int v_x[SIZE_V], int vect[SIZE_V], int *cifx) {

    int rezultat[SIZE_V] = { 0 };
    int index;
    
    for (index = 0; index < *cifx; index++) {
        if (v_x[index] + vect[index] < 10) {
            rezultat[index] = rezultat[index] + v_x[index] + vect[index];
        }
        else if(v_x[index] + vect[index] >= 10){
            rezultat[index] = rezultat[index] + (v_x[index] + vect[index]) % 10;
            rezultat[index + 1]++;
            if (index + 1 == *cifx) {
                *cifx = *cifx + 1;
            }
        }
    }
  
    for (index = 0; index < *cifx; index++) {
        v_x[index] = rezultat[index];
        rezultat[index] = 0;
    }
}

void afisare_stackframe(char* start, int size) {

    int i;

    for (i = 0; i <= size; i++) {

        printf("Ox%02X\t",(unsigned char)start[i]);
        
        if ((i + 1) % 4 == 0) {
            printf("\n");
        }

    }

    printf("\n");

}

void problema1() {

    unsigned int v[SIZE], n;
    unsigned int index = 0;
    int lungimemax = 0, lungime = 0, li = 0, ls = 0, limax = 0, lsmax = 0;

    printf("Introduceti numarul n: ");
    scanf("%d", &n);

    printf("Introduceti cele n numere:\n");

    while (index < n) {
        scanf("%d", &v[index]);
        index++;
    }

    li = 0;

    for (index = 0; index < n - 1; index++) {

        if (v[index] < v[index + 1]) {
            lungime++;
            
        }
        else {
            
            lungime++;
            if (lungime > lungimemax) {
                lungimemax = lungime;
                ls = index;
                lsmax = ls;
                limax = li;
            }
            lungime = 1;
            li = index + 1;
        }
    }

    if (lungime > lungimemax) {
        lungimemax = lungime;
        ls = index;
        lsmax = ls;
        limax = li;
    }

    printf("Cea mai lunga secventa de nr consec strict cresc este:\n");

    for (index = limax; index <= lsmax; index++) {
        printf("%d ", v[index]);
    }

    printf("\n");
}

void problema2() {

    int m, n;
    int i, j;
    int mat[SIZE + 1][SIZE + 1] = { 0 };

    printf("Introduceti numarul de linii: ");
    scanf("%d", &m);

    printf("Introduceti numarul de coloane: ");
    scanf("%d", &n);

    printf("Introduceti elementele matricei:\n");

    for (i = 1; i <= m; i++) {
        for (j = 1; j <= n; j++) {
            scanf("%d", &mat[i][j]);
        }
    }

    for (i = 0; i <= m; i++) {
        mat[i][0] = -1;
        mat[i][n + 1] = -1;
    }

    for (i = 0; i <= n + 1; i++) {
        mat[0][i] = -1;
        mat[m + 1][i] = -1;
    }

      for (i = 1; i <= m; i++) {
        for (j = 1; j <= n; j++) {
            if (sqrt(mat[i][j]) * sqrt(mat[i][j]) == mat[i][j]) {

                mat[i - 1][j] = -1;
                mat[i][j - 1] = -1;
                mat[i + 1][j] = -1;
                mat[i][j + 1] = -1;
                mat[i + 1][j - 1] = -1;
                mat[i - 1][j + 1] = -1;
                mat[i - 1][j - 1] = -1;
                mat[i + 1][j + 1] = -1;

            }
        }
    }
    
    printf("Matricea noua generata este:\n");

    for (i = 1; i <= m; i++) {
        for (j = 1; j <= n; j++) {
            printf("%d ", mat[i][j]);
        }
        printf("\n");
    }

}

void problema3() {

    unsigned int x, cifmin = 10, xc = 0, ogl = 0, p = 1, xcpy;
    bool ok = false;

    printf("Introduceti numarul x: ");
    scanf("%u", &x);

    if (x < 100) {
        printf("Numarul trebuie sa fie format din 3 sau mai multe cifre.\n");
        return 0;
    }

    // imi creez copiile

    xc = x;
    xcpy = x;

    // aflu cifra minima din numarul x

    while (xc) {

        if (xc % 10 < cifmin) {
            cifmin = xc % 10;
        }

        xc /= 10;

    }

    xc = 0;

    // prelucrez numarul x, eliminand prima cea mai mica cifra de la dreapta la stanga

    while (x) {

        if (x % 10 == cifmin && ok == false) {
            ok = true;
        }
        else if (x % 10 != cifmin || (x % 10 == cifmin && ok == true)) {
            xc = (x % 10) * p + xc;
            p *= 10;
        }

        x /= 10;

    }

    // prelucrez numarul xcpy, eliminand prima cea mai mica cifra de la stanga la dreapta

    p = 1; ok = false; x = 0; ogl = 0;
   
    // facem oglinditul numarului xcpy

    while (xcpy) {
        ogl = ogl * 10 + xcpy % 10;
        xcpy /= 10;
    }
    
    // eliminam prima cea mai mica cifra de la dreapta la stanga (dupa inversare) a variabilei ogl
    
    while (ogl) {

        if (ogl % 10 == cifmin && ok == false) {
            ok = true;
        }
        else if (ogl % 10 != cifmin || (ogl % 10 == cifmin && ok == true)) {
            x = (ogl % 10) * p + x;
            p *= 10;
        }

        ogl /= 10;

    }

    ogl = 0;

    // readucem numarul la forma initiala

    while (x) {

        ogl = ogl * 10 + x % 10;
        x /= 10;

    }

    // comparam numerele xc si ogl pentru a vedea care e mai mare

    printf("Numarul prelucrat este: ");
   

   if (xc > ogl) {
        printf("%u", xc);
    }
    else {
        printf("%u", ogl);
    }
    
}

void problema4() {

    char s[SIZE];
    int index, lungime;
    int numar = 0, cont = 0;

    printf("Introduceti sirul de caractere: ");
    scanf("%s", s);

    lungime = strlen(s);

    if (s[0] == '0') {
        printf("Sirul de caractere citit este eronat.\n");
        return 0;
    }

    for (index = 0; index < lungime; index++) {
        if (strchr("0123456789ABCDEF", s[index]) == 0) {
            printf("Sirul de caractere citit este eronat.\n");
            return 0;
        }
    }
    
  
    for (index = lungime - 1; index >= 0; index--) {
        if (strchr("0123456789", s[index])) {
            numar = numar + (s[index] - '0') * pow(16, cont);
            cont++;
        }
        else {

            if (s[index] == 'A') {
                numar = numar + 10 * pow(16, cont);
                cont++;
            }

            if (s[index] == 'B') {
                numar = numar + 11 * pow(16, cont);
                cont++;
            }

            if (s[index] == 'C') {
                numar = numar + 12 * pow(16, cont);
                cont++;
            }

            if (s[index] == 'D') {
                numar = numar + 13 * pow(16, cont);
                cont++;
            }

            if (s[index] == 'E') {
                numar = numar + 14 * pow(16, cont);
                cont++;
            }

            if (s[index] == 'F') {
                numar = numar + 15 * pow(16, cont);
                cont++;
            }
        }
    }
    
    
    printf("Numarul rezultat din sirul de caractere este: %d\n", numar);

}

void problema5() {

    int x, n;
    int v_x[SIZE_V] = { 0 };
    int index;
    int xcpy, cifx = 0;
    int val = 0;
    int vect[SIZE_V] = { 0 };


    printf("Introduceti numarul x: ");
    scanf("%d", &x);

    printf("Introduceti numarul n: ");
    scanf("%d", &n);

    if (x < n) {

        x = x ^ n;
        n = n ^ x;
        x = x ^ n;
     
    }

    xcpy = x, n--;
  
    while (xcpy) {
        cifx++;
        xcpy /= 10;
    }

    xcpy = x;

    for (index = 0; index < cifx; index++) {
        v_x[index] = xcpy % 10;
        vect[index] = xcpy % 10;
        xcpy /= 10;
    }
    
   
    while (n != 0) {

     adunare_numere(v_x, vect, &cifx);
     n--;

    }
    
      for (index = cifx - 1; index >= 0; index--) {
        val = val * 10 + v_x[index];
    }
    
    printf("Rezultatul inmultirii dintre x si n este: %d\n", val);
   
}

void problema5_alta_metoda(){

    int x, n;
    int rezultat = 0;
   

    printf("Introduceti numarul x: ");
    scanf("%d", &x);

    printf("Introduceti numarul n: ");
    scanf("%d", &n);
    
    int val_ad = x;

    while (n > 0) {
        if (n & 1) {
            rezultat += val_ad;
        }

        n = n >> 1;
        val_ad = val_ad << 1;
    }

    printf("Inmultirea celor doua numere este: %d\n", rezultat);

}

void problema6() {

    char ch = 'M';
    float x = 5.12;
    short v[5] = {0, 1, 2, 3, 4};
    int size;

    unsigned char* start = (unsigned char*)&ch;
    unsigned char* end = (unsigned char*)&(size) + sizeof(size);

    // size ul poate sa difere in fct de arhitectura sistemului de calcul / compilator

    if (end > start) {
        size = end - start;
    }
    else {
        size = start - end;
    }
   
    printf("Adresele variabilelor locale:\n\n");
    printf("Adresa variabilei ch: 0x%X\n", &ch);
    printf("Adresa variabilei x: 0x%X\n", &x);
    printf("Adresa vectorului v: 0x%X\n", &v);
    printf("Adresa variabilei size: 0x%X\n", &size);
    printf("Adresa pointerului start: 0x%X\n", (unsigned char*)&start);
    printf("Adresa pointerului end: 0x%X\n\n", (unsigned char*)&end);

    printf("Continutul stivei (stackframe): \n\n");

    afisare_stackframe(start, size);

}

void problema6_alta_metoda() {

    short v[5] = {1, 2, 3, 4, 5};
    float x = 5.3;
    char ch = 'M';
    unsigned char* p = (unsigned char*)&ch;

    p -= 16;

    printf("Continutul stivei este:\n");

    while (p < &v[5]) {

        printf("%02x ", *p);
        p++;

    }

}

int main() {
  

    problema1();
    problema2();
    problema3();
    problema4();
    problema5();
    problema5_alta_metoda();
    problema6();
    problema6_alta_metoda();


    return 0;
}
