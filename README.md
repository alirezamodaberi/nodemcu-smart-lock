# NodeMCU (ESP8266) + Android Smart Door Lock

A smart door lock project consisting of two parts:

1. **ESP8266 firmware** — a small HTTP server that controls a relay on **D3**
   (GPIO0) to lock/unlock a door.
2. **Android app (B4A)** — a WebView-based client that sends HTTP requests to
   the ESP8266 to open or close the lock, protected by a password.

![Circuit Schematic](schematic.PNG)
*Figure 1: ESP8266 + relay wiring and Android app overview*

## Features

- ESP8266 runs a lightweight HTTP server on **port 80**
- Relay control on **D3 (GPIO0)**: `/OPEN` → LOW, `/CLOSE` → HIGH
- Simple HTML home page listing `/OPEN`, `/CLOSE`, and `/1`–`/11` links
- Android app (B4A) with a password field and an **Enter** button
- Password-protected action: correct password → `/OPEN`, wrong password → `/CLOSE`
- 2-second auto-close timer in the app sends `/CLOSE` after a valid unlock

## Hardware Requirements

- **NodeMCU (ESP8266)** board
- 1-channel relay module (Active-Low typical) + door lock solenoid
- 5 V power supply for relay/lock
- Jumper wires, breadboard
- Android phone (for the B4A app)
- Optional: push button, buzzer

## Pinout

| NodeMCU Pin | GPIO | Function                         |
|-------------|------|----------------------------------|
| D3          | GPIO0| Relay control (see Behavior)     |
| D4          | GPIO2| (free)                           |
| 3V3 / GND   | —    | Power                            |

> ⚠️ **D3 = GPIO0 is a boot-mode pin.** If D3 is LOW at reset, the ESP8266
> enters flash-boot mode instead of running the sketch. Add a pull-up (10 kΩ
> to 3.3 V) or move the relay to a non-boot GPIO (e.g. D1/GPIO5).

## Network Configuration

The ESP8266 connects to the phone's hotspot (STA mode):

| Parameter | Value             |
|-----------|-------------------|
| SSID      | `AA`              |
| Password  | `0123456789`      |
| Local IP  | `192.168.43.58`   |
| Gateway   | `192.168.1.1`     |
| Subnet    | `255.255.0.0`     |

> 💡 `192.168.43.x` is the default Android hotspot subnet; the phone is
> usually `192.168.43.1`. The gateway in the code (`192.168.1.1`) is inside
> `/16` so local communication works, but for correctness set it to
> `192.168.43.1`.

## HTTP API

| Endpoint  | Method | Action                    | Relay (D3) |
|-----------|--------|---------------------------|------------|
| `/`       | GET    | HTML control page         | —          |
| `/OPEN`   | GET    | Open command              | LOW (0)    |
| `/CLOSE`  | GET    | Close command             | HIGH (1)   |
| `/1`–`/11`| GET    | Listed in HTML, not handled → 404 | — |

## Behavior / Logic

### ESP8266
```
/OPEN  -> digitalWrite(D3, 0) -> respond 204
/CLOSE -> digitalWrite(D3, 1) -> respond 204
/      -> respond 200 with HTML page
```

### Android app (B4A)
```
enter_Click:
    if password == "abc123":
        WebView.LoadUrl("http://192.168.43.58/OPEN")
        timer.Enabled = true          # fires after 2000 ms
    else:
        WebView.LoadUrl("http://192.168.43.58/CLOSE")

timer_Tick:
    WebView.LoadUrl("http://192.168.43.58/CLOSE")
    timer.Enabled = false
```

- **Correct password** → `/OPEN` immediately, then `/CLOSE` after 2 s
  (momentary unlock).
- **Wrong password** → `/CLOSE` immediately.
- **Relay polarity**: `/OPEN` drives D3 LOW; if your relay module is
  active-low, this energizes the relay. Verify against your module.

## Build & Flash

### ESP8266
1. Open `arduino/arduino.ino` in **Arduino IDE**.
2. Select **Board: NodeMCU 1.0 (ESP-12E Module)** and the correct port.
3. Install the `ESP8266` board package if not already installed.
4. Click **Upload**.

### Android (B4A)
1. Open the `lock_app/` project in **Basic4Android (B4A)**.
2. Build and install the APK on your phone.
3. Connect the phone to the same hotspot the ESP8266 joins.
4. Enter the password and press **Enter**.

## Project Structure

```
arduino/arduino.ino    ESP8266 firmware (HTTP server + relay)
lock_app/a.b4a         B4A Android project (main module)
lock_app/Files/a.bal         B4A layout file (loaded by Activity.LoadLayout("a"))
schematic.PNG     Circuit schematic
```

## Notes & Known Issues

- **Hard-coded password**: `abc123` is embedded in the APK and not verified
  by the ESP8266. Anyone on the same network can call `/OPEN` directly. Add
  authentication (e.g. token, HTTP Basic Auth, or a shared secret) on the
  ESP side.
- **Plain HTTP**: traffic is unencrypted. Acceptable on a local hotspot, but
  do not expose the ESP8266 to the internet without HTTPS or a reverse proxy.
- **`D3` (GPIO0) is a boot pin**: pulling it LOW at reset puts the ESP in
  flash mode. Use a pull-up or move the relay to a non-boot GPIO.
- **Unregistered routes**: `/1`–`/11` appear in the HTML page but no
  `server.on(...)` handlers are registered, so they return 404.
- **`WiFi.config` before `WiFi.begin`**: currently `WiFi.begin` is called
  first. Reorder to `WiFi.config(...)` then `WiFi.begin(...)` for
  deterministic IP assignment.
- **Gateway mismatch**: `192.168.1.1` vs. local `192.168.43.58` — works
  inside `/16` but should be `192.168.43.1` for clarity.
- **No feedback**: the Android app does not read the response body (204 No
  Content), so it cannot confirm the door state.

## License

This project is licensed under the MIT License — see [LICENSE](LICENSE).

## Author

- Alireza Modaberi — [GitHub Profile](https://github.com/alirezamodaberi)
