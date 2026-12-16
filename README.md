# 🚆 Railway Crack Detection Rover

A rover that runs on the railway track and checks the rail for cracks using two methods:

- **Inner (internal) cracks:** detected with an **ultrasonic transducer**
- **Outer (surface) cracks:** detected with an **optical IR sensor** together with a **vibration sensor**
- **Location:** a **GPS** module marks where each crack is found, and an **ESP32** sends that location over **WiFi**

> **Project type:** college mini project, built as a team. [add: college name and year]
> **My role:** the interface between hardware and software
> **Status:** prototype. We started with an idea and built a small working unit to prove it.

<!-- Add a photo or GIF of the rover on the track here: ![Rover on track](images/rover.jpg) -->

---

## Why this project

Cracks in railway tracks are hard to spot by eye, and internal cracks cannot be seen at all. A rover that scans the track automatically can find problems earlier and reduce the risk of accidents. Knowing exactly where a crack is lets maintenance crews go straight to it.

## How it works

![System block diagram](docs/system_block_diagram.png)

*Block diagram by Libi Varma. [Open the PDF version](docs/system_block_diagram.pdf).*

The Pico is the main controller. It reads the sensors and the GPS, drives the two motors through an L298N motor driver, and passes crack alerts with their location to the ESP32 over UART. The ESP32 sends them over WiFi to the remote monitoring app.

| Crack type | Sensor | Idea |
|---|---|---|
| **Inner (internal)** | Ultrasonic transducer | A crack inside the rail changes how the ultrasonic signal travels and returns compared with sound rail |
| **Outer (surface)** | Optical IR sensor | A surface crack changes the reflected IR signal as the rover passes over it |
| **Outer (surface)** | Vibration sensor | The rover vibrates differently when it crosses a crack or a rough joint, which confirms the IR reading |

Using two methods on the surface lets one sensor back up the other.

**Locating the crack:** when a crack is detected, the Pico reads the position from the GPS module and sends the crack type and location to the ESP32 over UART. The ESP32 sends it over WiFi, so the crack can be found again later.

## Hardware

- Rover chassis with wheels designed to run on the rail track
- **L298N motor driver** and two **12 V motors** (left and right). Speed is not controlled: the enable pins are tied high
- Ultrasonic transducer and its driver circuit
- Optical IR sensor
- Vibration sensor
- GPS module (UART to the Pico), to mark the location of each crack
- **Raspberry Pi Pico** as the main controller
- **ESP32** for communication (receives alerts from the Pico over UART and sends them over WiFi)
- **12 V lithium-ion battery pack**, with a buck converter (12 V to 5 V) that powers the Pico and ESP32
- **Receiving app** that shows the live crack alerts and GPS locations (see `app/`)

## Example code

Simplified example code that shows how the pieces talk to each other. It is for illustration and is not the exact project code.

| File | What it does |
|---|---|
| `firmware/esp32_sender/esp32_sender.ino` | ESP32 receives a crack message from the Pico over UART (type and GPS position) and sends it over WiFi |
| `app/receiver.py` | Small web app that receives the crack data and shows it live, with a map link for each location |

**Try the receiving app:**

```bash
cd app
pip install -r requirements.txt
python receiver.py
```

Open `http://<your-computer-ip>:5000` in a browser, then set that address in `SERVER_URL` in the ESP32 sketch.

**Message sent by the ESP32:**

```json
{ "type": "INNER", "lat": 11.016800, "lon": 76.955800 }
```

## Testing status

This is a **proof-of-concept prototype**. It has **not** been tested on a real railway track, so there are no accuracy figures yet. The aim of the project was to show that the idea can work and to build a small unit that combines the sensors, the location marking and the live data link.

## Limitations and future work

- **No speed controller:** the rover's speed cannot be adjusted while scanning
- **No camera:** there is no clear visual view of the crack, so a detection cannot be confirmed by eye

**Future work**

- Test each sensor on a metal sample with a known crack or gap and record how often it is detected
- Test the rover on a model or real track
- Add a speed controller so the rover can slow down for a closer scan
- Add a camera for a clear view of each crack

## Repo contents

```text
README.md      this overview
docs/          block diagram, circuit diagram, project report (add yours)
firmware/      example ESP32 sender code (add your own project code)
app/           example live receiving app
images/        photos and demo GIFs of the rover (add yours)
```

## Team

| Member | Contribution |
|---|---|
| **Vibin** ([@VIBINKRISHOTH](https://github.com/VIBINKRISHOTH)) | Interface between hardware and software |
| **Mohammed Saajith** | Research |
| **Pranesh** | Hardware connections |
| **Libi Varma** | Block diagram and circuit diagram |
