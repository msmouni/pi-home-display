#ifndef DISPLAY_FORMAT_H
#define DISPLAY_FORMAT_H

#include "hub_client.h"

/* Texts shared by the displays. All of them are truncated to size. */

/* format: see strftime() */
void format_time(char *out, size_t size, const char *format);
void format_ip(char *out, size_t size, const hub_state_t *state);

/* Name and values of a sensor, shortening the name for the values to fit in size */
void format_sensor(char *out, size_t size, const hub_sensor_t *sensor);

#endif /* DISPLAY_FORMAT_H */
