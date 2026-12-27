# SIGNET: Sign Language Interpretation Using Edge Detection

**B.Tech. project · Electronics and Communication Engineering · MMMUT · 2023–2024**

## About

SIGNET is an assistive communication project intended to convert selected Indian Sign Language (ISL) hand gestures into readable labels, helping bridge communication between sign-language users and people who do not know sign language. The thesis discusses two image-based methods—edge processing with CNN gesture classification, and OCR followed by CNN categorization—and also documents a sensor glove prototype.

This repository presents the wearable prototype and its Arduino sketch. The sketch classifies acceleration patterns into a small set of labels and sends them over Bluetooth serial. The five flex sensors are present in the glove hardware, but they are not read by the supplied sketch. The thesis’s image-processing and CNN/OCR methods are described for context; their source code, models, and evaluation data are not included.

## Wearable prototype

The glove hardware is described with an Arduino Uno, **five flex sensors**, an ADXL345 accelerometer, and an HC-05 Bluetooth serial module. The intended signal path is:

```text
Finger bend ──> flex-sensor voltage dividers ──> analog inputs ─┐
Hand orientation/motion ──> ADXL345 over I²C ───────────────────┤
                                                               v
                                      gesture decision on Arduino
                                                               |
                                      HC-05 serial Bluetooth link
                                                               v
                                       text label on paired device
```

The included Arduino sketch is narrower than the full hardware description: it reads ADXL345 acceleration and classifies five outputs with fixed thresholds. It does not read the five flex sensors, run edge detection, perform CNN/OCR inference, or synthesize speech. In this code, “vocalizer” refers to the thesis project name; the sketch transmits text labels.

### Prototype photographs

<p align="center"><strong>Glove assembly documented in the thesis</strong><br>
<img src="figures/hand-flex-sensor-front.jpg" width="390" alt="Front of the SIGNET glove with five finger flex sensors"><br>
<sub>Front view: flex-sensor mounting and wiring.</sub></p>

<p align="center"><img src="figures/hand-arduino-bluetooth-back.jpg" width="390" alt="Back of the SIGNET glove with Arduino and Bluetooth electronics"><br>
<sub>Back view: controller and wireless module mounted on the glove.</sub></p>

## Theory and decision method

### Flex-sensor measurement

A flex sensor changes resistance as it bends. In the thesis circuit, each sensor forms a voltage divider with a 1 kΩ resistor. With the fixed resistor connected to 5 V and the flex sensor from the analog node to ground, the node voltage is

$$
V_{out}=V_{CC}\frac{R_{flex}}{R_{fixed}+R_{flex}}, \qquad V_{CC}=5\text{ V},\;R_{fixed}=1\text{ k}\Omega.
$$

The Uno ADC converts that voltage to a digital reading. For the standard 10-bit Uno ADC and a 5 V reference,

$$
N\approx\mathrm{round}\left(1023\frac{V_{out}}{5\text{ V}}\right), \qquad N\in[0,1023].
$$

In principle, five analog channels provide a five-element finger-bend feature vector. The supplied sketch does not sample these channels, and the thesis gives no sensor-specific calibration values or validated flex-to-gesture mapping. Therefore this sensor model explains the documented circuit; it is not presented as implemented classifier behavior.

### Accelerometer features and threshold classifier

The ADXL345 measures acceleration on three orthogonal axes. Let the sampled vector be

$$
\mathbf{a}=[a_x, a_y, a_z]^T.
$$

The measured acceleration includes gravity when the sensor is stationary, so its axis values depend on how the sensor is mounted and how the hand is oriented. The sketch applies ordered, axis-aligned conditions to the values supplied by the Adafruit sensor library. The first matching condition determines the output:

| Priority | Output label | Condition in the sketch |
|---:|---|---|
| 1 | `Water` | $a_y < -9$ and $a_z < 4$ |
| 2 | `Food` | $a_y > 6$ and $a_z < 5$ |
| 3 | `Medicine` | $a_x > 7$ and $a_z < 8$ |
| 4 | `Washroom` | $a_x < -2$ and $a_z < 8.75$ |
| 5 | `All Good` | no earlier condition matches |

The library reports acceleration in m/s², so the listed constants are interpreted in those units. These are fixed heuristic thresholds, not a trained model. Their useful operating region depends on sensor orientation, mounting, user motion, and calibration. The thesis does not report threshold tuning data, participant testing, confusion matrix, or measured accuracy.

### Communication output

After classification, the sketch prints the label to USB Serial and sends the same label over a serial Bluetooth stream at 9600 baud. This provides a text output path to a paired device. The supplied code contains no text-to-speech routine; a separate receiving application would be needed to speak the received label.

## Engineering notes

- **Sensor count:** the prototype uses five flex sensors. Their analog acquisition and fusion with acceleration are not present in the included sketch.
- **Accelerometer identity:** the sketch uses ADXL345 calls and you confirmed ADXL345. A thesis wiring paragraph names MPU6050; this repository records that as a documentation error.
- **I²C pins:** on an Uno R3, A4 is SDA and A5 is SCL. The thesis labels A5 as “SLR” in one place.
- **UART pins:** the sketch declares `SoftwareSerial bluetooth(0, 1)` and also starts `Serial`. On Uno, pins 0 and 1 are the hardware UART used by USB Serial, so this mapping needs correction or verification before hardware use.
- **Image pipeline:** the abstract describes CNN/OCR sign-image paths, but no runnable code, dataset definition, trained weights, or quantitative evaluation is supplied here.

## Repository map

```text
arduino/    Thesis-derived Arduino gesture classifier
docs/       Project record, technical theory, and component specifications
figures/    Thesis glove photographs (Figures 4.1 and 4.2)
```

- [Technical notes and mathematical model](docs/technical-notes.md)
- [Hardware and component specifications](docs/components-and-hardware.md)
- [Project record](docs/project-record.md)

The thesis PDF is not included in this public repository. Team and source-document details are recorded in the project record.
