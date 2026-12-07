#include <stdio.h>
#include <time.h>

long long calls = 0;

long long fibRecursive(int n) {
    calls++;
    if (n <= 1)
        return n;
    return fibRecursive(n - 1) + fibRecursive(n - 2);
}

long long memo[100];

long long fibMemo(int n) {
    calls++;
    if (n <= 1)
        return n;

    if (memo[n] != -1)
        return memo[n];

    memo[n] = fibMemo(n - 1) + fibMemo(n - 2);
    return memo[n];
}

long long fibTab(int n) {
    long long dp[n + 1];
    int i;

    dp[0] = 0;
    if (n >= 1)
        dp[1] = 1;

    for (i = 2; i <= n; i++) {
        calls++;
        dp[i] = dp[i - 1] + dp[i - 2];
    }

    return dp[n];
}

long long fibOptimized(int n) {
    long long a = 0, b = 1, c;
    int i;

    if (n == 0) return 0;
    if (n == 1) return 1;

    for (i = 2; i <= n; i++) {
        calls++;
        c = a + b;
        a = b;
        b = c;
    }
    return b;
}

int main() {
    int n;
    printf("Enter n: ");
    scanf("%d", &n);

    clock_t start, end;
    double timeMs;
    long long result;

    calls = 0;
    start = clock();
    result = fibRecursive(n);
    end = clock();
    timeMs = ((double)(end - start) / CLOCKS_PER_SEC) * 1000.0;
    printf("\nPlain Recursion   : fib(%d) = %lld\n", n, result);
    printf("  Time = %.3f ms , Calls = %ld\n", timeMs, calls);

    for (int i = 0; i <= n; i++) memo[i] = -1;
    calls = 0;
    start = clock();
    result = fibMemo(n);
    end = clock();
    timeMs = ((double)(end - start) / CLOCKS_PER_SEC) * 1000.0;
    printf("\nMemoization (TD)  : fib(%d) = %lld\n", n, result);
    printf("  Time = %.3f ms , Calls = %ld\n", timeMs, calls);

    calls = 0;
    start = clock();
    result = fibTab(n);
    end = clock();
    timeMs = ((double)(end - start) / CLOCKS_PER_SEC) * 1000.0;
    printf("\nTabulation (BU)   : fib(%d) = %lld\n", n, result);
    printf("  Time = %.3f ms , Calls = %ld\n", timeMs, calls);

    calls = 0;
    start = clock();
    result = fibOptimized(n);
    end = clock();
    timeMs = ((double)(end - start) / CLOCKS_PER_SEC) * 1000.0;
    printf("\nSpace Optimized   : fib(%d) = %lld\n", n, result);
    printf("  Time = %.3f ms , Calls = %ld\n", timeMs, calls);

    return 0;
}