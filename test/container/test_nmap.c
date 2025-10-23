#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "rz_mem.h"
#include "rz_nmap.h"

static void test_rz_nmap(void) 
{
    rz_nmap_t *nmap = rz_nmap(int);
    int i;
    rz_mem_check_unfree();

    for (i = 0; i < 100; i++)
    {
        rz_nmap_insert(nmap, i, &i);
    }

    i = -100; rz_nmap_insert(nmap, i, &i);
    i = 1024; rz_nmap_insert(nmap, i, &i);

    printf("size = %d, data size = %d\r\n", rz_nmap_size(nmap), rz_nmap_dsize(nmap));

    rz_mem_check_unfree();

/*
    printf("nmap[6] = %d\r\n", rz_nmap_at(nmap, int, 6));
    printf("nmap[-100] = %d\r\n", rz_nmap_at(nmap, int, -100));
    printf("nmap[1024] = %d\r\n", rz_nmap_at(nmap, int, 1024));

    rz_nmap_at(nmap, int, 6) = 11111;
    printf("nmap[6] = %d\r\n", rz_nmap_at(nmap, int, 6));
*/

    rz_nmap_it_init(nmap, RZ_NMAP_HEAD);
    i = rz_nmap_size(nmap);
    void *data;
    int index;
    while (i--)
    {
        data = rz_nmap_it_get(nmap, &index);
        printf("nmap[%d] = %d\r\n", index, *(int *)data);
    }

    _rz_nmap(nmap);
    rz_mem_check_unfree();
}

int main(int argc, char const *argv[])
{
    test_rz_nmap();
}