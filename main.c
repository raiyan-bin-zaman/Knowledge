#include <stdio.h>

#define MY_N 4567 /* replace with digits 4 to 7 of your own ID */

//E15.1
void e15_1(void)
{
    int a[10], i, target, count = 0, first = -1, last = -1;

    printf("Enter ten integers: ");
    for (i = 0; i < 10; i++)
        scanf("%d", &a[i]);
    printf("Enter target: ");
    scanf("%d", &target);

    for (i = 0; i < 10; i++) {
        if (a[i] == target) {
            if (count == 0)
                first = i;
            last = i;
            count++;
        }
    }

    if (count == 0)
        printf("Target %d does not occur.\n", target);
    else
        printf("Target %d occurs %d time(s).\n", target, count);
    printf("First subscript: %d\n", first);
    printf("Last subscript: %d\n", last);
}

//M15.1
void print_marks(const int a[], int n)
{
    int i;
    for (i = 0; i < n; i++)
        printf("%d ", a[i]);
    printf("\n");
}

void m15_1(void)
{
    int marks[8] = {72, 85, 91, 64, 78, 88, 55, 69};
    int n = 8, i, j, maxpos, temp;

    printf("\nM15.1 original: ");
    print_marks(marks, n);

    for (i = 0; i < n - 1; i++) {
        maxpos = i;
        for (j = i + 1; j < n; j++)
            if (marks[j] > marks[maxpos])
                maxpos = j;
        temp = marks[i];
        marks[i] = marks[maxpos];
        marks[maxpos] = temp;
        printf("After pass %d: ", i + 1);
        print_marks(marks, n);
    }

    printf("Median = %.1f (average of %d and %d)\n",
           (marks[n / 2 - 1] + marks[n / 2]) / 2.0,
           marks[n / 2 - 1], marks[n / 2]);
}

//M15.2
int binary_search(const int a[], int n, int key, int *probes)
{
    int lo = 0, hi = n - 1, mid;

    *probes = 0;
    while (lo <= hi) {
        mid = (lo + hi) / 2;
        (*probes)++;
        if (a[mid] == key)
            return mid;
        else if (a[mid] < key)
            lo = mid + 1;
        else
            hi = mid - 1;
    }
    return lo;
}

void m15_2(void)
{
    int a[8] = {10, 20, 30, 40, 50, 60, 70, 80};
    int keys[4] = {10, 40, 45, 99};
    int k, pos, probes, found;

    printf("\nM15.2 sorted array: ");
    print_marks(a, 8);

    for (k = 0; k < 4; k++) {
        pos = binary_search(a, 8, keys[k], &probes);
        found = (pos < 8 && a[pos] == keys[k]);
        if (found)
            printf("Value %d found at subscript %d, probes = %d\n", keys[k], pos, probes);
        else
            printf("Value %d absent, belongs at subscript %d, probes = %d\n", keys[k], pos, probes);
    }
}

//C15.1
void print_rows(const int id[], const int mark[], const int present[], int n)
{
    int i;
    printf("id   mark present\n");
    for (i = 0; i < n; i++)
        printf("%d %4d %4d\n", id[i], mark[i], present[i]);
}

void best_among_present(const int id[], const int mark[], const int present[], int n)
{
    int i, best = -1;

    for (i = 0; i < n; i++)
        if (present[i] >= 8 && (best == -1 || mark[i] > mark[best]))
            best = i;

    if (best == -1)
        printf("No student with present >= 8.\n");
    else
        printf("Highest mark among present >= 8: %d (id %d)\n", mark[best], id[best]);
}

void c15_1(void)
{
    int n = 6, i, j, maxpos, temp;
    int id[6]      = {1021, 2045, MY_N, 3310, 4172, 5098};
    int mark[6]    = {  72,   85,   88,   64,   78,   91};
    int present[6] = {   7,   10,    8,    9,    6,    8};

    printf("\nC15.1 HALF-SORTED (only present sorted):\n");
    for (i = 0; i < n - 1; i++) {
        maxpos = i;
        for (j = i + 1; j < n; j++)
            if (present[j] > present[maxpos])
                maxpos = j;
        temp = present[i];
        present[i] = present[maxpos];
        present[maxpos] = temp;
    }
    print_rows(id, mark, present, n);
    best_among_present(id, mark, present, n);

    id[0] = 1021; id[1] = 2045; id[2] = MY_N; id[3] = 3310; id[4] = 4172; id[5] = 5098;
    mark[0] = 72; mark[1] = 85; mark[2] = 88; mark[3] = 64; mark[4] = 78; mark[5] = 91;
    present[0] = 7; present[1] = 10; present[2] = 8; present[3] = 9; present[4] = 6; present[5] = 8;

    printf("\nC15.1 FIXED (all three in step):\n");
    for (i = 0; i < n - 1; i++) {
        maxpos = i;
        for (j = i + 1; j < n; j++)
            if (present[j] > present[maxpos])
                maxpos = j;
        temp = present[i]; present[i] = present[maxpos]; present[maxpos] = temp;
        temp = id[i];      id[i]      = id[maxpos];      id[maxpos]      = temp;
        temp = mark[i];    mark[i]    = mark[maxpos];    mark[maxpos]    = temp;
    }
    print_rows(id, mark, present, n);
    best_among_present(id, mark, present, n);
}

int main(void)
{
    e15_1();
    m15_1();
    m15_2();
    c15_1();
    return 0;
}
