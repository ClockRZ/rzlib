#include <stdio.h>
#include "rz_mem.h"
#include "rz_deque.h"

int main(int argc, char const *argv[])
{
    rz_deque_t *deque = rz_deque(int, 10);
    int i = 0;

    rz_mem_check_unfree();
    for (i = 0; i < rz_deque_capacity(deque); i++)
    {
        rz_deque_push_back(deque, &i);
    }
    rz_deque_pop_front(deque, NULL);
    rz_deque_pop_back(deque, NULL);
    rz_mem_check_unfree();
    for (i = 0; i < rz_deque_size(deque); i++)
    {
        printf("deque[%d] = %d\r\n", i, rz_deque_at(deque, int, i));
    }

    _rz_deque(deque);
    rz_mem_check_unfree();
}
