#include "lcd_16x2_display.h"
#include "format.h"
#include "hd44780.h"
#include <stdlib.h>
#include <string.h>

struct lcd_16x2_ctx {
    struct hd44780 *dev;

    char line_1[MAX_PRINT_SIZE];
    char line_2[MAX_PRINT_SIZE];
};

static int lcd_16x2_init(void *ctx)
{
    if (!ctx)
        return -1;

    struct lcd_16x2_ctx *lcd = ctx;
    int ret = hd44780_init(lcd->dev);
    if (ret)
        return ret;

    hd44780_clear(lcd->dev);
    hd44780_print(lcd->dev, "Hello from LCD!", 0);

    return 0;
}

static void lcd_16x2_clear(void *ctx)
{
    if (!ctx)
        return;

    struct lcd_16x2_ctx *lcd = ctx;
    hd44780_clear(lcd->dev);
}

/* Printing restarts the scrolling of long lines, so only do it when the text changes */
static void print_changed(struct lcd_16x2_ctx *lcd, char *current, const char *text, uint8_t line)
{
    if (strcmp(current, text) == 0)
        return;

    snprintf(current, MAX_PRINT_SIZE, "%s", text);
    hd44780_print(lcd->dev, current, line);
}

static void lcd_16x2_update(void *ctx, const hub_state_t *state)
{
    if (!ctx)
        return;

    struct lcd_16x2_ctx *lcd = ctx;
    char text[MAX_PRINT_SIZE];

    /* Time + IP Address, without the seconds to have the time to scroll */
    format_time(text, sizeof(text), "%H:%M ");
    size_t len = strlen(text);
    format_ip(text + len, sizeof(text) - len, state);
    print_changed(lcd, lcd->line_1, text, 0);

    /* Sensor Data */
    text[0] = '\0';
    for (size_t i = 0; i < state->sensor_count; i++) {
        char sensor[48];
        len = strlen(text);
        format_sensor(sensor, sizeof(sensor), &state->sensors[i]);
        snprintf(text + len, sizeof(text) - len, "%s%s", i ? " | " : "", sensor);
    }
    print_changed(lcd, lcd->line_2, text, 1);
}

static void lcd_16x2_destroy(void *ctx)
{
    if (!ctx)
        return;

    struct lcd_16x2_ctx *lcd = ctx;

    hd44780_destroy(lcd->dev);
    free(lcd);
}

static const display_ops_t lcd_16x2_ops = {
    .init = lcd_16x2_init,
    .clear = lcd_16x2_clear,
    .update = lcd_16x2_update,
    .destroy = lcd_16x2_destroy,
};

display_t *lcd_16x2_create(struct I2cBus *bus)
{
    display_t *disp = calloc(1, sizeof(display_t));
    if (!disp)
        return NULL;

    struct lcd_16x2_ctx *ctx = calloc(1, sizeof(struct lcd_16x2_ctx));
    if (!ctx) {
        free(disp);
        return NULL;
    }

    ctx->dev = hd44780_create(bus);

    disp->ctx = ctx;
    disp->ops = &lcd_16x2_ops;

    return disp;
}
