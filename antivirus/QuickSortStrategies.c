#include <stdio.h>
#include <stdlib.h>
#include <time.h>

long comparisons = 0;
long swaps = 0;

/* ---------- helper: swap ---------- */
void swap(int *a, int *b) {
    int t = *a;
    *a = *b;
    *b = t;
    swaps++;
}

/* ============================================================
   PARTITION FUNCTIONS (one per pivot strategy)
   ============================================================ */

/* 1) Pivot = LAST element */
int partitionLast(int arr[], int low, int high) {
    int pivot = arr[high];
    int i = low - 1, j;
    for (j = low; j < high; j++) {
        comparisons++;
        if (arr[j] <= pivot) {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }
    swap(&arr[i + 1], &arr[high]);
    return i + 1;
}

/* 2) Pivot = FIRST element (move it to last, reuse logic) */
int partitionFirst(int arr[], int low, int high) {
    swap(&arr[low], &arr[high]);          // move first to end
    return partitionLast(arr, low, high);
}

/* 3) Pivot = RANDOM element (move it to last, reuse logic) */
int partitionRandom(int arr[], int low, int high) {
    int r = low + rand() % (high - low + 1);
    swap(&arr[r], &arr[high]);            // move random to end
    return partitionLast(arr, low, high);
}

/* 4) Pivot = MEDIAN of first, middle, last */
int partitionMedian3(int arr[], int low, int high) {
    int mid = (low + high) / 2;

    /* sort three values so arr[mid] is median */
    comparisons++;
    if (arr[low] > arr[mid])  swap(&arr[low], &arr[mid]);
    comparisons++;
    if (arr[low] > arr[high]) swap(&arr[low], &arr[high]);
    comparisons++;
    if (arr[mid] > arr[high]) swap(&arr[mid], &arr[high]);

    swap(&arr[mid], &arr[high]);          // move median to end
    return partitionLast(arr, low, high);
}

/* ============================================================
   QUICK SORT (takes a partition function pointer)
   ============================================================ */
void quickSort(int arr[], int low, int high,
               int (*partition)(int[], int, int)) {
    if (low < high) {
        int p = partition(arr, low, high);
        quickSort(arr, low, p - 1, partition);
        quickSort(arr, p + 1, high, partition);
    }
}

/* ============================================================
   UTILITIES
   ============================================================ */
void copyArray(int src[], int dest[], int n) {
    for (int i = 0; i < n; i++) dest[i] = src[i];
}

void fillAscending(int arr[], int n) {
    for (int i = 0; i < n; i++) arr[i] = i + 1;
}

void fillDescending(int arr[], int n) {
    for (int i = 0; i < n; i++) arr[i] = n - i;
}

void fillRandom(int arr[], int n) {
    for (int i = 0; i < n; i++) arr[i] = rand() % 1000;
}

/* run one sort on a copy and print results */
void testOne(const char *pivotName, int original[], int n,
             int (*partition)(int[], int, int)) {
    int *temp = malloc(n * sizeof(int));
    copyArray(original, temp, n);

    comparisons = 0;
    swaps = 0;
    quickSort(temp, 0, n - 1, partition);

    printf("  %-14s : Comparisons = %-8ld Swaps = %-8ld\n",
           pivotName, comparisons, swaps);

    free(temp);
}

void runAllStrategies(const char *caseName, int original[], int n) {
    printf("\n=== %s ===\n", caseName);
    testOne("Last pivot",     original, n, partitionLast);
    testOne("First pivot",    original, n, partitionFirst);
    testOne("Random pivot",   original, n, partitionRandom);
    testOne("Median-of-3",    original, n, partitionMedian3);
}

/* ============================================================
   MAIN
   ============================================================ */
int main() {
    int n;

    printf("Enter number of elements: ");
    scanf("%d", &n);

    int *base = malloc(n * sizeof(int));
    srand(time(NULL));

    /* --- Random input --- */
    fillRandom(base, n);
    runAllStrategies("Random Input (average case)", base, n);

    /* --- Already sorted input --- */
    fillAscending(base, n);
    runAllStrategies("Sorted Input (worst for last/first pivot)", base, n);

    /* --- Reverse sorted input --- */
    fillDescending(base, n);
    runAllStrategies("Reverse Sorted Input (worst for last/first pivot)", base, n);

    free(base);
    return 0;
}