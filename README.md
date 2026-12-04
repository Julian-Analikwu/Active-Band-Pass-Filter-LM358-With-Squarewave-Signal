# Design and Experimental Analysis of an Active Band-Pass Filter Using LM358

## Project Overview

This project involved the design, construction, and experimental evaluation of an active band-pass filter using LM358 operational amplifiers.

The filter was designed to pass signals within a frequency range centred around 5 Hz, while reducing the gain at frequencies below and above the passband.

The circuit consists of cascaded active high-pass and low-pass filter stages, with a buffered 2.5 V reference to support operation from a single 5 V supply.

An Arduino Uno was used to generate the test signal and acquire analogue measurements. Serial Studio was used to monitor the input and output waveforms, while DFT-based calculations were used to extract fundamental amplitudes and determine voltage gain.

## Key Experimental Results

| Parameter | Experimental Result |
|---|---:|
| Lower cutoff frequency | 1.40 Hz |
| Upper cutoff frequency | 17.76 Hz |
| Centre frequency | 4.95 Hz |
| Peak voltage gain | 3.53 |
| Bandwidth | 16.36 Hz |
| Quality factor (Q) | 0.303 |

## Repository Contents

- **[Documentation](Documentation/)** – Full project report, including design calculations, construction details, methodology, results, and discussion.
- **[Arduino-Code](Arduino-Code/)** – Arduino source code for signal generation, analogue sampling, and gain calculations.

## Hardware and Software

- LM358 operational amplifiers
- Arduino Uno
- Resistors and capacitors
- Solderless breadboard
- Serial Studio
- LTspice

## Project Highlights

- Designed and constructed a physical active band-pass filter.
- Implemented single-supply operation using a buffered 2.5 V reference.
- Evaluated the frequency response experimentally.
- Used DFT-based calculations to extract fundamental signal amplitudes.
- Compared experimental performance with theoretical design values.

## Project Gallery

### Completed Circuit

![Completed Circuit](Images/FullPhysical%20Circuit_CloseUp.jpg)

### Experimental Setup

![Arduino Setup](Images/20261203_171340.jpg)
![Project_Setup](Images/Circuit%20and%20SerialStudio.jpg)

### Input and Output Waveforms

![Arduino_IDE](Images/BandPass%20running%20on%20Arduino%20IDE.png)
![Serial Studio Waveforms](Images/Serial%20Studio%20signal%20waveform.png)

### Experimental Frequency Response

![Frequency Response](Images/Physical%20Bandpass%20Graph1.png)

## Author

Julian Analikwu C

