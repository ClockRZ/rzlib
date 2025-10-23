#pragma once

//#include <bits/types/struct_timeval.h>
#include <time.h>

struct rz_time_t
{
    struct timeval start;
    struct timeval end;
};

typedef struct rz_time_t rz_time_t;

void rz_time_start(rz_time_t *rz_time);

void rz_time_end(rz_time_t *rz_time);

void rz_time_print(rz_time_t *rz_time);
