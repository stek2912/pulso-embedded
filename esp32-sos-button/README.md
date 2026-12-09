# ESP32 SOS button → Home Assistant

SOS / call tasteri povezani na ESP32. ESP32 je povezan **samo USB kablom** na server
na kom radi Home Assistant. Nema WiFi-ja, Zigbee-ja ni MQTT brokera: Home Assistant
integracija čita USB serijski port direktno, a automatizacija šalje poruku na telefon.

```
taster ──3.3V──► ESP32 GPIO ──USB──► Home Assistant (sektronalert) ──► binary_sensor ──► automatizacija ──► notifikacija
```

## Sadržaj

```
firmware/esp32_sos_button/esp32_sos_button.ino     ← flešuješ na ESP32 (Arduino IDE)
home-assistant/custom_components/sektronalert/      ← kopiraš u Home Assistant
    manifest.json
    const.py
    __init__.py
    binary_sensor.py
```

## Hardver

- **Svi ulazi su `INPUT_PULLDOWN`, aktivni na HIGH.** Pin miruje na 0, a taster ga spaja na **3V3**.
- ⚠️ Na GPIO dovodi isključivo **+3.3V, nikad 5V**.
- Debounce: 50 ms.

| Koristi se (16 ulaza) | 4, 5, 13, 14, 16, 17, 18, 19, 21, 22, 23, 25, 26, 27, 32, 33 |
|---|---|

| Preskočeno | Zašto |
|---|---|
| 0, 2, 12, 15 | strapping pinovi - utiču na boot (GPIO12 na HIGH pri paljenju = ploča ne startuje) |
| 1, 3 | UART0 - USB serijska veza sa serverom |
| 6–11 | interni SPI flash |
| 34–39 | samo ulaz, nemaju interni pull-down - pin bi "lebdeo" i davao lažna okidanja |

Na ESP32-WROVER modulima GPIO 16 i 17 koristi PSRAM - tamo ih ne koristi.

Povezivanje jednog tastera:
```
3V3 ───[ taster ]─── GPIO 4
```

## Serijski protokol

115200 baud, svaka poruka se završava sa `\n`. Šalje se samo kad se stanje promeni:

```
B<pin>:1     ulaz aktivan (taster pritisnut)
B<pin>:0     ulaz neaktivan
```
Primer: `B4:1`, `B4:0`.

## 1. Flešovanje ESP32

1. Otvori `firmware/esp32_sos_button/esp32_sos_button.ino` u Arduino IDE.
2. Board: **ESP32 Dev Module** (ili tvoja ploča), izaberi port, **Upload**.
3. Provera: Serial Monitor na 115200, spoji GPIO 4 na 3V3 → `B4:1`, pusti → `B4:0`.
4. **Zatvori Serial Monitor** - serijski port može da drži samo jedan program.

## 2. Instalacija u Home Assistant

1. Kopiraj folder `sektronalert` u `/config/custom_components/` (File editor, Samba ili SSH add-on).
   Rezultat: `/config/custom_components/sektronalert/__init__.py` itd.
2. U `/config/configuration.yaml` dodaj:
   ```yaml
   sektronalert:
     serial_port: /dev/ttyUSB0   # ESP32 sa CP2102/CH340; vidi Settings → System → Hardware
     baudrate: 115200
   ```
3. **Restart** Home Assistant-a.
4. U Settings → Devices & Services → Entities pojavljuje se 16 entiteta
   `binary_sensor.sektronalert_esp32_modul_ulaz_gpio_4` ... (uključen = taster pritisnut).

Imena ulaza menjaš u `const.py` (`ENTITIES`) ili direktno u Home Assistant interfejsu (entitet → Settings → Name).

## 3. Notifikacija - primer automatizacije

Settings → Automations → Create → ⋮ → Edit in YAML. Zameni ime entiteta i `mobile_app_...` svojim:

```yaml
alias: SOS - Soba 102
triggers:
  - trigger: state
    entity_id: binary_sensor.sektronalert_esp32_modul_ulaz_gpio_4
    from: "off"
    to: "on"
actions:
  - action: notify.mobile_app_tvoj_telefon
    data:
      title: "SOS: Soba 102"
      message: "Poziv iz sobe 102"
      data:
        push:                       # iPhone: probija "Ne uznemiravaj"
          sound:
            name: default
            critical: 1
            volume: 1.0
        ttl: 0                      # Android: odmah, visok prioritet
        priority: high
        channel: sos_alarm
mode: single
```

- **iPhone:** Settings → Notifications → Home Assistant → uključi *Critical Alerts*.
- **Android:** jačinu i zvuk podešavaš na kanalu `sos_alarm` u podešavanjima notifikacija aplikacije
  (kanal se "zamrzne" kad se prvi put napravi; za promenu koristi novo ime kanala).
- Notifikacija ostaje na telefonu i kad se taster pusti - okidač je samo prelaz `off → on`.
- Najpouzdaniji dodatni kanal je fizička sirena (relej) - radi bez obzira na telefon.

## Rešavanje problema

| Problem | Rešenje |
|---|---|
| `Integration 'sektronalert' not found` | ime foldera = `domain` u `manifest.json` = ključ u `configuration.yaml` (sva tri `sektronalert`) |
| `baudrate is an invalid option` | ključ je `serial_port`, ne `port` |
| `No module named 'machine'` | u `custom_components` je zalutao MicroPython `main.py` - obriši ga i `__pycache__` |
| Ne postoji `/dev/ttyUSB0` | HA radi u VM-u → uključi USB passthrough (VirtualBox: Devices → USB → CP210x; VMware: Removable Devices) |
| Entiteti postoje, ali se ne menjaju | port drži drugi program (Serial Monitor, Thonny) - zatvori ga i restartuj HA |
| Lažna / dvostruka okidanja | pin bez pull-down otpornika ili na njega stiže 5V - koristi samo pinove iz tabele i 3V3 |
