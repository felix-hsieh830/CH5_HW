#include <stdio.h>
#include <stdlib.h>
int binarySearch(const int b[], int low, int high, int key);

void printHeader(void);
void printRow(const int b[], int low, int mid, int high);

#define SIZE 15

int main(void) {
    int a[SIZE] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14};
    int key; 
    int result; 

    printf("Enter a number between 0 and 14: ");
    scanf("%d", &key);

    printHeader();

    result = binarySearch(a, 0, SIZE - 1, key);

    if (result != -1) {
        printf("\nFound key %d at subscript %d\n", key, result);
    } else {
        printf("\nKey %d not found\n", key);
    }

    return 0;
}

int binarySearch(const int b[], int low, int high, int key) {

    if (low > high) {
        return -1;
    }

    int mid = (low + high) / 2;

    printRow(b, low, mid, high);
    if (key == b[mid]) {
        return mid;
    } else if (key < b[mid]) {
        return binarySearch(b, low, mid - 1, key);
    } else {
        return binarySearch(b, mid + 1, high, key);
    }
}

void printHeader(void) {
    printf("\nSubscripts:\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%3d ", i);
    }
    printf("\n");
    for (int i = 0; i < SIZE; i++) {
        printf("----");
    }
    printf("\nValues:\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%3d ", i);
    }
    printf("\n");
    for (int i = 0; i < SIZE; i++) {
        printf("----");
    }
    printf("\n");
}

void printRow(const int b[], int low, int mid, int high) {
    for (int i = 0; i < SIZE; i++) {
        if (i < low || i > high) {
            printf("    ");
        } else if (i == mid) {
            printf("%3d*", b[i]);
        } else {
            printf("%3d ", b[i]);
        }
    }
    printf("\n");
}