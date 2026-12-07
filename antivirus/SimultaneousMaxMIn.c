#include <stdio.h>

long comparisons = 0;

/* Structure to return both min and max */
typedef struct {
    int min;
    int max;
} MinMax;

MinMax findMinMax(int arr[], int low, int high) {
    MinMax result, left, right;

    /* Base case: only one element */
    if (low == high) {
        result.min = arr[low];
        result.max = arr[low];
        return result;
    }

    /* Base case: two elements */
    if (high == low + 1) {
        comparisons++;
        if (arr[low] < arr[high]) {
            result.min = arr[low];
            result.max = arr[high];
        } else {
            result.min = arr[high];
            result.max = arr[low];
        }
        return result;
    }

    /* Divide */
    int mid = low + (high - low) / 2;

    /* Conquer */
    left  = findMinMax(arr, low, mid);
    right = findMinMax(arr, mid + 1, high);

    /* Combine */
    comparisons++;
    if (left.min < right.min)
        result.min = left.min;
    else
        result.min = right.min;

    comparisons++;
    if (left.max > right.max)
        result.max = left.max;
    else
        result.max = right.max;

    return result;
}

int main() {
    int n, i;

    printf("Enter number of elements: ");
    scanf("%d", &n);

    int arr[n];
    printf("Enter %d elements: ", n);
    for (i = 0; i < n; i++)
        scanf("%d", &arr[i]);

    comparisons = 0;
    MinMax result = findMinMax(arr, 0, n - 1);

    printf("\nMinimum = %d\n", result.min);
    printf("Maximum = %d\n", result.max);
    printf("Total comparisons = %ld\n", comparisons);

    return 0;
}