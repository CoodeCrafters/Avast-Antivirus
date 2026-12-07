#include <stdio.h>

long comparisons = 0;
long shifts = 0;

void resetCounters() {
    comparisons = 0;
    shifts = 0;
}

void insertionSort(int arr[], int n) {
    int i, key, j;
    for (i = 1; i < n; i++) {
        key = arr[i];
        j = i - 1;

        while (j >= 0) {
            comparisons++;          // one comparison
            if (arr[j] > key) {
                arr[j + 1] = arr[j];
                shifts++;           // one shift
                j--;
            } else {
                break;
            }
        }
        arr[j + 1] = key;
        shifts++;                   // placing key
    }
}

void printArray(int arr[], int n) {
    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);
    printf("\n");
}

int main() {
    int n, i;

    printf("Enter number of elements: ");
    scanf("%d", &n);

    int arr[n];

    printf("Enter %d elements: ", n);
    for (i = 0; i < n; i++)
        scanf("%d", &arr[i]);       // <-- user input here

    printf("\nBefore sorting: ");
    printArray(arr, n);

    resetCounters();
    insertionSort(arr, n);

    printf("After sorting : ");
    printArray(arr, n);

    printf("\nComparisons = %ld , Shifts = %ld\n",
           comparisons, shifts);

    return 0;
}