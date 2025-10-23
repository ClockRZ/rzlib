#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "rz_mem.h"
#include "rz_list.h"
#include "rz_vector.h"
#include <sys/time.h>

unsigned long long reckon_usec(void)
{
    struct timeval mstime;
    unsigned long long us = 0;
    gettimeofday(&mstime, NULL);
    us = mstime.tv_sec * 1000000 + mstime.tv_usec;
    return us;
}

int main(int argc, char const *argv[])
{
    rz_list_t *list = rz_list(int); // 定义并创建int型list
    int i = 0;
    unsigned long long start = 0;
    unsigned long long stop = 0;

    for (i = 0; i < 10000; i++) rz_list_push_back(list, NULL); // 依次插入 0 1 2

    // 正向遍历用时
    start = reckon_usec();
    for (i = 0; i < rz_list_size(list); i++)
    {
        rz_list_at(list, int, i);
    }
    stop = reckon_usec();
    printf("use %llu us!\r\n", (stop - start));

    // 反向遍历用时
    start = reckon_usec();
    for (i = rz_list_size(list) - 1; i >= 0; i--)
    {
        rz_list_at(list, int, i);
    }
    stop = reckon_usec();
    printf("use %llu us!\r\n", (stop - start));

    // 随机访问用时
    start = reckon_usec();
    for (i = 0; i < rz_list_size(list); i++)
    {
        rz_list_at(list, int, rand()%rz_list_size(list));
    }
    stop = reckon_usec();
    printf("use %llu us!\r\n", (stop - start));


    printf("size %d\r\n", rz_list_size(list));

    // 结束使用该list后就删除
    _rz_list(list);

    rz_vector_t *vt = rz_vector(int, 10000);

    // 正向遍历用时
    start = reckon_usec();
    for (i = 0; i < rz_vector_size(vt); i++)
    {
        rz_vector_at(vt, int, i);
    }
    stop = reckon_usec();
    printf("use %llu us!\r\n", (stop - start));

    // 随机访问用时
    start = reckon_usec();
    for (i = 0; i < rz_vector_size(vt); i++)
    {
        rz_vector_at(vt, int, rand()%rz_vector_size(vt));
    }
    stop = reckon_usec();
    printf("use %llu us!\r\n", (stop - start));

    _rz_vector(vt);
    
    rz_mem_check_unfree();
}
