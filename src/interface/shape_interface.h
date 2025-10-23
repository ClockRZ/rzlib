#pragma once

typedef struct shape_interface_t shape_interface_t;

// 定义一个接口
struct shape_interface_t{
    void (*draw)(shape_interface_t *shape);
    void (*area)(shape_interface_t *shape);
    void (*del)(shape_interface_t *shape);
};
