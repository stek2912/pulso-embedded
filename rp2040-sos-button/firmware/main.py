# Firmware (Raspberry Pi Pico, ULAZI) - MicroPython
# Pull-down: pin miruje na 0, +3.3V aktivira.
# Salje: B<pin>:1 / B<pin>:0
# Ugradjeni LED bljesne na svakih 5s = "heartbeat" (znak da program radi).
# VAZNO: +3.3V sa pina 3V3(OUT), NIKAD VBUS/VSYS (5V).

from machine import Pin
import utime

PINS = [0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 26, 27, 28]
DEBOUNCE_MS = 50

pins = {}
raw = {}
stab = {}
tch = {}
for gp in PINS:
    pins[gp] = Pin(gp, Pin.IN, Pin.PULL_DOWN)
    raw[gp] = 0
    stab[gp] = 0
    tch[gp] = utime.ticks_ms()

# Ugradjeni LED (na Pico-u je "LED", na Pico W koristi se isto ime)
led = Pin("LED", Pin.OUT)
led.value(0)
led_on = False
led_tch = utime.ticks_ms()
HEARTBEAT_MS = 5000   # na svakih 5s
BLINK_MS = 100        # koliko dugo svetli

while True:
    now = utime.ticks_ms()

    # --- heartbeat LED (bez blokiranja petlje) ---
    if not led_on and utime.ticks_diff(now, led_tch) > HEARTBEAT_MS:
        led.value(1)
        led_on = True
        led_tch = now
    elif led_on and utime.ticks_diff(now, led_tch) > BLINK_MS:
        led.value(0)
        led_on = False
        led_tch = now

    # --- citanje ulaza ---
    for gp in PINS:
        r = pins[gp].value()
        if r != raw[gp]:
            raw[gp] = r
            tch[gp] = now
        if r != stab[gp] and utime.ticks_diff(now, tch[gp]) > DEBOUNCE_MS:
            stab[gp] = r
            active = r
            print("B{}:{}".format(gp, active))

    utime.sleep_ms(5)
