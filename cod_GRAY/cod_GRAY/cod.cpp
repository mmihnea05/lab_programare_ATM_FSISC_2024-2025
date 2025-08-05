#define _CRT_SECURE_NO_WARNINGS

#include<stdio.h>

unsigned int binaryToGray(unsigned int x) {
    return x ^ (x >> 1);
}

unsigned int grayToBinary(unsigned int gray) {

    unsigned int binary = gray;
    while (gray >>= 1) {
        binary = binary ^ gray;
    }

    return binary;
}

int main() {

    unsigned int x = 6;
    unsigned int gray = binaryToGray(x);
    printf("Numar transformat: %u\n", gray);
    gray = grayToBinary(gray);
    printf("Numar initital: %u", gray);

    return 0;
}