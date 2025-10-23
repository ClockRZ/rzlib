#include <stdio.h>
#include "rz_vector.h"
#include "rz_mem.h"

static int sort_rule_int(void *front, void *back)
{
    if (*(int *)front < *(int *)back)
    {
        return 1;
    }
    else if (*(int *)front > *(int *)back)
    {
        return -1;
    }

    return 0;
}

int pred(void *data)
{
    // return ((*(int *)data) >= 3) ? 1 : 0;
    return ((*(int *)data) %2 == 0) ? 1 : 0;
}
struct stu_t
{
    int age;
    int grade;
};
typedef struct stu_t stu_t;

int main(void)
{
    rz_vector_t *vector = rz_vector(int, 7);
    for (int i = 0; i < rz_vector_size(vector); i++)
    {
        rz_vector_at(vector, int, i) = i;
    }
    rz_mem_check_unfree();
    rz_vector_erase(vector, 2, 4);
    for (int i = 0; i < rz_vector_size(vector); i++)
    {
        printf("vector[%d] = %d\r\n", i, rz_vector_at(vector, int, i));
    }
    rz_mem_check_unfree();
    _rz_vector(vector);

    rz_mem_check_unfree();
    printf("test stu\n");

    rz_vector_t *stu_vec = rz_vector(stu_t, 7);
    printf("init stu\n");
    for (int i=0; i<rz_vector_size(stu_vec); i++)
    {
        stu_t *stu = &rz_vector_at(stu_vec, stu_t, i);
        stu->age = i;
        stu->grade = 12;
    }
    rz_vector_erase(stu_vec, 2, 4);

    printf("print stu\n");
    for (int i = 0; i < rz_vector_size(stu_vec); i++)
    {
        //stu_t *stu = &rz_vector_at(stu_vec, stu_t, i);
        stu_t *stu = (stu_t *)rz_vector_data(stu_vec, i);
        printf("stu_vec[%d]: age=%d, grade=%d.\r\n", i, stu->age, stu->grade);
    }

    _rz_vector(stu_vec);

    return 0;
}
