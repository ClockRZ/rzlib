#include "rectangle.h"
#include "shape_interface.h"
#include "rz_def.h"

#include <stdlib.h>
#include <stdio.h>

typedef struct {
    shape_interface_t base; // 指向接口
    int width;
    int height;
} rectangle_t;

static void rectangle_draw(shape_interface_handle_t shape) {
    rectangle_t *rectangle = container_of(shape, rectangle_t, base);
    printf("Drawing a rectangle with width: %d, height: %d\n", rectangle->width, rectangle->height);
}

static void rectangle_area(shape_interface_handle_t shape) {
    rectangle_t *rectangle = container_of(shape, rectangle_t, base);
    printf("Rectangle area: %d\n", rectangle->width * rectangle->height);
}

static void rectangle_del(shape_interface_handle_t shape)
{
    printf("del rectangle\n");
    rectangle_t *rectangle = container_of(shape, rectangle_t, base);
    free(rectangle);
}

bool new_rectangle_shape(
    rectangle_config_t *rectangle_config,
    shape_interface_handle_t *shape_handle
    )
{

    printf("new rectangle\n");
    rectangle_t * rectangle = (rectangle_t *)malloc(sizeof(rectangle_t));
    rectangle->width = rectangle_config->width;
    rectangle->height = rectangle_config->height;
    rectangle->base.draw = rectangle_draw;
    rectangle->base.area = rectangle_area;
    rectangle->base.del = rectangle_del;

    *shape_handle = &(rectangle->base);

    return true;
}
