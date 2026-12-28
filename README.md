# Pi-Home Display

Shows the state of the [Pi-Home](https://github.com/msmouni/pi-home-os) system on a small I²C display:

- `oled`: **SSD1306 128×32 OLED**
- `lcd`: **HD44780 16×2 LCD**, with a PCF8574 backpack

The data comes from [pi-home-hub](https://github.com/msmouni/pi-home-hub), through the client provided by [pi-home-utils](https://github.com/msmouni/pi-home-utils). The Lafvin display is handled by [pi-home-lafvin-ui](https://github.com/msmouni/pi-home-lafvin-ui).

```sh
git submodule update --init
make                                  # cross-compiles with aarch64-linux-gnu-gcc
make CC=gcc                           # for linux host machine
build/bin/pi-home-display -t oled     # -b: I²C bus, -s: socket of the hub
build/bin/pi-home-display -t console  # prints to the terminal, no display needed
```
