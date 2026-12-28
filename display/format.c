#include "format.h"

#include <math.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

void format_time(char *out, size_t size, const char *format)
{
    time_t now = time(NULL);
    struct tm timeinfo;

    localtime_r(&now, &timeinfo);
    if (strftime(out, size, format, &timeinfo) == 0)
        out[0] = '\0';
}

void format_ip(char *out, size_t size, const hub_state_t *state)
{
    if (!state->system.valid)
        snprintf(out, size, "No data");
    else
        snprintf(out, size, "IP:%s", state->system.ip[0] ? state->system.ip : "no link");
}

static void append(char *out, size_t size, const char *format, double value)
{
    size_t len = strlen(out);

    if (!isnan(value))
        snprintf(out + len, size - len, format, value);
}

void format_sensor(char *out, size_t size, const hub_sensor_t *sensor)
{
    char values[48] = "";

    if (sensor->online) {
        append(values, sizeof(values), " %.1fC", sensor->temperature);
        append(values, sizeof(values), " %.0f%%", sensor->humidity);
        append(values, sizeof(values), " %.0fhPa", sensor->pressure);
    } else {
        snprintf(values, sizeof(values), " offline");
    }

    size_t values_len = strlen(values);
    int name_size = values_len + 1 < size ? (int)(size - values_len - 1) : 0;

    snprintf(out, size, "%.*s%s", name_size, sensor->name, values);
}
