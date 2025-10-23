#include <stdio.h>
#include "rz_mem.h"
#include "rz_queue.h"

int main(int argc, char const *argv[])
{
    rz_queue_t *queue = rz_queue(int, 10);
    int i = 0;

    rz_mem_check_unfree();
    for (i = 0; i < rz_queue_capacity(queue); i++)
    {
        rz_queue_push(queue, &i);
    }
    rz_queue_pop(queue, NULL);
    rz_queue_pop(queue, NULL);
    rz_mem_check_unfree();
    printf("queue capacity=%d, size=%d, dsize=%d\r\n", rz_queue_capacity(queue), rz_queue_size(queue), rz_queue_dsize(queue));
    for (i = 0; i < rz_queue_size(queue); i++)
    {
        printf("queue[%d] = %d\r\n", i, rz_queue_at(queue, int, i));
    }

    _rz_queue(queue);
    rz_mem_check_unfree();
}
