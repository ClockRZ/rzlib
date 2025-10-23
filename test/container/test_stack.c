#include <stdio.h>
#include "rz_mem.h"
#include "rz_stack.h"

int main(int argc, char const *argv[])
{
    rz_stack_t *stack = rz_stack(int, 10);
    int i = 0;

    rz_mem_check_unfree();
    for (i = 0; i < rz_stack_capacity(stack); i++)
    {
        rz_stack_push(stack, &i);
    }
    rz_stack_pop(stack, NULL);
    rz_stack_pop(stack, NULL);
    rz_mem_check_unfree();
    for (i = 0; i < rz_stack_size(stack); i++)
    {
        printf("stack[%d] = %d\r\n", i, rz_stack_at(stack, int, i));
    }

    _rz_stack(stack);
    rz_mem_check_unfree();
}
