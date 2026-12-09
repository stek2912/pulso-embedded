DOMAIN = "sektronalert"
DEFAULT_PORT = "/dev/ttyUSB0"
DEFAULT_BAUD = 115200
PROTOCOL_PREFIX = "B"

DEVICE_NAME = "SektronAlert ESP32 Modul"
MANUFACTURER = "SektronAlert"
MODEL = "ESP32 v1"
DEVICE_IDENTIFIER = "esp32_alert_01"

# indeks (iz serijskog protokola) -> ime entiteta u Home Assistant-u
ENTITIES = {
    4: "Ulaz GPIO 4",
    5: "Ulaz GPIO 5",
    13: "Ulaz GPIO 13",
    14: "Ulaz GPIO 14",
    16: "Ulaz GPIO 16",
    17: "Ulaz GPIO 17",
    18: "Ulaz GPIO 18",
    19: "Ulaz GPIO 19",
    21: "Ulaz GPIO 21",
    22: "Ulaz GPIO 22",
    23: "Ulaz GPIO 23",
    25: "Ulaz GPIO 25",
    26: "Ulaz GPIO 26",
    27: "Ulaz GPIO 27",
    32: "Ulaz GPIO 32",
    33: "Ulaz GPIO 33",
}
