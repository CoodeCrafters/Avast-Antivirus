#include <stdio.h>

long comparisons = 0;

void swap(int *a, int *b) {
    int t = *a;
    *a = *b;
    *b = t;
}

/* Partition: pivot = last element, smaller/equal to left, larger to right */
int partition(int arr[], int low, int high) {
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

/* QuickSelect: returns kth smallest (1-based k) */
int quickSelect(int arr[], int low, int high, int k) {
    if (low == high)
        return arr[low];

    int p = partition(arr, low, high);
    int rank = p - low + 1;         /* position of pivot in this range */

    if (rank == k)
        return arr[p];
    else if (k < rank)
        return quickSelect(arr, low, p - 1, k);
    else
        return quickSelect(arr, p + 1, high, k - rank);
}

int main() {
    int n, k, i;

    printf("Enter number of elements: ");
    scanf("%d", &n);

    int arr[n];
    printf("Enter %d elements: ", n);
    for (i = 0; i < n; i++)
        scanf("%d", &arr[i]);

    printf("Enter k (1 to %d): ", n);
    scanf("%d", &k);

    if (k < 1 || k > n) {
        printf("Invalid k!\n");
        return 1;
    }

    comparisons = 0;
    int result = quickSelect(arr, 0, n - 1, k);

    printf("\n%d-th smallest element = %d\n", k, result);
    printf("Comparisons = %ld\n", comparisons);

    return 0;
}