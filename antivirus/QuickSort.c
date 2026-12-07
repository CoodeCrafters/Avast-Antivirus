#include <stdio.h>

long comparisons = 0;
long swaps = 0;

/* ---------- Partition: picks last element as pivot ---------- */
int partition(int arr[], int low, int high) {
    int pivot = arr[high];      // pivot = last element
    int i = low - 1;            // index of smaller element
    int j, temp;

    for (j = low; j < high; j++) {
        comparisons++;          // one comparison with pivot
        if (arr[j] <= pivot) {
            i++;
            /* swap arr[i] and arr[j] */
            temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
            swaps++;
        }
    }
    /* place pivot in correct position */
    temp = arr[i + 1];
    arr[i + 1] = arr[high];
    arr[high] = temp;
    swaps++;

    return i + 1;               // pivot's final index
}

/* ---------- Quick Sort (recursive) ---------- */
void quickSort(int arr[], int low, int high) {
    if (low < high) {
        int p = partition(arr, low, high);   // p = pivot index

        quickSort(arr, low, p - 1);          // sort left part
        quickSort(arr, p + 1, high);         // sort right part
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
        scanf("%d", &arr[i]);

    printf("\nBefore sorting: ");
    printArray(arr, n);

    comparisons = 0;
    swaps = 0;
    quickSort(arr, 0, n - 1);

    printf("After sorting : ");
    printArray(arr, n);

    printf("\nComparisons = %ld , Swaps = %ld\n", comparisons, swaps);

    return 0;
}