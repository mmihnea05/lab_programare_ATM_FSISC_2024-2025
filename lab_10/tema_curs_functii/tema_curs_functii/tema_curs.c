#define _CRT_SECURE_NO_WARNINGS

#include<stdio.h>
#include<math.h>

int factorial(int n) {

    if (n > 0) {
        return n * factorial(n - 1);
    }
    else {
        return 1;
    }

}

int gauss(int n) {
    if (n > 0) {
        return n + gauss(n - 1);
    }
    else {
        return 0;
    }
}

int puterea_2(int n) {
    if (n > 0) {
        return pow(n, 2) + puterea_2(n - 1);
    }
    else {
        return 0;
    }
}

int puterea_k(int n, int k) {
    if (n > 0) {
        return pow(n, k) + puterea_k(n - 1, k);
    }
    else {
        return 0;
    }
}

int puterea_n(int n) {
    if (n > 0) {
        return pow(n, n) + puterea_n(n - 1);
    }
    else {
        return 0;
    }
}

int ex6(int x, int k) {
    if (k > 0) {
        return x * ex6(x, k - 1);
    }
    else {
        return 1;
    }
}

int ex7(int x, int k) {
    if (k % 2 == 0) {
        return pow(x, k / 2) * pow(x, k / 2);
    }
    else {
        return x * ex7(x, k - 1);
    }
}

int cmmdc(int a, int b) {
    if (a % b) {
        return cmmdc(b, a % b);
    }
    else {
        return b;
    }
}

void nr_binar_iterativ(int nr) {
    while (nr) {
        printf("%d", nr % 2);
        nr /= 2;
    }
}

void nr_binar(int nr) {

    if (nr > 1) {
        nr_binar(nr / 2);
    }

    printf("%d", nr % 2);
}

int ex10(int *v, int val, int n) {

    if (v[n - 1] == val) {
        return n - 1;
    }
  
    if (n == 0) {
        return -1;
    }

    ex10(v, val, --n);


}

int main() {
    
       int n;

       printf("Introduceti numarul n: ");
       scanf("%d", &n);


       printf("Factorialul numarului n este: %d\n", factorial(n));

       printf("Introduceti numarul n: ");
       scanf("%d", &n);

       printf("Suma termenilor pana la n (inclusiv) este: %d\n", gauss(n));

       printf("Introduceti numarul n: ");
       scanf("%d", &n);

       printf("Suma fiecarui termen la patrat pana la n (inclusiv) este: %d\n", puterea_2(n));

       printf("Introduceti numarul n: ");
       scanf("%d", &n);

       int k;

       printf("Introduceti numarul k: ");
       scanf("%d", &k);

       printf("Suma fiecarui termen la puterea k pana la n (inclusiv) este: %d\n", puterea_k(n, k));


       printf("Introduceti numarul n: ");
       scanf("%d", &n);

       printf("Suma fiecarui termen la puterea n pana la n (inclusiv) este: %d\n", puterea_n(n));

       int x;

       printf("Introduceti numarul x: ");
       scanf("%d", &x);

       printf("Introduceti numarul k: ");
       scanf("%d", &k);

       printf("Rezultatul exercitiului 6 este: %d\n", ex6(x, k));

       printf("Introduceti numarul x: ");
       scanf("%d", &x);

       printf("Introduceti numarul k: ");
       scanf("%d", &k);

       printf("Rezultatul exercitiului 7 este: %d\n", ex7(x, k));

       int a, b;

       printf("Introduceti numarul a: ");
       scanf("%d", &a);

       printf("Introduceti numarul b: ");
       scanf("%d", &b);

       printf("cmmdc dintre a si b este: %d\n", cmmdc(a, b));
       

    int nr;

    printf("Introduceti valoarea lui nr: ");
    scanf("%d", &nr);

    printf("Numarul intreg afisat in binar este: ");
    nr_binar_iterativ(nr);
    printf("\n");

    printf("Numarul intreg afisat in binar este: ");
    nr_binar(nr / 2);
    printf("\n");

    int v[5] = { 0, 1, 2, 3 ,4 };
    int val;

    printf("Introduceti valoarea: ");
    scanf("%d", &val);

    printf("Rezultatul cautarii este: %d", ex10(v, val, 5));
    
    return 0;
}

