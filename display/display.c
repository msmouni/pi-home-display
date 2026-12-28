#include "display.h"
#include "console/console_display.h"
#include "lcd_16x2/lcd_16x2_display.h"
#include "oled_128x32/oled_display.h"
#include <stdlib.h>
#include <string.h>

display_t *display_create(const char *type, struct I2cBus *bus)
{
    if (strcmp(type, "oled") == 0)
        return oled_128x32_create(bus);
    if (strcmp(type, "lcd") == 0)
        return lcd_16x2_create(bus);
    if (strcmp(type, "console") == 0)
        return console_display_create();

    return NULL;
}

int display_init(display_t *disp)
{
    if (!disp || !disp->ops || !disp->ops->init)
        return -1;

    return disp->ops->init(disp->ctx);
}

void display_clear(display_t *disp)
{
    if (!disp || !disp->ops || !disp->ops->clear)
        return;

    disp->ops->clear(disp->ctx);
}

void display_update(display_t *disp, const hub_state_t *state)
{
    if (!disp || !disp->ops || !disp->ops->update)
        return;

    disp->ops->update(disp->ctx, state);
}

void display_destroy(display_t *disp)
{
    if (!disp)
        return;

    if (disp->ops && disp->ops->destroy)
        disp->ops->destroy(disp->ctx);
    free(disp);
}
