# SIGNET: Sign Language Interpretation Using Edge Detection

B.Tech. project in Electronics and Communication Engineering at Madan Mohan Malaviya University of Technology, Gorakhpur (2023-2024).

This repository organizes the work described in the thesis and includes the Arduino sketch printed in it. The thesis covers two distinct directions: image-based sign recognition described with CNN/OCR, and a wearable Arduino gesture vocalizer. Their implementation evidence is different, so this page keeps them separate.

<p align="center"><strong>Wearable prototype documented in the thesis</strong><br>
<img src="figures/hand-flex-sensor-front.jpg" width="390" alt="Front of the SIGNET glove with four flex sensors mounted along the fingers"><br>
<sub>Figure 4.1 — Glove front showing the flex-sensor placement.</sub></p>

<p align="center"><img src="figures/hand-arduino-bluetooth-back.jpg" width="390" alt="Back of the SIGNET glove with Arduino and Bluetooth electronics mounted"><br>
<sub>Figure 4.2 — Glove back showing the Arduino and Bluetooth electronics.</sub></p>

## What the thesis describes

### Image-based sign recognition

The abstract proposes CNN-based Indian Sign Language hand-gesture recognition and an OCR-plus-CNN path for text in gesture images. Edge detection appears in the project title and literature review. The supplied thesis does not include runnable CNN/OCR source, a defined dataset split, or numerical evaluation metrics for those image-based paths.

### Wearable gesture vocalizer

The implementation chapter describes an Arduino Uno glove with four flex sensors, an accelerometer, and an HC-05 Bluetooth module. The Arduino sketch included here reads an ADXL345 accelerometer and applies fixed acceleration thresholds to produce the labels `Water`, `Food`, `Medicine`, `Washroom`, or `All Good`. It sends those text labels over Serial and Bluetooth; the sketch does not implement speech synthesis.

```mermaid
flowchart LR
    A[ADXL345 acceleration] --> B[Fixed threshold rules]
    B --> C[Water / Food / Medicine / Washroom / All Good]
    C --> D[Serial and HC-05 Bluetooth text]
```

## Repository contents

```text
arduino/    Arduino sketch transcribed from the thesis
docs/       Project record, implementation notes, and component guide
figures/    Hardware photographs reproduced from thesis Figures 4.1 and 4.2
results/    What the thesis does and does not report
```

## Hardware and components

The prototype is described as an Arduino Uno glove with four flex sensors, an ADXL345 accelerometer, and an HC-05 Bluetooth module. The thesis does not give the flex-sensor model or HC-05 breakout revision, so their model-specific datasheet values are left unspecified. The component guide separates published datasheet specifications from the project’s recorded quantities, connections, and code settings.

Read the [hardware and component specifications](docs/components-and-hardware.md) for per-part details, source links, and reproduction notes.

## Important implementation notes

- The sketch reads accelerometer values. It does not read the four flex sensors described in the hardware section.
- The sketch includes the ADXL345 library and you confirmed ADXL345 was used; one wiring paragraph names an MPU6050. This is recorded as a thesis inconsistency.
- The sketch assigns SoftwareSerial to pins 0 and 1 while also starting `Serial` on the Arduino Uno. Those pins are the Uno's hardware serial pins, so check the wiring and serial behavior before using the sketch on hardware.
- The thesis claims high accuracy in its abstract but gives no numerical accuracy, dataset size, confusion matrix, or latency measurement.

See [technical notes](docs/technical-notes.md) for the threshold rules and source-to-code details, and [results notes](results/README.md) for the evidence available in the thesis.

## Team and source document

The thesis credits Shivanshu Mishra, Suyash Singh, Shivendra Chaurasia, and Kumari Shweta, under the supervision of Dr. Pooja Lohia. Student roll numbers are omitted from this portfolio repository.

The full thesis PDF is not included. The supplied thesis carries an all-rights-reserved notice; this repository contains a project summary and its Arduino code excerpt only.
