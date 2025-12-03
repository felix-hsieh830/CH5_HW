#include <stdio.h>
#include <stdlib.h>

int recursiveMaximum(const int array[], int size);

#define SIZE 10

int main(void) {
    int testArray[SIZE] = {12, 5, 45, 1, 9, 36, 18, 22, 50, 8};
    int max_value;

    printf("原始陣列: [");
    for (int i = 0; i < SIZE; i++) 
    {
        printf("%d%s", testArray[i], (i < SIZE - 1 ? ", " : ""));
    }
    printf("]\n");
    max_value = recursiveMaximum(testArray, SIZE);
    printf("陣列中的最大值是: %d\n", max_value);
    return 0;
}

int recursiveMaximum(const int array[], int size) {

    if (size == 1) 
    {
        return array[0];
    } 
    else 
    {
        int subArrayMax = recursiveMaximum(array, size - 1);
        int lastElement = array[size - 1];
        return (subArrayMax > lastElement) ? subArrayMax : lastElement;
    }
}