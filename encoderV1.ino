// Variables puente H
#define EN 9
#define L_PWM 6
#define R_PWM 7

int pwmValue = 0;

//definición para las variables que se recibe de Matlab
const int serialDataSize = 32; // Tamaño máximo de la cadena de caracteres
char serialData[serialDataSize]; // Almacena los datos recibidos
int receivedValue = 0; // Almacena el valor recibido como entero

int velocidad;

// Variables Encoder
const byte PulsesPerRevolution = 20;
const unsigned long ZeroTimeout = 100000;
const byte numReadings = 20;

volatile unsigned long LastTimeWeMeasured;
volatile unsigned long PeriodBetweenPulses = ZeroTimeout + 1000;
volatile unsigned long PeriodAverage = ZeroTimeout + 1000;
unsigned long FrequencyRaw;
unsigned long FrequencyReal;
unsigned long RPM;
unsigned int PulseCounter = 1;
unsigned long PeriodSum;

unsigned long LastTimeCycleMeasure = LastTimeWeMeasured;
unsigned long CurrentMicros = micros();
unsigned int AmountOfReadings = 1;
unsigned int ZeroDebouncingExtra;
unsigned long readings[numReadings];
unsigned long readIndex;  
unsigned long total; 
unsigned long average;

void setup() {
  Serial.begin(9600);
  attachInterrupt(digitalPinToInterrupt(2), Pulse_Event, RISING);
  delay(1000);

}
void loop() {
  
  // Código Encoder
  LastTimeCycleMeasure = LastTimeWeMeasured;
  CurrentMicros = micros();
  if (CurrentMicros < LastTimeCycleMeasure) {
    LastTimeCycleMeasure = CurrentMicros;
  }
  FrequencyRaw = 10000000000 / PeriodAverage;
  if (PeriodBetweenPulses > ZeroTimeout - ZeroDebouncingExtra || CurrentMicros - LastTimeCycleMeasure > ZeroTimeout - ZeroDebouncingExtra) {
    FrequencyRaw = 0;  // Set frequency as 0.
    ZeroDebouncingExtra = 2000;
  } else {
    ZeroDebouncingExtra = 0;
  }
  FrequencyReal = FrequencyRaw / 10000;

  // Cambio de valores
  RPM = FrequencyRaw / PulsesPerRevolution * 60;
  RPM = RPM / 10000;
  total = total - readings[readIndex];
  readings[readIndex] = RPM;
  total = total + readings[readIndex];
  readIndex = readIndex + 1;
  velocidad = RPM * PI / 30;

  if (readIndex >= numReadings) {
    readIndex = 0;
  }
  average = total / numReadings;

/*
  // Mostrar resultados
  Serial.print("Period: ");
  Serial.print(PeriodBetweenPulses);
  Serial.print("\tReadings: ");
  Serial.print(AmountOfReadings);
  Serial.print("\tFrequency: ");
  Serial.print(FrequencyReal);
  Serial.print("\tRPM: ");
  Serial.print(RPM);
  Serial.print("\tTachometer: ");
  Serial.println(average);
*/

  // Control puente H
  pwmValue = 100;
  girar(pwmValue);

  // Manda información a matlab
  if (Serial.available() > 0) {
    // Si hay datos disponibles en la comunicación serial
    int bytesRead = Serial.readBytesUntil('\n', serialData, serialDataSize); // Lee los datos hasta encontrar una nueva línea
   
    if (bytesRead > 0) {
      // Si se leyeron datos válidos
      serialData[bytesRead] = '\0'; // Agrega un carácter nulo al final para formar una cadena válida
      receivedValue = atoi(serialData); // Convierte la cadena a un entero
    }
  }

  // se envia los datos al puerto serial
  Serial.println(pwmValue); //se envia primero el PWM
  Serial.println(velocidad); // se  envia al final la velocidad

  delay(50);
}

// Lectura de pulso
void Pulse_Event() {
  PeriodBetweenPulses = micros() - LastTimeWeMeasured;
  LastTimeWeMeasured = micros();
  if (PulseCounter >= AmountOfReadings)  {
    PeriodAverage = PeriodSum / AmountOfReadings;
    PulseCounter = 1;
    PeriodSum = PeriodBetweenPulses;

    int RemapedAmountOfReadings = map(PeriodBetweenPulses, 40000, 5000, 1, 10);
    RemapedAmountOfReadings = constrain(RemapedAmountOfReadings, 1, 10);
    AmountOfReadings = RemapedAmountOfReadings;
  } else {
    PulseCounter++;
    PeriodSum = PeriodSum + PeriodBetweenPulses;
  }
}

void girar(int pwm){

  digitalWrite(L_PWM, HIGH);
  digitalWrite(R_PWM, LOW);
  analogWrite(EN, pwm);
  
}
