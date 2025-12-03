#include <stdio.h>
#include <string.h>

#define MAX_LENGTH 100

void stringReverse(const char *s);

int main(void) {
    char inputString[MAX_LENGTH];

    printf("請輸入一個您想反向列印的字串 (最多 %d 個字元):\n", MAX_LENGTH - 1);
    if (fgets(inputString, MAX_LENGTH, stdin) == NULL) {
        printf("輸入錯誤。\n");
        return 1; 
    }
    inputString[strcspn(inputString, "\n")] = '\0';

    printf("\n原始字串: %s\n", inputString);
    printf("反向列印結果: ");
    
    stringReverse(inputString);
    printf("\n");

    return 0;
}

void stringReverse(const char *s) {
    if (*s == '\0') {
        return;
    } else {
        stringReverse(s + 1);
        putchar(*s); 
    }
}