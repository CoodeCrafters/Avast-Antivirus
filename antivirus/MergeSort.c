#include <stdio.h>

/* ---------- Merge two sorted halves ---------- */
void merge(int arr[], int low, int mid, int high) {
    int n1 = mid - low + 1;
    int n2 = high - mid;
    int i, j, k;

    int L[n1], R[n2];                   // temporary arrays

    for (i = 0; i < n1; i++) L[i] = arr[low + i];
    for (j = 0; j < n2; j++) R[j] = arr[mid + 1 + j];

    i = 0; j = 0; k = low;

    /* merge the two halves back into arr */
    while (i < n1 && j < n2) {
        if (L[i] <= R[j]) {
            arr[k] = L[i];
            i++;
        } else {
            arr[k] = R[j];
            j++;
        }
        k++;
    }

    /* copy remaining elements of L, if any */
    while (i < n1) {
        arr[k] = L[i];
        i++;
        k++;
    }

    /* copy remaining elements of R, if any */
    while (j < n2) {
        arr[k] = R[j];
        j++;
        k++;
    }
}

/* ---------- Merge Sort (recursive) ---------- */
void mergeSort(int arr[], int low, int high) {
    if (low < high) {
        int mid = low + (high - low) / 2;

        mergeSort(arr, low, mid);        // sort left half
        mergeSort(arr, mid + 1, high);   // sort right half
        merge(arr, low, mid, high);      // merge both halves
    }
}

/* ---------- Print array ---------- */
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

    mergeSort(arr, 0, n - 1);

    printf("After sorting : ");
    printArray(arr, n);

    return 0;
}