#include <stdio.h>

int majoritySimple(int arr[], int n, long *ops) {
    *ops = 0;
    int i, j;

    for (i = 0; i < n; i++) {
        int count = 1;
        for (j = i + 1; j < n; j++) {
            (*ops)++;
            if (arr[j] == arr[i])
                count++;
        }
        if (count > n / 2)
            return arr[i];
    }
    return -1;
}

int countInRange(int arr[], int low, int high, int val, long *ops) {
    int count = 0, i;
    for (i = low; i <= high; i++) {
        (*ops)++;
        if (arr[i] == val)
            count++;
    }
    return count;
}

int majorityDC(int arr[], int low, int high, long *ops) {
    if (low == high)
        return arr[low];

    int mid = low + (high - low) / 2;

    int leftMaj  = majorityDC(arr, low, mid, ops);
    int rightMaj = majorityDC(arr, mid + 1, high, ops);

    if (leftMaj == rightMaj)
        return leftMaj;

    int leftCount  = countInRange(arr, low, high, leftMaj, ops);
    int rightCount = countInRange(arr, low, high, rightMaj, ops);

    if (leftCount > (high - low + 1) / 2)
        return leftMaj;
    if (rightCount > (high - low + 1) / 2)
        return rightMaj;

    return -1;
}

int majorityDivideConquer(int arr[], int n, long *ops) {
    *ops = 0;
    return majorityDC(arr, 0, n - 1, ops);
}

int main() {
    int n, i;

    printf("Enter number of elements: ");
    scanf("%d", &n);

    int arr[n];
    printf("Enter %d elements: ", n);
    for (i = 0; i < n; i++)
        scanf("%d", &arr[i]);

    long opsSimple, opsDC;
    int resultSimple, resultDC;

    resultSimple = majoritySimple(arr, n, &opsSimple);
    resultDC = majorityDivideConquer(arr, n, &opsDC);

    printf("\n--- Results ---\n");

    if (resultSimple != -1)
        printf("Simple Counting  : Majority = %d  (operations = %ld)\n",
               resultSimple, opsSimple);
    else
        printf("Simple Counting  : No majority    (operations = %ld)\n",
               opsSimple);

    if (resultDC != -1)
        printf("Divide & Conquer : Majority = %d  (operations = %ld)\n",
               resultDC, opsDC);
    else
        printf("Divide & Conquer : No majority    (operations = %ld)\n",
               opsDC);

    return 0;
}