#include "rz_mem.h"
#include "stdio.h"

int main(int argc, char const *argv[])
{
    int *arr = (int *)malloc(sizeof(int)*10);
    char *pc = (char *)calloc(10, sizeof(char));
    rz_mem_check_unfree();
    free(arr);
    rz_mem_check_unfree();
    free(pc);
    rz_mem_check_unfree();
    return 0;
}
