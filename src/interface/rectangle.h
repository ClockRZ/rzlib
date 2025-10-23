#pragma once

#include "shape_types.h"
#include "stdbool.h"

typedef struct rectangle_config_t rectangle_config_t;

struct rectangle_config_t {
    int width;
    int height;
};

bool new_rectangle_shape(
    rectangle_config_t *rectangle_config,
    shape_interface_handle_t *shape_handle
    );
