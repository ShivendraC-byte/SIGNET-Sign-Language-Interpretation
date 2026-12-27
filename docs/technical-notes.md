# Technical notes

## Included Arduino behavior

The thesis sketch uses an ADXL345 accelerometer through `Adafruit_ADXL345_U`. It reads acceleration in the x, y, and z axes and applies these ordered threshold checks:

| Output label | Rule in the sketch |
| --- | --- |
| Water | y < -9 and z < 4 |
| Food | y > 6 and z < 5 |
| Medicine | x > 7 and z < 8 |
| Washroom | x < -2 and z < 8.75 |
| All Good | No earlier rule matched |

The first matching rule wins. The sketch sends the chosen label to the USB Serial stream and the Bluetooth serial stream, then waits 200 ms. The thresholds are reproduced from the thesis; the thesis does not state a calibration procedure or measured classification performance for them.

## Hardware described in the thesis

The hardware list names an Arduino Uno, four flex sensors, an accelerometer, an HC-05 Bluetooth module, and a glove. The implementation text describes flex sensors wired as voltage dividers and the accelerometer on I2C pins A4/A5.

There are two source inconsistencies to resolve before hardware reproduction:

1. The sketch includes and initializes the ADXL345 library, but the implementation text calls the I2C accelerometer an MPU6050.
2. The sketch declares `SoftwareSerial bluetooth(0, 1)` and also calls `Serial.begin(9600)`. On an Arduino Uno, pins 0 and 1 are the hardware UART pins used by USB Serial. Confirm the intended Bluetooth pins and serial setup before flashing a physical board.

The sketch does not sample flex-sensor inputs. The glove hardware description and the code therefore do not yet form a complete, matching implementation.

## Image-based method described in the abstract

The thesis abstract names a CNN path for ISL hand gestures and an OCR-plus-CNN path for text in gesture images. The supplied document does not provide the corresponding runnable source, dataset description, model architecture, training procedure, or numerical evaluation table. The Arduino sketch in this repository is a separate sensor-threshold implementation; it is not the CNN/OCR pipeline.
