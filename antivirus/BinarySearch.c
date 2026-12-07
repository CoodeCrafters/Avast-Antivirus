#include <stdio.h>

/* ---------- Iterative version ---------- */
int binarySearchIterative(int arr[], int n, int key, int *steps) {
    int low = 0, high = n - 1, mid;
    *steps = 0;

    while (low <= high) {
        (*steps)++;
        mid = (low + high) / 2;

        if (arr[mid] == key)
            return mid;                 // found
        else if (arr[mid] < key)
            low = mid + 1;              // search right half
        else
            high = mid - 1;             // search left half
    }
    return -1;                          // not found
}

/* ---------- Recursive version ---------- */
int binarySearchRecursive(int arr[], int low, int high, int key, int *steps) {
    if (low > high)
        return -1;                      // not found (base case)

    (*steps)++;
    int mid = (low + high) / 2;

    if (arr[mid] == key)
        return mid;                     // found
    else if (arr[mid] < key)
        return binarySearchRecursive(arr, mid + 1, high, key, steps);
    else
        return binarySearchRecursive(arr, low, mid - 1, key, steps);
}

int main() {
    int n, i, key;
    int stepsIter, stepsRec;
    int posIter, posRec;

    printf("Enter number of elements: ");
    scanf("%d", &n);

    int arr[n];

    printf("Enter %d elements (in sorted order): ", n);
    for (i = 0; i < n; i++)
        scanf("%d", &arr[i]);

    printf("Enter element to search: ");
    scanf("%d", &key);

    /* Iterative search */
    posIter = binarySearchIterative(arr, n, key, &stepsIter);

    /* Recursive search */
    posRec = binarySearchRecursive(arr, 0, n - 1, key, &stepsRec);

    /* ---------- Results ---------- */
    if (posIter != -1)
        printf("\nIterative: found at index %d (steps = %d)\n", posIter, stepsIter);
    else
        printf("\nIterative: not found (steps = %d)\n", stepsIter);

    if (posRec != -1)
        printf("Recursive: found at index %d (steps = %d)\n", posRec, stepsRec);
    else
        printf("Recursive: not found (steps = %d)\n", stepsRec);

    return 0;
}