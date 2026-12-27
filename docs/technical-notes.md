# Technical theory and implementation notes

## 1. Objective and system boundary

The project targets an assistive communication aid: recognize a limited set of hand gestures and return a short semantic label that can be understood by a person who does not know the sign being made. The thesis discusses a computer-vision route for Indian Sign Language (ISL), using edge processing and CNN classification, and an OCR/CNN route for text present in gesture images. It also documents a wearable glove intended to detect finger bends and hand orientation, then send a recognized label over Bluetooth.

These routes should be treated as separate technical tracks in the available evidence:

| Track | Input and intended method | Evidence available in the thesis/repository |
|---|---|---|
| Image-based ISL | Image/video → edge-based preprocessing/features → CNN class prediction | Thesis motivation and abstract only; no runnable pipeline, dataset protocol, or quantitative results are supplied |
| OCR/CNN | Gesture image → OCR text extraction → CNN-based categorization | Described in abstract only; implementation and evaluation are absent |
| Wearable glove | Flex-sensor bend and accelerometer orientation/motion → Arduino decision → Bluetooth text | Hardware photos and an Arduino sketch are included; sketch implements accelerometer threshold rules only |

The included source must not be represented as the implementation of the edge-detection or CNN/OCR approaches.

## 2. Flex-sensor measurement model

The thesis hardware description specifies **five flex sensors**, one for each finger position, connected as voltage dividers using 1 kΩ resistors. A flex sensor is a variable resistance element: bending changes its resistance. For the topology described (5 V → fixed resistor → analog node → flex sensor → ground),

\[
V_{out}=V_{CC}\frac{R_{flex}}{R_{fixed}+R_{flex}}.
\]

Here, \(V_{CC}=5\,\mathrm{V}\) and \(R_{fixed}=1\,\mathrm{k}\Omega\). The Arduino Uno analog-to-digital converter samples each node. With a 10-bit ADC and the default 5 V analog reference, the ideal code is

\[
N=\mathrm{round}\left(1023\frac{V_{out}}{V_{ref}}\right), \qquad N\in\{0,1,\ldots,1023\}.
\]

For five channels, a candidate bend feature vector is

\[
\mathbf{f}=[N_1,N_2,N_3,N_4,N_5]^T.
\]

This is the measurement theory implied by the documented circuit. The included `.ino` sketch does not configure or read five analog channels, and the thesis provides no calibration curves, bend-angle mapping, or class templates. Thus no numerical flex-sensor classifier can be reconstructed from the supplied material.

## 3. Accelerometer measurement and feature interpretation

The ADXL345 is a digital three-axis accelerometer. Its output can be represented as

\[
\mathbf{a}(t)=[a_x(t),a_y(t),a_z(t)]^T.
\]

The stationary sensor measures the gravity vector projected onto its axes. Hand rotation changes that projection; movement adds dynamic acceleration. Consequently, the threshold rules depend on sensor orientation and mounting. They are not invariant to rotating the glove or placing it differently.

The included sketch uses `Adafruit_ADXL345_U` and reads `event.acceleration.x`, `.y`, and `.z`. The Adafruit event values are in m/s². The sketch applies these ordered rules:

| Priority | Output | Boolean decision |
|---:|---|---|
| 1 | `Water` | \((a_y < -9) \land (a_z < 4)\) |
| 2 | `Food` | \((a_y > 6) \land (a_z < 5)\) |
| 3 | `Medicine` | \((a_x > 7) \land (a_z < 8)\) |
| 4 | `Washroom` | \((a_x < -2) \land (a_z < 8.75)\) |
| 5 | `All Good` | no preceding rule is true |

The control logic is a first-match decision list, not a statistical classifier. If conditions overlap, priority determines the label. Threshold values are copied from the thesis sketch; the source provides no calibration protocol, training data, or accuracy evidence. The 200 ms delay in each branch limits the loop update frequency to at most about five decisions per second, before accounting for sensor and serial processing time.

## 4. End-to-end wearable data path

The intended hardware path can be modeled as

\[
\text{five finger bends} + \text{3-axis acceleration}
\rightarrow \text{feature extraction}
\rightarrow \text{gesture decision}
\rightarrow \text{text label}
\rightarrow \text{Bluetooth serial link}.
\]

Only the acceleration-to-label-to-serial portion is implemented by the checked-in sketch. It prints the label using USB `Serial` and also calls `bluetooth.println(...)`; the Bluetooth stream is initialized at 9600 baud. Speech output is outside this sketch and would require a receiver/application to convert the text to audio.

## 5. Image-based theory described by the thesis

The thesis motivates an image route where edge detection can emphasize hand boundaries and shape transitions before CNN classification. In general form, an image \(I(x,y)\) is transformed into an edge representation \(E(x,y)\), then a learned model estimates class probabilities:

\[
E=\mathcal{E}(I), \qquad \hat{c}=\mathrm{argmax}_{c\in\mathcal{C}} P(c\mid E;\theta).
\]

Here \(\mathcal{E}\) denotes an edge-processing operation, \(\mathcal{C}\) the gesture label set, and \(\theta\) learned CNN parameters. The thesis does not identify an edge operator, network architecture, input dimensions, dataset, training procedure, or trained parameters. These equations explain the stated concept; they are not a recovered model specification.

The abstract separately describes OCR text extraction followed by CNN categorization. It gives no OCR engine, text-label schema, integration code, or measured performance. Those details therefore remain unspecified.

## 6. Implementation checks and known gaps

1. **Five flex sensors vs code:** five sensors are part of the glove hardware description, but the sketch only reads the ADXL345. The flex inputs do not currently contribute to a decision.
2. **Sensor-name inconsistency:** the sketch uses ADXL345 software and you confirmed ADXL345 was used; one thesis wiring paragraph says MPU6050.
3. **I²C naming:** Uno R3 uses A4/SDA and A5/SCL. The thesis has “SLR” for the second signal in one line; this is treated as a typographical error.
4. **Serial pin conflict:** `SoftwareSerial bluetooth(0, 1)` uses pins that are the Uno hardware UART pins for USB Serial. The thesis says Bluetooth TX/RX connect to Arduino TX/RX, but the sketch’s software serial mapping and `Serial.begin()` need to be reconciled before hardware reproduction.
5. **No reported validation:** no repeatable test protocol, number of trials, class-wise confusion matrix, accuracy, latency measurement, or user evaluation is included in this repository.
