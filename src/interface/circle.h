#pragma once

#include "shape_types.h"
#include "stdbool.h"

typedef struct circle_config_t circle_config_t;

struct circle_config_t {
    int radius;
};

bool new_circle_shape(
    circle_config_t *circle_config,
    shape_interface_handle_t *shape_handle
    );
