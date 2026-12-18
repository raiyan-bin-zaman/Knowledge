/*
 * CSE 115L - Lab 19 : Structures
 * Covers E19.1, E19.2, M19.1, M19.2, M19.3, C19.1, C19.2
 *
 * Normal build :  gcc -Wall lab19_full.c -o lab19 -lm
 * C19.1 part 2 :  gcc -Wall -DSINGLE_NAME lab19_full.c -o lab19_name
 *                 (this build changes first/last into name[24])
 */

#include <stdio.h>
#include <string.h>
#include <math.h>

#define N_CLASS 5

#ifndef SINGLE_NAME

typedef struct { char first[12]; char last[12];
                 int id; double cgpa; } student_t;

/* print one record as a table row */
void print_row(const student_t *s)
{
    printf("%-12s %-12s %8d %6.2f\n", s->first, s->last, s->id, s->cgpa);
}

void print_table(const student_t list[], int n)
{
    int i;
    printf("%-12s %-12s %8s %6s\n", "First", "Last", "ID", "CGPA");
    for (i = 0; i < n; i++)
        print_row(&list[i]);
}

/* E19.2 : read one student from the keyboard */
void read_student(student_t *s)
{
    printf("First name : ");
    scanf("%11s", s->first);
    printf("Last name  : ");
    scanf("%11s", s->last);
    printf("ID         : ");
    scanf("%d", &s->id);
    printf("CGPA       : ");
    scanf("%lf", &s->cgpa);
}

double total_cgpa(const student_t list[], int n)
{
    double sum = 0;
    int i;
    for (i = 0; i < n; i++)
        sum += list[i].cgpa;
    return sum;
}

int count_above(const student_t list[], int n, double avg)
{
    int i, count = 0;
    for (i = 0; i < n; i++)
        if (list[i].cgpa > avg)
            count++;
    return count;
}

/* returns the subscript of the top student, not the record */
int top_student(const student_t list[], int n)
{
    int i, best = 0;
    for (i = 1; i < n; i++)
        if (list[i].cgpa > list[best].cgpa)
            best = i;
    return best;
}

/* M19.2 : selection sort, highest CGPA first, whole records moved */
void sort_by_cgpa(student_t list[], int n)
{
    int i, j, big;
    student_t temp;

    for (i = 0; i < n - 1; i++) {
        big = i;
        for (j = i + 1; j < n; j++)
            if (list[j].cgpa > list[big].cgpa)
                big = j;
        if (big != i) {
            temp = list[i];
            list[i] = list[big];
            list[big] = temp;
        }
    }
}

/* M19.3 : by copy (the original stays the same) */
void add_by_copy(student_t s)
{
    s.cgpa += 0.10;
}

/* M19.3 : by pointer (the original really changes) */
void add_by_pointer(student_t *s)
{
    s->cgpa += 0.10;
}

/* C19.1 : write the records, one per line */
int save_to_file(const student_t list[], int n, const char *path)
{
    FILE *fp = fopen(path, "w");
    int i;

    if (fp == NULL)
        return -1;
    for (i = 0; i < n; i++)
        fprintf(fp, "%s %s %d %.2f\n",
                list[i].first, list[i].last, list[i].id, list[i].cgpa);
    fclose(fp);
    return 0;
}

/* C19.1 : read them back, returns how many records were read */
int load_from_file(student_t list[], int n, const char *path)
{
    FILE *fp = fopen(path, "r");
    int i = 0;

    if (fp == NULL)
        return -1;
    while (i < n &&
           fscanf(fp, "%11s %11s %d %lf",
                  list[i].first, list[i].last, &list[i].id, &list[i].cgpa) == 4)
        i++;
    fclose(fp);
    return i;
}

/* compare two records member by member (no == between records) */
int same_record(const student_t *a, const student_t *b)
{
    return strcmp(a->first, b->first) == 0
        && strcmp(a->last, b->last) == 0
        && a->id == b->id
        && fabs(a->cgpa - b->cgpa) < 0.001;
}

/* C19.2 : returns the address of the matching record inside the
   caller's array, or NULL if there is no such ID */
student_t *find_by_id(student_t list[], int n, int id)
{
    int i;
    for (i = 0; i < n; i++)
        if (list[i].id == id)
            return &list[i];
    return NULL;
}

int main(void)
{
    student_t class_list[N_CLASS] = {
        {"Liam",   "Smith",  2511001, 3.45},
        {"Emma",   "Brown",  2511002, 3.90},
        {"Olivia", "Davis",  2511003, 3.70},
        {"Noah",   "Wilson", 2511004, 2.95},
        {"Ava",    "Miller", 2511005, 3.20}
    };
    student_t loaded[N_CLASS];
    student_t sixth;
    student_t liam = {"Liam", "Smith", 2511001, 3.45};
    student_t *found;
    double total, average;
    int i, top, matched, got, search_id;

    /* ---------- E19.1 ---------- */
    printf("=== E19.1 The record and its size ===\n");
    print_table(class_list, N_CLASS);
    printf("sizeof(student_t)       = %zu\n", sizeof(student_t));
    printf("sum of the four members = %zu\n",
           sizeof(class_list[0].first) + sizeof(class_list[0].last) +
           sizeof(class_list[0].id) + sizeof(class_list[0].cgpa));
    printf("Why different: the compiler adds 4 bytes of padding so the "
           "double starts on an 8-byte boundary.\n\n");

    /* ---------- E19.2 ---------- */
    printf("=== E19.2 Sixth student from keyboard (use your own N as ID) ===\n");
    read_student(&sixth);
    printf("You entered:\n");
    print_table(&sixth, 1);
    printf("\n");

    /* ---------- M19.1 ---------- */
    printf("=== M19.1 What the class adds up to ===\n");
    total   = total_cgpa(class_list, N_CLASS);
    average = total / N_CLASS;
    top     = top_student(class_list, N_CLASS);
    printf("Total CGPA   : %.2f\n", total);
    printf("Average CGPA : %.2f\n", average);
    printf("Above average: %d\n", count_above(class_list, N_CLASS, average));
    printf("Top student  : %s %s %.2f\n", class_list[top].first,
           class_list[top].last, class_list[top].cgpa);
    printf("\n");

    /* ---------- M19.2 ---------- */
    printf("=== M19.2 Sort, whole records ===\n");
    printf("Before:\n");
    print_table(class_list, N_CLASS);
    sort_by_cgpa(class_list, N_CLASS);
    printf("After (highest first):\n");
    print_table(class_list, N_CLASS);
    printf("\n");

    /* ---------- M19.3 ---------- */
    printf("=== M19.3 A copy changes nothing ===\n");
    printf("Liam at start    : %.2f\n", liam.cgpa);
    add_by_copy(liam);
    printf("After by copy    : %.2f\n", liam.cgpa);
    add_by_pointer(&liam);
    printf("After by pointer : %.2f\n\n", liam.cgpa);

    /* ---------- C19.1 ---------- */
    printf("=== C19.1 Out to a file and back ===\n");
    if (save_to_file(class_list, N_CLASS, "class.txt") != 0) {
        printf("Could not write class.txt\n");
        return 1;
    }
    got = load_from_file(loaded, N_CLASS, "class.txt");
    if (got < 0) {
        printf("Could not open class.txt\n");
        return 1;
    }
    matched = 0;
    for (i = 0; i < got; i++)
        if (same_record(&class_list[i], &loaded[i]))
            matched++;
    printf("Records read back: %d, matching: %d out of %d\n",
           got, matched, N_CLASS);
    printf("(For the name[24] part, build again with -DSINGLE_NAME)\n\n");

    /* ---------- C19.2 ---------- */
    printf("=== C19.2 Find one, change one ===\n");
    printf("Enter an ID to search: ");
    scanf("%d", &search_id);
    found = find_by_id(class_list, N_CLASS, search_id);
    if (found == NULL) {
        printf("No student with ID %d.\n", search_id);
    } else {
        printf("Found, before: %s %s %.2f\n",
               found->first, found->last, found->cgpa);
        found->cgpa += 0.05;
        printf("After change : %s %s %.2f\n",
               found->first, found->last, found->cgpa);
    }
    printf("\nThe list afterwards:\n");
    print_table(class_list, N_CLASS);

    /* Why the pointer is safe: it points into class_list, which belongs
       to main and is still alive after find_by_id returns. In Lab 18 the
       pointer pointed at a local array inside the function; that array
       was destroyed when the function ended (dangling pointer). */
    return 0;
}

#else

/* C19.1 part 2 : first + last replaced by one name[24] */
typedef struct { char name[24]; int id; double cgpa; } student_t;

int main(void)
{
    student_t out = {"Liam Smith", 2511001, 3.45};
    student_t in;
    FILE *fp;
    int got;

    fp = fopen("name.txt", "w");
    if (fp == NULL) { printf("cannot write name.txt\n"); return 1; }
    fprintf(fp, "%s %d %.2f\n", out.name, out.id, out.cgpa);
    fclose(fp);

    memset(&in, 0, sizeof(in));
    fp = fopen("name.txt", "r");
    if (fp == NULL) { printf("cannot read name.txt\n"); return 1; }
    got = fscanf(fp, "%23s %d %lf", in.name, &in.id, &in.cgpa);
    fclose(fp);
    printf("Attempt 1 (%%s): fscanf returned %d (wanted 3)\n", got);
    printf("  name=\"%s\" id=%d cgpa=%.2f\n", in.name, in.id, in.cgpa);
    printf("  %%s stops at the space, so \"Smith\" gets read as the ID and fails.\n\n");

    fp = fopen("name.txt", "w");
    fprintf(fp, "%s,%d,%.2f\n", out.name, out.id, out.cgpa);
    fclose(fp);

    memset(&in, 0, sizeof(in));
    fp = fopen("name.txt", "r");
    got = fscanf(fp, "%23[^,],%d,%lf", in.name, &in.id, &in.cgpa);
    fclose(fp);
    printf("Attempt 2 (%%[^,]): fscanf returned %d\n", got);
    printf("  name=\"%s\" id=%d cgpa=%.2f\n", in.name, in.id, in.cgpa);

    return 0;
}
#endif
