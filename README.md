# DIY Force-Feedback Sim Racing Rig

A sim racing rig for PC games, based on a recycled hoverboard motor, which will simulate the force feedback. It will be equipped with a load-cell brake pedal as well as other pedals using Hall-effect sensors, a load-cell handbrake and a shifter. All of those parts are built to last as they use technologies like optical sensors, Hall effect and load-cells, which don't wear out with use.

![Prototype](docs/images/prototype.jpg)

## Current state

The sim rig is still in the prototype phase. I tested the motor with my scripts first. After that, I got working force feedback and inputs working in different driving games. It runs on an Arduino Pro Micro with prebuilt firmware, which I plan on replacing with my own. I have established a wireless connection between two ESP32 boards using ESP-NOW protocol, which will be used inside the wheel itself for quick and easy control. 

I have made CAD models of the base around the motor and the wheel, which I will be remodeling to better fit my preferences. Also I am currently collecting parts for this project but at the same time working with what I have. Right now I am testing the optical encoder to replace the steering potentiometer with a much more precise and faster solution.

![Encoder tester](docs/images/encoder_tester.jpg)
*Encoder tester: Pro Micro reading the optical encoder and showing the count on a 7-segment display*

## Repository contents

```
firmware/
  encoder_display/     encoder counter with a 7-segment display
  encoder_lpi_test/    measures the encoder code strip's resolution
  motor_controller/    speed, direction, brake and stop signals for the motor driver
  wireless_sender/     ESP32: reads an analog input and sends it over ESP-NOW
  wireless_receiver/   ESP32: receives and prints the value
  mac_finder/          ESP32: prints its MAC address, needed by the sender
  pc_input_test/       Pro Micro: sends a key press to the PC
  esp_wifi_test/       ESP32: Wi-Fi web server test
cad/
  Rama_v.2.f3z         frame, version 2
  Wheel_v.1.f3d        wheel, version 1
docs/
  pinout.md
  images/              photos of the prototype
  
```

Pin assignments for every sketch are in [docs/pinout.md](docs/pinout.md).
`esp_wifi_test` requires an `arduino_secrets.h` file with Wi-Fi credentials. Copy
`arduino_secrets.example.h` and fill in your own values.

## Roadmap

Wheel
- [x] Force feedback working in games
- [x] Wireless link between two ESP32s
- [x] First CAD models of the frame and wheel
- [ ] Add an encoder mount to the 3D model
- [ ] Complete the encoder measurements and use it for steering
- [ ] Replace the motor driver
- [ ] Redesign the wheel
- [ ] Add a quick release
- [ ] Have the frame manufactured in metal
- [ ] Write custom FFB firmware to replace the prebuilt one

Pedals, handbrake and shifter
- [ ] Model the parts in Fusion 360
- [ ] Integrate the load cells and HX711 amplifiers for the brake pedal and handbrake
- [ ] Write firmware so all controls appear to the PC as one device

Integration
- [ ] Combine all components into one working rig

## Future ideas

- A seat from a real car, possibly with motorised movement

## Credits

Force feedback firmware: [ranenbg/Arduino-FFB-wheel](https://github.com/ranenbg/Arduino-FFB-wheel)
