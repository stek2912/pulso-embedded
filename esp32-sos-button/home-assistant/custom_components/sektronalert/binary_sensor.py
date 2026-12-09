"""Binary sensor entiteti generisani iz sektronalert integracije."""
from homeassistant.components.binary_sensor import BinarySensorEntity
from homeassistant.core import HomeAssistant
from homeassistant.helpers.entity_platform import AddEntitiesCallback

from .const import DOMAIN, ENTITIES, DEVICE_NAME, MANUFACTURER, MODEL, DEVICE_IDENTIFIER


async def async_setup_platform(
    hass: HomeAssistant,
    config,
    async_add_entities: AddEntitiesCallback,
    discovery_info=None,
) -> None:
    if discovery_info is None:
        return
    hub = hass.data[DOMAIN]
    async_add_entities([DeviceBinarySensor(hub, n, name) for n, name in ENTITIES.items()])


class DeviceBinarySensor(BinarySensorEntity):
    _attr_has_entity_name = True

    def __init__(self, hub, n: int, name: str) -> None:
        self._hub = hub
        self._n = n
        self._attr_name = name
        self._attr_unique_id = f"{DOMAIN}_{n}"
        hub.register(n, self)

    @property
    def is_on(self) -> bool:
        return self._hub.is_on(self._n)

    @property
    def device_info(self):
        return {
            "identifiers": {(DOMAIN, DEVICE_IDENTIFIER)},
            "name": DEVICE_NAME,
            "manufacturer": MANUFACTURER,
            "model": MODEL,
        }
