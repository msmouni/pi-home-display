#include "oled_display.h"
#include "format.h"
#include "ssd1306.h"
#include <stdlib.h>
#include <time.h>

#define LINE_SIZE (SSD1306_CHARS_PER_LINE + 1)

#define SENSOR_LINES 2
#define PAGE_DURATION_S 5 /* when there are more sensors than lines */

struct oled_ctx {
    struct ssd1306 *dev;
};

static int oled_init(void *ctx)
{
    if (!ctx)
        return -1;

    struct oled_ctx *oled = ctx;
    int ret = ssd1306_init(oled->dev);
    if (ret)
        return ret;

    ssd1306_clear(oled->dev);
    ssd1306_draw_string(oled->dev, 0, 0, "Hello from OLED!");

    return 0;
}

static void oled_clear(void *ctx)
{
    if (!ctx)
        return;

    struct oled_ctx *oled = ctx;
    ssd1306_clear(oled->dev);
}

static void oled_update(void *ctx, const hub_state_t *state)
{
    if (!ctx)
        return;

    struct oled_ctx *oled = ctx;
    char line[LINE_SIZE];

    format_time(line, sizeof(line), "%Y-%m-%d %H:%M:%S");
    ssd1306_draw_line(oled->dev, 0, line);

    format_ip(line, sizeof(line), state);
    ssd1306_draw_line(oled->dev, 1, line);

    size_t pages = (state->sensor_count + SENSOR_LINES - 1) / SENSOR_LINES;
    size_t first = pages ? (time(NULL) / PAGE_DURATION_S % pages) * SENSOR_LINES : 0;

    for (size_t i = 0; i < SENSOR_LINES; i++) {
        line[0] = '\0';
        if (first + i < state->sensor_count)
            format_sensor(line, sizeof(line), &state->sensors[first + i]);
        ssd1306_draw_line(oled->dev, 2 + i, line);
    }
}

static void oled_destroy(void *ctx)
{
    if (!ctx)
        return;

    struct oled_ctx *oled = ctx;

    ssd1306_destroy(oled->dev);
    free(oled);
}

static const display_ops_t oled_ops = {
    .init = oled_init,
    .clear = oled_clear,
    .update = oled_update,
    .destroy = oled_destroy,
};

display_t *oled_128x32_create(struct I2cBus *bus)
{
    display_t *disp = calloc(1, sizeof(display_t));
    if (!disp)
        return NULL;

    struct oled_ctx *ctx = malloc(sizeof(struct oled_ctx));
    if (!ctx) {
        free(disp);
        return NULL;
    }

    ctx->dev = ssd1306_create(bus);

    disp->ctx = ctx;
    disp->ops = &oled_ops;

    return disp;
}