#include "rz_time.h"

#include "sys/time.h"
#include "stdio.h"

void rz_time_start(rz_time_t *rz_time)
{
    gettimeofday(&rz_time->start, NULL);
}

void rz_time_end(rz_time_t *rz_time)
{
    gettimeofday(&rz_time->end, NULL);
}

static void timeval_diff(struct timeval *start, struct timeval *end, struct timeval *result) {
    result->tv_sec = end->tv_sec - start->tv_sec;
    result->tv_usec = end->tv_usec - start->tv_usec;

    // 处理微秒部分的借位
    if (result->tv_usec < 0) {
        result->tv_sec -= 1;        // 借位给秒数
        result->tv_usec += 1000000; // 微秒加上 1 秒的微秒数
    }
}
void rz_time_print(rz_time_t *rz_time)
{
    struct timeval diff;
    timeval_diff(&rz_time->start, &rz_time->end, &diff);
    printf("%lds%ldus\n", diff.tv_sec, diff.tv_usec);
}
