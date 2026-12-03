/*
  Project: Active Band-Pass Filter Using LM358 with Squarewave signal

  Description:
  Generates a square-wave test signal, samples the filter's
  input and output voltages, and uses DFT-based calculations
  to extract their fundamental amplitudes and determine
  the voltage gain across different test frequencies.

  Hardware Connections:
  D9  - Square-wave signal output
  A0  - Filter input measurement
  A5  - Filter output measurement

  The test frequency can be adjusted using the
  signalFrequency variable below.
*/

// Square-wave generator
const int signalPin = 9;

// Measurement points
const int inputPin = A0;
const int outputPin = A5;

// Change this for each frequency test
float signalFrequency = 4.95;

// Sampling settings
const float samplingFrequency = 500.0;
const int cyclesToCapture = 4;
const unsigned long sampleIntervalUs = 2000;

// Generator timing
unsigned long lastToggleTime = 0;
unsigned long halfPeriodUs;
bool signalState = HIGH;

void setup() {
  pinMode(signalPin, OUTPUT);
  digitalWrite(signalPin, HIGH);

  lastToggleTime = micros();

  halfPeriodUs = 500000.0 / signalFrequency;

  Serial.begin(115200);

  Serial.println("Input,Output,BandPass_Gain");
}

void loop() {

  // Calculate the number of samples
  int sampleCount =
    (int)(samplingFrequency * cyclesToCapture / signalFrequency + 0.5);

  // Voltage averages
  float inputSum = 0;
  float outputSum = 0;

  // Sine and cosine sums
  float inputCosSum = 0;
  float inputSinSum = 0;

  float outputCosSum = 0;
  float outputSinSum = 0;

  float cosTotal = 0;
  float sinTotal = 0;

  unsigned long nextSampleTime = micros();

  // Capture the signal
  for (int i = 0; i < sampleCount; i++) {

    serviceGenerator();

    // Read original input
    float inputVoltage =
      analogRead(inputPin) * (5.0 / 1023.0);

    // Read final band-pass output
    float outputVoltage =
      analogRead(outputPin) * (5.0 / 1023.0);

    // Calculate sample angle
    float angle =
      2.0 * PI * signalFrequency * i / samplingFrequency;

    float cosineValue = cos(angle);
    float sineValue = sin(angle);

    // Add voltage readings
    inputSum += inputVoltage;
    outputSum += outputVoltage;

    // Add sine and cosine components
    inputCosSum += inputVoltage * cosineValue;
    inputSinSum += inputVoltage * sineValue;

    outputCosSum += outputVoltage * cosineValue;
    outputSinSum += outputVoltage * sineValue;

    cosTotal += cosineValue;
    sinTotal += sineValue;

    // Schedule next sample
    nextSampleTime += sampleIntervalUs;

    while ((long)(micros() - nextSampleTime) < 0) {
      serviceGenerator();
    }
  }

  // Calculate DC averages
  float inputAverage = inputSum / sampleCount;
  float outputAverage = outputSum / sampleCount;

  // Remove DC contribution
  float inputX =
    inputCosSum - inputAverage * cosTotal;

  float inputY =
    inputSinSum - inputAverage * sinTotal;

  float outputX =
    outputCosSum - outputAverage * cosTotal;

  float outputY =
    outputSinSum - outputAverage * sinTotal;

  // Calculate fundamental amplitudes
  float inputAmplitude =
    (2.0 / sampleCount) *
    sqrt(inputX * inputX + inputY * inputY);

  float outputAmplitude =
    (2.0 / sampleCount) *
    sqrt(outputX * outputX + outputY * outputY);

  // Calculate total band-pass gain
  float bandPassGain = outputAmplitude / inputAmplitude;

  // Print results
  Serial.print(inputAmplitude, 4);
  Serial.print(",");

  Serial.print(outputAmplitude, 4);
  Serial.print(",");

  Serial.println(bandPassGain, 4);
}

void serviceGenerator() {

  unsigned long currentTime = micros();

  while (currentTime - lastToggleTime >= halfPeriodUs) {

    lastToggleTime += halfPeriodUs;

    signalState = !signalState;

    digitalWrite(signalPin, signalState);
  }
}
