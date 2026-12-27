# Hardware platform and component specifications

This guide separates two kinds of information:

- **Datasheet specification:** published capability of the named part or board.
- **Thesis build record:** the quantity, connection, or setting recorded for this project.

Where the thesis does not identify a manufacturer or exact module variant, the model-specific specification is intentionally left open. Board-level breakouts can have different regulators and pin-level voltage requirements from the sensor IC itself.

## System overview

The hardware chapter describes a glove carrying four flex sensors, an Arduino Uno, an accelerometer, and an HC-05 Bluetooth module. It describes the flex sensors as voltage dividers and the accelerometer on the Uno I²C pins. The supplied sketch, however, reads the ADXL345 and does not read flex-sensor analog inputs. See [technical notes](technical-notes.md) for the code behavior and source inconsistencies.

## Components

### Arduino Uno

**Role in the project:** Main controller for the wearable prototype. The thesis names an Arduino Uno but does not specify the exact Uno revision or a clone manufacturer.

**Reference board specifications:** The official Uno R3 is based on the ATmega328P, runs at 16 MHz, and provides 14 digital I/O pins (six with PWM) and six analog inputs. Its I²C signals are on A4/SDA and A5/SCL. These are reference Uno R3 specifications; the thesis does not identify its precise board revision.

**Project record:** The implementation uses Arduino code, starts USB serial communication at 9600 baud, and describes I²C wiring on A4/A5. The sketch also assigns Bluetooth software serial to pins 0 and 1, which are the Uno hardware UART pins; see the wiring caution below.

**Datasheet:** [Arduino Uno R3 documentation and datasheet](https://docs.arduino.cc/hardware/uno-rev3/)

### ADXL345 three-axis accelerometer

**Role in the project:** Provides x, y, and z acceleration values used by the threshold rules in the included sketch.

**Datasheet specifications:** The ADXL345 is a digital three-axis accelerometer with selectable ±2 g, ±4 g, ±8 g, and ±16 g ranges. It supports I²C and SPI; at ±16 g it offers up to 13-bit resolution. The sensor IC supply range is 2.0–3.6 V. This is the IC specification; the thesis does not identify the breakout board, so its board input-voltage limits cannot be inferred from the chip datasheet.

**Project record:** The sketch includes `Adafruit_ADXL345_U.h`, initializes an ADXL345 object, reads `event.acceleration.x/y/z`, and applies fixed thresholds. The thesis does not record a selected measurement range, sample rate, calibration method, or mounting-axis calibration.

**Datasheet:** [Analog Devices ADXL345 datasheet](https://www.analog.com/media/en/technical-documentation/data-sheets/adxl345.pdf)

### Flex sensors — four units

**Role in the project:** The thesis describes four sensors placed along the glove fingers to detect bending.

**Datasheet specifications:** The sensor manufacturer and part number are not provided in the thesis, so resistance range, bend life, dimensions, and bend characteristics cannot be stated reliably here.

**Project record:** Four flex sensors are listed. The hardware text describes each as part of a voltage-divider arrangement, with a 1 kΩ resistor and an Arduino analog input. The sketch in this repository does not read any flex-sensor input, so their circuit is documented as described hardware rather than as verified working code.

**Datasheet:** Not available until the exact sensor make/model is identified.

### HC-05 Bluetooth serial module

**Role in the project:** Wireless serial link for sending the detected label from the glove to a paired device.

**Datasheet specifications:** “HC-05” modules are sold in different carrier-board variants. The thesis does not identify the manufacturer or board revision, so supply voltage, logic-level tolerance, antenna details, and radio specifications should be taken from the exact board’s documentation rather than generalized from a different HC-05 breakout.

**Project record:** The thesis names an HC-05. The sketch starts its Bluetooth serial stream at 9600 baud and sends the output label as text. It declares `SoftwareSerial bluetooth(0, 1)`; on a standard Uno these pins are also used by USB hardware Serial, so the wiring and serial arrangement need review before hardware reproduction.

**Datasheet:** Exact module documentation is not identifiable from the thesis. Confirm the breakout marking before using a module-specific datasheet.

### Glove, wiring, and 1 kΩ resistors

**Role in the project:** The glove is the wearable mounting surface. Wiring connects the sensors and controller; the thesis mentions a 1 kΩ resistor in each flex-sensor divider.

**Project record:** The thesis lists the glove, connecting wires, and four 1 kΩ resistors for the flex-sensor circuits. It does not provide resistor tolerance or power rating, connector part numbers, or a full verified schematic. No datasheet-level claims are made for these generic parts.

## Wiring and documentation checks

1. The sketch uses ADXL345 library calls, and you confirmed ADXL345 was the sensor used. One paragraph in the thesis instead says MPU6050; treat that as a documentation inconsistency.
2. For an Uno R3, I²C uses A4/SDA and A5/SCL. The thesis text labels the latter “SLR” in one place; the standard signal name is SCL.
3. The thesis shows the flex-sensor divider concept, but the sketch does not sample those sensors. A complete reproduction needs a matching schematic and flex-sensor acquisition code.
4. The sketch’s SoftwareSerial pins 0 and 1 overlap the Uno’s hardware Serial pins. Confirm the actual board and intended UART pins before running it.
5. The exact flex-sensor model and HC-05 breakout are not recorded. Verify markings on the physical components before applying model-specific electrical limits.

## Sources

- Arduino, [Uno R3 hardware documentation](https://docs.arduino.cc/hardware/uno-rev3/)
- Analog Devices, [ADXL345 datasheet](https://www.analog.com/media/en/technical-documentation/data-sheets/adxl345.pdf)

