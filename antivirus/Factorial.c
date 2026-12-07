#include <stdio.h>

/* ---------- Iterative version ---------- */
long long factorialIterative(int n) {
    long long result = 1;
    int i;
    for (i = 2; i <= n; i++) {
        result = result * i;
    }
    return result;
}

/* ---------- Recursive version ---------- */
long long factorialRecursive(int n) {
    if (n <= 1)          // base case
        return 1;
    return n * factorialRecursive(n - 1);   // recursive call
}

int main() {
    int n;

    printf("Enter a number: ");
    scanf("%d", &n);

    if (n < 0) {
        printf("Factorial not defined for negative numbers.\n");
        return 1;
    }

    printf("\nIterative: %d! = %lld\n", n, factorialIterative(n));
    printf("Recursive: %d! = %lld\n", n, factorialRecursive(n));

    return 0;
}