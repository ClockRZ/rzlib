#include "circle.h"
#include "shape_interface.h"
#include "rz_def.h"

#include <stdlib.h>
#include <stdio.h>

// 实现具体的圆形
typedef struct {
    shape_interface_t base; // 指向接口
    int radius;
} circle_t;

static void circle_draw(shape_interface_handle_t shape) {
    circle_t *circle = container_of(shape, circle_t, base);
    printf("Drawing a circle with radius: %d\n", circle->radius);
}

static void circle_area(shape_interface_handle_t shape) {
    circle_t *circle = container_of(shape, circle_t, base);
    printf("Circle area: %.2f\n", 3.14*circle->radius*circle->radius);
}

/**
 * 销毁时，不需要双重指针，只需一级指针(值传递，一级指针同形参值一样，即一级指针地址一样)
 */
static void circle_del(shape_interface_handle_t shape)
{
    printf("del circle\n");
    circle_t *circle = container_of(shape, circle_t, base);
    free(circle);
}

/**
 * 通过函数对shape_handle赋值，需要使用其指针
 * shape_handle使用指针，相当于shape_interface_t的双重指针，
 * typedef struct shape_interface_t *shape_interface_handle_t;
 */
bool new_circle_shape(
    circle_config_t *circle_config,
    shape_interface_handle_t *shape_handle
    )
{
    printf("new circle\n");
    circle_t * circle = (circle_t *)malloc(sizeof(circle_t));
    circle->radius = circle_config->radius;
    circle->base.draw = circle_draw;
    circle->base.area = circle_area;
    circle->base.del = circle_del;

    *shape_handle = &(circle->base);

    return true;
}
