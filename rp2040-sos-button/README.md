# RP2040 (Raspberry Pi Pico) SOS button → Home Assistant

Ista ideja kao [`esp32-sos-button`](../esp32-sos-button/), samo na Raspberry Pi Pico (RP2040)
sa **MicroPython-om**. Pico je povezan samo USB kablom na server sa Home Assistant-om;
integracija `picoulaz` čita USB serijski port direktno, bez MQTT brokera.

```
taster ──3.3V──► Pico GP pin ──USB──► Home Assistant (picoulaz) ──► binary_sensor ──► automatizacija ──► notifikacija
```

## Sadržaj

```
firmware/main.py                                   ← ide NA PICO (MicroPython)
home-assistant/custom_components/picoulaz/         ← ide u Home Assistant
    manifest.json
    const.py
    __init__.py
    binary_sensor.py
```

⚠️ `main.py` ide **samo na Pico**, a 4 fajla **samo u Home Assistant**. Ako `main.py` završi u
`custom_components`, HA javlja `No module named 'machine'`.

## Hardver

- **Svi ulazi su `PULL_DOWN`, aktivni na HIGH.** Pin miruje na 0, a taster ga spaja na **3V3(OUT)** (fizički pin 36).
- ⚠️ Na GP pinove dovodi isključivo **+3.3V sa 3V3(OUT), nikad VBUS ili VSYS (5V)**.
- Debounce: 50 ms.
- Ugrađeni LED kratko bljesne na svakih 5 s = "heartbeat", znak da program radi.

| Koristi se (26 ulaza) | GP0–GP22, GP26, GP27, GP28 |
|---|---|

| Preskočeno | Zašto |
|---|---|
| GP23 | interno: upravljanje napajanjem (SMPS) |
| GP24 | interno: detekcija VBUS-a |
| GP25 | interno: ugrađeni LED (koristi ga heartbeat) |
| GP29 | interno: merenje VSYS napona |

Na Pico W pinovi GP23, GP24, GP25 i GP29 povezani su na WiFi čip - i tamo ih ne koristimo.

Povezivanje jednog tastera:
```
3V3(OUT) ───[ taster ]─── GP0
```

## Serijski protokol

Isti kao kod ESP32. Pico šalje preko USB-a (MicroPython `print`), samo kad se stanje promeni:

```
B<pin>:1     ulaz aktivan (taster pritisnut)
B<pin>:0     ulaz neaktivan
```
Primer: `B0:1`, `B0:0`.

## 1. MicroPython i firmware na Pico

1. Drži taster **BOOTSEL** i uključi Pico u USB → pojavi se disk `RPI-RP2`.
2. Prevuci na njega MicroPython `.uf2` za svoju ploču (micropython.org → Download → Raspberry Pi Pico / Pico W).
   Pico se restartuje.
3. U **Thonny**: Tools → Options → Interpreter → *MicroPython (Raspberry Pi Pico)*.
4. Otvori `firmware/main.py` → File → Save as → **Raspberry Pi Pico** → ime **`main.py`**.
   (Ime mora biti `main.py` da bi se pokretao sam pri svakom paljenju.)
5. Provera u Thonny konzoli: spoji GP0 na 3V3(OUT) → `B0:1`, pusti → `B0:0`.
6. **Zatvori Thonny** (ili Stop/Disconnect) - serijski port može da drži samo jedan program.

## 2. Instalacija u Home Assistant

1. Kopiraj folder `picoulaz` u `/config/custom_components/`.
2. U `/config/configuration.yaml` dodaj:
   ```yaml
   picoulaz:
     serial_port: /dev/ttyACM0   # Pico ima native USB → ttyACM0 (ne ttyUSB0)
     baudrate: 115200
   ```
3. **Restart** Home Assistant-a.
4. Pojavljuje se 26 entiteta `binary_sensor.pico_ulazni_modul_ulaz_gp0` ... (uključen = taster pritisnut).

Imena ulaza menjaš u `const.py` (`ENTITIES`) ili u Home Assistant interfejsu.

ESP32 (`sektronalert`) i Pico (`picoulaz`) mogu da rade **istovremeno** u istom HA:
različiti su domeni, a svaki ima svoj port (`/dev/ttyUSB0` i `/dev/ttyACM0`).

## 3. Notifikacija

Ista automatizacija kao u [`esp32-sos-button`](../esp32-sos-button/README.md#3-notifikacija---primer-automatizacije),
samo sa Pico entitetom, npr. `binary_sensor.pico_ulazni_modul_ulaz_gp0`.

## Rešavanje problema

| Problem | Rešenje |
|---|---|
| `Integration 'picoulaz' not found` | ime foldera = `domain` u `manifest.json` = ključ u `configuration.yaml` (sva tri `picoulaz`) |
| `No module named 'machine'` | `main.py` je završio u HA `custom_components` - obriši ga i `__pycache__` |
| Ne postoji `/dev/ttyACM0` | HA radi u VM-u → USB passthrough za Pico (VirtualBox: Devices → USB → Raspberry Pi Pico) |
| Entiteti postoje, ali se ne menjaju | Thonny drži port - zatvori ga i restartuj HA |
| LED ne trepće | `main.py` nije snimljen na Pico pod tim imenom, ili MicroPython nije instaliran |
| `ValueError` za `Pin("LED")` | ploča nije Pico/Pico W (druga RP2040 ploča) - LED je na drugom pinu ili ga nema |
