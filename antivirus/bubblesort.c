#include <stdio.h>

int comparisons = 0;
int swaps = 0;

void bubbleSort(int arr[], int n) {
    int i, j, temp;

    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - 1 - i; j++) {
            comparisons++;              // one comparison
            if (arr[j] > arr[j + 1]) {
                temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
                swaps++;                // one swap
            }
        }
    }
}

int main() {
    int n, i;

    printf("Enter number of elements: ");
    scanf("%d", &n);

    int arr[n];

    printf("Enter %d elements: ", n);
    for (i = 0; i < n; i++)
        scanf("%d", &arr[i]);           // <-- user input here

    printf("\nBefore sorting: ");
    for (i = 0; i < n; i++)
        printf("%d ", arr[i]);

    bubbleSort(arr, n);

    printf("\nAfter sorting : ");
    for (i = 0; i < n; i++)
        printf("%d ", arr[i]);

    printf("\n\nComparisons = %d , Swaps = %d\n", comparisons, swaps);

    return 0;
}