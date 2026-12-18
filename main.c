/* CSE 115L - Lab 19 solutions
 * Compile: gcc -Wall -o lab19 lab19.c
 * Change MY_ID to your own N (digits 4 to 7 of your ID).
 */
#include <stdio.h>
#include <string.h>

#define MY_ID 1234567   /* <-- put YOUR OWN N here */
#define COUNT 5

typedef struct { char first[12]; char last[12];
                 int id; double cgpa; } student_t;

/* ---------- helpers ---------- */
static void print_table(const student_t list[], int n)
{
    printf("%-12s %-12s %8s %6s\n", "First", "Last", "ID", "CGPA");
    for (int i = 0; i < n; i++)
        printf("%-12s %-12s %8d %6.2f\n",
               list[i].first, list[i].last, list[i].id, list[i].cgpa);
}

/* M19.1: returns a SUBSCRIPT, not a record */
static int top_student(const student_t list[], int n)
{
    int best = 0;
    for (int i = 1; i < n; i++)
        if (list[i].cgpa > list[best].cgpa)
            best = i;
    return best;
}

/* M19.2: sort highest CGPA first, moving whole records */
static void sort_desc(student_t list[], int n)
{
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - 1 - i; j++)
            if (list[j].cgpa < list[j + 1].cgpa) {
                student_t tmp = list[j];      /* whole-record swap */
                list[j] = list[j + 1];
                list[j + 1] = tmp;
            }
}

/* M19.3: by copy - changes only the local copy */
static void bump_copy(student_t s) { s.cgpa += 0.10; }

/* M19.3: by pointer - changes the caller's record */
static void bump_ptr(student_t *s) { s->cgpa += 0.10; }

/* C19.2: address of the matching element INSIDE the caller's array */
static student_t *find_by_id(student_t list[], int n, int id)
{
    for (int i = 0; i < n; i++)
        if (list[i].id == id)
            return &list[i];
    return NULL;
}

/* C19.1: second record type with one name field */
typedef struct { char name[24]; int id; double cgpa; } student2_t;

int main(void)
{
    student_t class_list[COUNT] = {
        { "Liam",   "Smith",  2511001, 3.45 },
        { "Emma",   "Brown",  2511002, 3.90 },
        { "Olivia", "Davis",  2511003, 3.70 },
        { "Noah",   "Wilson", 2511004, 2.95 },
        { "Ava",    "Miller", 2511005, 3.20 }
    };

    /* ===== E19.1 ===== */
    printf("=== E19.1 ===\n");
    print_table(class_list, COUNT);
    printf("sizeof(student_t)      = %zu\n", sizeof(student_t));
    printf("sum of member sizes    = %zu\n",
           sizeof class_list[0].first + sizeof class_list[0].last +
           sizeof class_list[0].id    + sizeof class_list[0].cgpa);
    printf("Why differ: the compiler adds 4 padding bytes after id so the\n"
           "double cgpa starts on an 8-byte boundary.\n\n");

    /* ===== E19.2 ===== */
    printf("=== E19.2 ===\n");
    student_t sixth;
    printf("First name: ");  scanf("%11s", sixth.first);
    printf("Last name: ");   scanf("%11s", sixth.last);
    sixth.id = MY_ID;        /* your own N as the ID */
    printf("CGPA: ");        scanf("%lf", &sixth.cgpa);
    printf("You entered: %s %s %d %.2f\n\n",
           sixth.first, sixth.last, sixth.id, sixth.cgpa);

    /* ===== M19.1 ===== */
    printf("=== M19.1 ===\n");
    double total = 0.0;
    for (int i = 0; i < COUNT; i++) total += class_list[i].cgpa;
    double avg = total / COUNT;
    int above = 0;
    for (int i = 0; i < COUNT; i++)
        if (class_list[i].cgpa > avg) above++;
    int t = top_student(class_list, COUNT);
    printf("Total %.2f, average %.2f, above average %d\n", total, avg, above);
    printf("Top: %s %s %.2f\n\n",
           class_list[t].first, class_list[t].last, class_list[t].cgpa);

    /* ===== M19.2 ===== */
    printf("=== M19.2 ===\nBefore:\n");
    print_table(class_list, COUNT);
    sort_desc(class_list, COUNT);
    printf("After:\n");
    print_table(class_list, COUNT);
    printf("\n");

    /* ===== M19.3 ===== */
    printf("=== M19.3 ===\n");
    student_t *liam = find_by_id(class_list, COUNT, 2511001);
    bump_copy(*liam);
    printf("After by-copy:    %.2f\n", liam->cgpa);   /* 3.45 */
    bump_ptr(liam);
    printf("After by-pointer: %.2f\n\n", liam->cgpa); /* 3.55 */

    /* ===== C19.1 ===== */
    printf("=== C19.1 ===\n");
    FILE *fp = fopen("class.txt", "w");
    if (fp == NULL) { printf("cannot open class.txt\n"); return 1; }
    for (int i = 0; i < COUNT; i++)
        fprintf(fp, "%s %s %d %.2f\n", class_list[i].first,
                class_list[i].last, class_list[i].id, class_list[i].cgpa);
    fclose(fp);

    student_t back[COUNT];
    fp = fopen("class.txt", "r");
    if (fp == NULL) { printf("cannot reopen class.txt\n"); return 1; }
    for (int i = 0; i < COUNT; i++)
        if (fscanf(fp, "%11s %11s %d %lf", back[i].first, back[i].last,
                   &back[i].id, &back[i].cgpa) != 4) {
            printf("read failed on line %d\n", i + 1);
            fclose(fp);
            return 1;
        }
    fclose(fp);

    /* member-by-member comparison (never == between records) */
    int matched = 0;
    for (int i = 0; i < COUNT; i++) {
        double d = back[i].cgpa - class_list[i].cgpa;
        if (strcmp(back[i].first, class_list[i].first) == 0 &&
            strcmp(back[i].last,  class_list[i].last)  == 0 &&
            back[i].id == class_list[i].id &&
            d > -0.005 && d < 0.005)
            matched++;
    }
    printf("Round trip: %d of %d records matched\n", matched, COUNT);

    /* single name[24] version */
    student2_t two[COUNT];
    for (int i = 0; i < COUNT; i++) {
        snprintf(two[i].name, sizeof two[i].name, "%s %s",
                 class_list[i].first, class_list[i].last);
        two[i].id = class_list[i].id;
        two[i].cgpa = class_list[i].cgpa;
    }

    /* What happens if the name has a space and we read with %s: */
    char   line[] = "Liam Smith 2511001 3.45";
    char   nm[24]; int id = 0; double g = 0;
    int    got = sscanf(line, "%23s %d %lf", nm, &id, &g);
    printf("Naive %%s read: got %d of 3 items, name = \"%s\"\n", got, nm);
    printf("  -> %%s stops at the space, so only \"Liam\" lands in name;\n"
           "     %%d then tries to read \"Smith\" and fails.\n");

    /* Fix: delimiter between fields and %[^,] for the name */
    fp = fopen("class2.txt", "w");
    if (fp == NULL) { printf("cannot open class2.txt\n"); return 1; }
    for (int i = 0; i < COUNT; i++)
        fprintf(fp, "%s,%d,%.2f\n", two[i].name, two[i].id, two[i].cgpa);
    fclose(fp);

    student2_t back2[COUNT];
    fp = fopen("class2.txt", "r");
    if (fp == NULL) { printf("cannot reopen class2.txt\n"); return 1; }
    int ok = 0;
    for (int i = 0; i < COUNT; i++)
        if (fscanf(fp, " %23[^,],%d,%lf", back2[i].name,
                   &back2[i].id, &back2[i].cgpa) == 3)
            ok++;
    fclose(fp);
    printf("Comma-delimited read: %d of %d records read; first = %s\n\n",
           ok, COUNT, back2[0].name);

    /* ===== C19.2 ===== */
    printf("=== C19.2 ===\n");
    int want;
    printf("ID to find: ");
    scanf("%d", &want);
    student_t *p = find_by_id(class_list, COUNT, want);
    if (p == NULL) {
        printf("ID %d not found.\n", want);
    } else {
        p->cgpa += 0.05;
        printf("Found and changed: %s %s %d %.2f\n",
               p->first, p->last, p->id, p->cgpa);
        print_table(class_list, COUNT);
    }
    /* Why the pointer is safe: it points into class_list[] in main,
     * which still exists after find_by_id returns. In Lab 18 the char
     * array was a LOCAL of the function and died when it returned. */
    return 0;
}
