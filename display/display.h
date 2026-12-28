#ifndef DISPLAY_H
#define DISPLAY_H

#include "i2c.h"
#include "model.h"

typedef struct display_ops {
    int (*init)(void *ctx);
    void (*clear)(void *ctx);
    void (*update)(void *ctx, const display_model_t *model);
    void (*destroy)(void *ctx);
} display_ops_t;

typedef struct display {
    void *ctx;
    const display_ops_t *ops;
} display_t;

/* type: "oled" or "lcd" */
display_t *display_create(const char *type, struct I2cBus *bus);
int display_init(display_t *disp);
void display_clear(display_t *disp);
void display_update(display_t *disp, const display_model_t *model);
void display_destroy(display_t *disp);

#endif /* DISPLAY_H */
