#include "console_display.h"
#include "format.h"
#include <stdio.h>
#include <stdlib.h>

static int console_init(void *ctx)
{
    (void)ctx;
    return 0;
}

static void console_clear(void *ctx) { (void)ctx; }

static void console_update(void *ctx, const hub_state_t *state)
{
    (void)ctx;
    char line[64];

    format_time(line, sizeof(line), "%Y-%m-%d %H:%M:%S");
    printf("%s", line);
    format_ip(line, sizeof(line), state);
    printf(" | %s", line);

    for (size_t i = 0; i < state->sensor_count; i++) {
        format_sensor(line, sizeof(line), &state->sensors[i]);
        printf(" | %s", line);
    }

    printf("\n");
    fflush(stdout);
}

static void console_destroy(void *ctx) { (void)ctx; }

static const display_ops_t console_ops = {
    .init = console_init,
    .clear = console_clear,
    .update = console_update,
    .destroy = console_destroy,
};

display_t *console_display_create(void)
{
    display_t *disp = calloc(1, sizeof(display_t));
    if (disp)
        disp->ops = &console_ops;

    return disp;
}
