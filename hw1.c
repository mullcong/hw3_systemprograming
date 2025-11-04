// v1.c (안정 버전)
#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>

#define N 0x1000   // 4096
#define M 0x10     // 16
#define IDX(i,j,k) (((size_t)(i) * N + (size_t)(j)) * M + (size_t)(k))

int main() {
    int *data;
    long long sum = 0;
    struct timeval start, end;
    long seconds, useconds;
    double mtime;

    // 1D 배열 동적 할당 (4096*4096*16 ints ≈ 1GB)
    data = (int *)malloc((size_t)N * N * M * sizeof(int));
    if (!data) {
        perror("malloc failed");
        return 1;
    }

    // 초기화
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            for (int k = 0; k < M; k++)
                data[IDX(i,j,k)] = (i ^ j ^ k) & 0xFF;

    gettimeofday(&start, NULL);

    // v1: i → j → k
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            for (int k = 0; k < M; k++)
                sum += data[IDX(i,j,k)];

    gettimeofday(&end, NULL);

    seconds  = end.tv_sec  - start.tv_sec;
    useconds = end.tv_usec - start.tv_usec;
    mtime = ((seconds) * 1000.0 + useconds / 1000.0);

    printf("v1 (i->j->k) elapsed time: %.3f ms, sum=%lld\n", mtime, sum);

    free(data);
    return 0;
}
