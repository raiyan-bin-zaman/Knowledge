//M17.1
#include <stdio.h>
#include <string.h>

#define SMALL_LEN 9
#define SMALL_SIZE (SMALL_LEN + 1)     /* 10 */
#define BIG_LEN 40
#define BIG_SIZE (BIG_LEN + 1)

void safe_copy(char dest[], const char source[], int dest_size)
{
    strncpy(dest, source, dest_size - 1);
    dest[dest_size - 1] = '\0';
}

int main(void)
{
    char small[SMALL_SIZE];
    char big[BIG_SIZE];

    safe_copy(small, "Programming Language I Lab", SMALL_SIZE);
    printf("%s (strlen %zu)\n", small, strlen(small));

    safe_copy(big, "Programming Language I Lab", BIG_SIZE);
    printf("%s (strlen %zu)\n", big, strlen(big));
    return 0;
}
