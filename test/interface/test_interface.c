#include "circle.h"
#include "rectangle.h"
#include "shape_ops.h"
#include "stddef.h"
int main() {
    circle_config_t circle_config = {
        .radius = 5
    };
    rectangle_config_t rectangle_config = {
        .width = 6,
        .height = 7
    };
    shape_interface_handle_t circle = NULL;
    shape_interface_handle_t rectangle = NULL;
    new_circle_shape(&circle_config, &circle);
    new_rectangle_shape(&rectangle_config, &rectangle);

    shape_draw(circle);
    shape_area(circle);
    shape_draw(rectangle);
    shape_area(rectangle);

    shape_del(circle);
    shape_del(rectangle);

    return 0;
}