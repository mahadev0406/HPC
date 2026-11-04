#include <stdio.h>
#include <omp.h>

#define M 5
#define N 100000

int f(int i) {
    return 1;
}

int main() {
    int v[M] = {0};
    int indices[N];
    int i;

    for (i = 0; i < N; i++) {
        indices[i] = i % M;
    }

    #pragma omp parallel for default(none) shared(v, indices) private(i)
    for (i = 0; i < N; i++) {
        v[indices[i]] += f(i);
    }

    int sum1 = 0;
    for (i = 0; i < M; i++) {
        sum1 += v[i];
    }
    printf("Code 1 (no synchronization): sum = %d (Expected: %d) -> Race condition occurred\n", sum1, N);

    for (i = 0; i < M; i++) {
        v[i] = 0;
    }

    #pragma omp parallel for default(none) shared(v, indices) private(i)
    for (i = 0; i < N; i++) {
        #pragma omp critical
        v[indices[i]] += f(i);
    }

    int sum2 = 0;
    for (i = 0; i < M; i++) {
        sum2 += v[i];
    }
    printf("Code 2 (with critical)     : sum = %d (Expected: %d) -> Thread safe\n", sum2, N);

    return 0;
}
