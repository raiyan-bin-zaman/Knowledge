//M17.2
#include <stdio.h>
#include <string.h>

#define TEXT_LEN 26
#define TEXT_SIZE (TEXT_LEN + 1)

int main(void)
{
    char text[TEXT_SIZE] = "Programming Language I Lab";
    char piece[TEXT_SIZE];
    int N = 1234;                      /* digits 4 to 7 of your ID */
    int len = (int)strlen(text);
    int k = N % len;
    int start;
    int length;

    if (k + 4 <= len) {
        strncpy(piece, &text[k], 4);
        piece[4] = '\0';
        printf("k = %d: %s\n", k, piece);
    } else {
        printf("k = %d: four characters would run past the end\n", k);
    }

    printf("Enter start and length: ");
    if (scanf("%d %d", &start, &length) != 2) {
        printf("Invalid input\n");
        return 0;
    }
    if (start < 0 || length < 0 || start > len || length > len - start) {
        printf("Refused: runs past the end (text length is %d)\n", len);
    } else {
        strncpy(piece, &text[start], length);
        piece[length] = '\0';
        printf("%s\n", piece);
    }
    return 0;
}
