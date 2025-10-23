#include "shape_ops.h"
#include "shape_interface.h"
#include "stddef.h"

void shape_draw(shape_interface_handle_t shape)
{
    if (shape==NULL)
        return;
    shape->draw(shape);
}
void shape_area(shape_interface_handle_t shape)
{
    if (shape==NULL)
        return;
    shape->area(shape);
}
void shape_del(shape_interface_handle_t shape)
{
    if (shape==NULL)
        return;
    shape->del(shape);
}