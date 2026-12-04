# BOT Sense

BOT Sense is a 14-channel IR line follower sensor array by [BOT Engineers](https://botengineersbd.com/products/bot-sense). Fourteen reflective IR sensors sit along a wide, curved board, and an on-board 16-channel analog multiplexer puts all of them on one signal pin, selected with 4 digital lines. It runs on 5V or 3.3V.

## Wiring

| BOT Sense | Arduino Uno/Nano | Notes |
|---|---|---|
| VCC | 5V | Use 3.3V on ESP32/STM32 boards |
| GND | GND | |
| S0, S1, S2, S3 | D4, D5, D6, D7 | Any four digital pins |
| SIG | A0 | Any analog input |

Power BOT Sense from the same voltage as your board's logic, so the sensor output stays within its ADC range.

## Example

[`examples/BOTSenseExample/BOTSenseExample.ino`](examples/BOTSenseExample/BOTSenseExample.ino) reads all 14 sensors, calibrates them for 5 seconds while you sweep the board across the line, then prints the line position on the Serial Monitor at 115200 baud:

- `0` = line under the far-left sensor
- `6500` = line centred
- `13000` = line under the far-right sensor
- `Line lost` = no sensor sees the line

Feed the position into a PID controller to steer your robot. Change `S_PINS` and `SIG_PIN` to match your wiring.

## License

MIT
