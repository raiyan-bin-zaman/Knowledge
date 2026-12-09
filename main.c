/* Lab 17 - Strings. Compile: gcc -Wall -Wextra -o main main.c */
#include <stdio.h>
#include <string.h>

/* Student ID: N = digits 4 to 7. Replace with your own ID. */
#define ID_LEN 10
#define ID_SIZE (ID_LEN + 1)
#define STUDENT_ID "2411234567"

#define NAME_LEN 40
#define NAME_SIZE (NAME_LEN + 1)

#define TEXT_LEN 26
#define TEXT_SIZE (TEXT_LEN + 1)
#define TEXT_VALUE "Programming Language I Lab"

#define SMALL_LEN 9
#define SMALL_SIZE (SMALL_LEN + 1)
#define BIG_LEN 40
#define BIG_SIZE (BIG_LEN + 1)

#define JOIN_BIG_LEN 39
#define JOIN_BIG_SIZE (JOIN_BIG_LEN + 1)
#define JOIN_SMALL_LEN 11
#define JOIN_SMALL_SIZE (JOIN_SMALL_LEN + 1)
#define JOIN_FIRST "Adams"
#define JOIN_ADD ", John Quincy"

#define LINE_LEN 100
#define LINE_SIZE (LINE_LEN + 1)
#define WORD_MAX 20
#define WORD_LEN 20
#define WORD_SIZE (WORD_LEN + 1)

/* Reads one line with fgets, cuts off the newline, discards any overflow. */
static int read_line(char buf[], int size)
{
    int i;
    int c;
    int found = 0;

    if (fgets(buf, size, stdin) == NULL) {
        buf[0] = '\0';
        return 0;
    }
    for (i = 0; buf[i] != '\0'; i++) {
        if (buf[i] == '\n') {
            buf[i] = '\0';
            found = 1;
            break;
        }
    }
    if (!found) {
        while ((c = getchar()) != '\n' && c != EOF) {
        }
    }
    return 1;
}

static void flush_line(void)
{
    int c;

    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

//M17.1
void safe_copy(char dest[], const char source[], int dest_size)
{
    if (dest_size <= 0) {
        return;
    }
    strncpy(dest, source, dest_size - 1);
    dest[dest_size - 1] = '\0';
}

static void m17_1(const char text[])
{
    char small[SMALL_SIZE];
    char big[BIG_SIZE];

    safe_copy(small, text, SMALL_SIZE);
    printf("dest of %d bytes: [%s] strlen=%zu\n", SMALL_SIZE, small, strlen(small));
    safe_copy(big, text, BIG_SIZE);
    printf("dest of %d bytes: [%s] strlen=%zu\n", BIG_SIZE, big, strlen(big));
}

//M17.2
static void show_piece(const char text[], int start, int length)
{
    char piece[TEXT_SIZE];
    int len = (int)strlen(text);

    if (start < 0 || length < 0 || start > len || length > len - start) {
        printf("refused: start %d, length %d runs outside the text (length %d)\n",
               start, length, len);
        return;
    }
    strncpy(piece, &text[start], length);
    piece[length] = '\0';
    printf("start %d, length %d: [%s]\n", start, length, piece);
}

static void m17_2(const char text[], int N)
{
    int k = N % (int)strlen(text);
    int start;
    int length;

    printf("N = %d, strlen = %zu, k = %d\n", N, strlen(text), k);
    show_piece(text, k, 4);
    printf("Enter start position and length: ");
    if (scanf("%d %d", &start, &length) == 2) {
        show_piece(text, start, length);
    } else {
        printf("refused: two whole numbers are needed\n");
    }
    flush_line();
}

//M17.3
static void join_demo(char dest[], int dest_size)
{
    size_t needed = strlen(JOIN_FIRST) + strlen(JOIN_ADD) + 1;

    safe_copy(dest, JOIN_FIRST, dest_size);
    if (needed > (size_t)dest_size) {
        printf("refused: needs %zu bytes, destination has %d; still [%s]\n",
               needed, dest_size, dest);
    } else {
        strcat(dest, JOIN_ADD);
        printf("joined: [%s] (needs %zu bytes, destination has %d)\n",
               dest, needed, dest_size);
    }
}

static void m17_3(void)
{
    char big[JOIN_BIG_SIZE];
    char small[JOIN_SMALL_SIZE];

    join_demo(big, JOIN_BIG_SIZE);
    join_demo(small, JOIN_SMALL_SIZE);
}

//E17.1 and E17.2
static void e17(int N)
{
    char name[NAME_SIZE];
    int i;

    //E17.1
    printf("Student %d\n", N);
    printf("Enter full name: ");
    read_line(name, NAME_SIZE);
    printf("[%s] [%-20s] [%20s] strlen=%zu sizeof=%zu\n",
           name, name, name, strlen(name), sizeof name);

    //E17.2
    for (i = 0; name[i] != '\0'; i++) {
        if (name[i] != ' ' && (i == 0 || name[i - 1] == ' ')) {
            printf("%c. ", name[i]);
        }
    }
    printf("\n");
}

//C17.1
static void c17_1(void)
{
    char line[LINE_SIZE];
    char word[WORD_MAX][WORD_SIZE];
    char temp[WORD_SIZE];
    char *token;
    int count = 0;
    int longest = 0;
    int i;
    int j;

    printf("Enter a line of words: ");
    read_line(line, LINE_SIZE);

    token = strtok(line, " \t");
    while (token != NULL && count < WORD_MAX) {
        strncpy(word[count], token, WORD_LEN);
        word[count][WORD_LEN] = '\0';
        count++;
        token = strtok(NULL, " \t");
    }
    if (count == 0) {
        printf("no words\n");
        return;
    }

    for (i = 0; i < count; i++) {
        printf("%s %zu\n", word[i], strlen(word[i]));
        if (strlen(word[i]) > strlen(word[longest])) {
            longest = i;
        }
    }
    printf("longest: %s\n", word[longest]);

    for (i = 0; i < count - 1; i++) {
        for (j = i + 1; j < count; j++) {
            if (strcmp(word[i], word[j]) > 0) {
                strcpy(temp, word[i]);
                strcpy(word[i], word[j]);
                strcpy(word[j], temp);
            }
        }
    }
    printf("sorted:");
    for (i = 0; i < count; i++) {
        printf(" %s", word[i]);
    }
    printf("\n");
}

//C17.2
static void c17_2(void)
{
    char line[LINE_SIZE];
    const char *command;
    int k;

    for (;;) {
        printf("> ");
        if (!read_line(line, LINE_SIZE)) {
            break;
        }
        if (strncmp(line, "quit", 4) == 0 && line[4] == '\0') {
            break;
        }
        command = NULL;
        k = 0;
        if (strncmp(line, "add ", 4) == 0) {
            command = "add";
            k = 4;
        } else if (strncmp(line, "del ", 4) == 0) {
            command = "del";
            k = 4;
        } else if (strncmp(line, "find", 4) == 0 && line[4] == ' ') {
            command = "find";
            k = 5;
        }
        if (command == NULL) {
            printf("unknown command\n");
        } else {
            while (line[k] == ' ') {
                k++;
            }
            printf("command: %s\n", command);
            printf("argument: [%s]\n", &line[k]);
        }
    }
}

int main(void)
{
    char id[ID_SIZE] = STUDENT_ID;
    char text[TEXT_SIZE] = TEXT_VALUE;
    int N = 0;
    int i;

    for (i = 3; i <= 6; i++) {
        N = N * 10 + (id[i] - '0');
    }

    e17(N);
    printf("\n//M17.1\n");
    m17_1(text);
    printf("\n//M17.2\n");
    m17_2(text, N);
    printf("\n//M17.3\n");
    m17_3();
    printf("\n//C17.1\n");
    c17_1();
    printf("\n//C17.2\n");
    c17_2();
    return 0;
}
