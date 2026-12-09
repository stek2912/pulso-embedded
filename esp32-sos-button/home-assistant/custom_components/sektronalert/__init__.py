"""SektronAlert (ESP32 Input) - direktna USB serijska veza, samo citanje (bez MQTT brokera)."""
import asyncio
import logging

import serial_asyncio
import voluptuous as vol

import homeassistant.helpers.config_validation as cv
from homeassistant.core import HomeAssistant
from homeassistant.helpers.discovery import async_load_platform
from homeassistant.helpers.typing import ConfigType

from .const import DOMAIN, ENTITIES, DEFAULT_PORT, DEFAULT_BAUD, PROTOCOL_PREFIX

_LOGGER = logging.getLogger(__name__)

CONFIG_SCHEMA = vol.Schema(
    {
        DOMAIN: vol.Schema(
            {
                vol.Optional("serial_port", default=DEFAULT_PORT): cv.string,
                vol.Optional("baudrate", default=DEFAULT_BAUD): cv.positive_int,
            }
        )
    },
    extra=vol.ALLOW_EXTRA,
)


async def async_setup(hass: HomeAssistant, config: ConfigType) -> bool:
    conf = config.get(DOMAIN)
    if conf is None:
        return True

    hub = Hub(hass, conf["serial_port"], conf["baudrate"])
    hass.data[DOMAIN] = hub
    hub.start()

    hass.async_create_task(
        async_load_platform(hass, "binary_sensor", DOMAIN, {}, config)
    )
    return True


class Hub:
    """Cita serijski port i drzi stanje svakog ulaza (protokol <prefix><n>:<0|1>)."""

    def __init__(self, hass: HomeAssistant, port: str, baud: int) -> None:
        self.hass = hass
        self.port = port
        self.baud = baud
        self._states = {n: False for n in ENTITIES}
        self._entities = {}

    def start(self) -> None:
        # Cuvamo referencu na task; bez ovoga ga garbage collector ugasi
        # ("Task was destroyed but it is pending") pa se port nikad ne cita.
        self._task = self.hass.loop.create_task(self._run())

    async def _run(self) -> None:
        while True:
            try:
                reader, _writer = await serial_asyncio.open_serial_connection(
                    url=self.port, baudrate=self.baud
                )
                _LOGGER.info("%s povezan na %s @ %s", DOMAIN, self.port, self.baud)
                while True:
                    raw = await reader.readline()
                    if not raw:
                        raise ConnectionError("port zatvoren")
                    self._handle_line(raw.decode(errors="ignore").strip())
            except Exception as err:  # noqa: BLE001
                _LOGGER.warning("Serijska greska (%s). Ponovni pokusaj za 5s.", err)
                await asyncio.sleep(5)

    def _handle_line(self, text: str) -> None:
        if not (text.startswith(PROTOCOL_PREFIX) and ":" in text):
            return
        idx_str, val_str = text[len(PROTOCOL_PREFIX):].split(":", 1)
        try:
            n = int(idx_str)
        except ValueError:
            return
        if n in self._states and val_str in ("0", "1"):
            self._states[n] = val_str == "1"
            entity = self._entities.get(n)
            if entity is not None:
                entity.async_write_ha_state()

    def is_on(self, n: int) -> bool:
        return self._states.get(n, False)

    def register(self, n: int, entity) -> None:
        self._entities[n] = entity
