#include <errno.h>
#include <getopt.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "display/display.h"
#include "hub_client.h"
#include "i2c.h"

#define DEFAULT_I2C_BUS "/dev/i2c-1"

static volatile sig_atomic_t keep_running = 1;

static void handle_signal(int signal)
{
    (void)signal;
    keep_running = 0;
}

static void usage(const char *program)
{
    fprintf(stderr,
            "Usage: %s -t oled|lcd|console [-b i2c_bus] [-s hub_socket]\n"
            "Defaults: %s, %s\n",
            program, DEFAULT_I2C_BUS, HUB_SOCKET_PATH);
}

/* Time left before the clock changes */
static int ms_to_next_second(void)
{
    struct timespec now;
    clock_gettime(CLOCK_REALTIME, &now);

    return 1000 - (int)(now.tv_nsec / 1000000);
}

int main(int argc, char **argv)
{
    const char *type = NULL;
    char *bus_path = DEFAULT_I2C_BUS;
    const char *socket_path = HUB_SOCKET_PATH;
    int opt;

    while ((opt = getopt(argc, argv, "t:b:s:")) != -1) {
        switch (opt) {
        case 't':
            type = optarg;
            break;
        case 'b':
            bus_path = optarg;
            break;
        case 's':
            socket_path = optarg;
            break;
        default:
            usage(argv[0]);
            return EXIT_FAILURE;
        }
    }
    if (!type) {
        usage(argv[0]);
        return EXIT_FAILURE;
    }

    /* Without SA_RESTART, for the signals to interrupt the wait */
    struct sigaction action = {.sa_handler = handle_signal};
    sigaction(SIGINT, &action, NULL);
    sigaction(SIGTERM, &action, NULL);

    int res = EXIT_FAILURE;
    struct I2cBus *bus = NULL;
    display_t *display = NULL;
    hub_client_t *hub = NULL;

    if (strcmp(type, "console") != 0) {
        bus = i2c_init(bus_path);
        if (!bus) {
            fprintf(stderr, "Failed to open the I2C bus %s\n", bus_path);
            goto cleanup;
        }
    }

    display = display_create(type, bus);
    if (!display) {
        fprintf(stderr, "Failed to create the display '%s'\n", type);
        usage(argv[0]);
        goto cleanup;
    }
    if (display_init(display) != 0) {
        fprintf(stderr, "Failed to initialize the display\n");
        goto cleanup;
    }

    hub = hub_client_create(socket_path);
    if (!hub)
        goto cleanup;

    time_t displayed = 0;
    while (keep_running) {
        hub_client_poll(hub, ms_to_next_second());

        /* Changes are shown with the next second */
        time_t now = time(NULL);
        if (now != displayed) {
            displayed = now;
            display_update(display, hub_client_state(hub));
        }
    }

    display_clear(display);
    res = EXIT_SUCCESS;

cleanup:
    hub_client_destroy(hub);
    display_destroy(display);
    if (bus)
        i2c_close(bus);

    return res;
}
