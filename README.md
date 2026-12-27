# SIGNET: Sign Language Interpretation Using Edge Detection

Team B.Tech. project in Electronics and Communication Engineering at Madan Mohan Malaviya University of Technology, Gorakhpur (2023-2024).

This repository organizes the work described in the thesis and includes the Arduino sketch printed in it. The thesis covers two distinct directions: image-based sign recognition described with CNN/OCR, and a wearable Arduino gesture vocalizer. Their implementation evidence is different, so this page keeps them separate.

## What the thesis describes

### Image-based sign recognition

The abstract proposes CNN-based Indian Sign Language hand-gesture recognition and an OCR-plus-CNN path for text in gesture images. Edge detection appears in the project title and literature review. The supplied thesis does not include runnable CNN/OCR source, a defined dataset split, or numerical evaluation metrics for those image-based paths.

### Wearable gesture vocalizer

The implementation chapter describes an Arduino Uno glove with five flex sensors, an accelerometer, and an HC-05 Bluetooth module. The Arduino sketch included here reads an ADXL345 accelerometer and applies fixed acceleration thresholds to produce the labels `Water`, `Food`, `Medicine`, `Washroom`, or `All Good`. It sends those text labels over Serial and Bluetooth; the sketch does not implement speech synthesis.

```mermaid
flowchart LR
    A[ADXL345 acceleration] --> B[Fixed threshold rules]
    B --> C[Water / Food / Medicine / Washroom / All Good]
    C --> D[Serial and HC-05 Bluetooth text]
```

## Repository contents

```text
arduino/    Arduino sketch transcribed from the thesis
docs/       Project record and implementation notes
results/    What the thesis does and does not report
```
