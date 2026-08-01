# Pi-Home Display

Pi-Home Display provides local physical displays for the Pi-Home system.

It supports **SSD1306 128×32 OLED** displays over I²C, **HD44780 16×2 LCD** displays, and **Lafvin SPI displays**.

It uses the common display model provided by [pi-home-utils](https://github.com/msmouni/pi-home-utils). For the Lafvin display, it communicates with [pi-home-lafvin-ui](https://github.com/msmouni/pi-home-lafvin-ui) through a **UNIX socket**.
