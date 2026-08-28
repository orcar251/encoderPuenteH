// Variables puente H
#define EN 9
#define L_PWM 6
#define R_PWM 7

int pwmValue = 0;

//definición para las variables que se recibe de Matlab
const int serialDataSize = 32; // Tamaño máximo de la cadena de caracteres
char serialData[serialDataSize]; // Almacena los datos recibidos
int receivedValue = 0; // Almacena el valor recibido como entero

float velocidad;

// Variables para el encoder
const int channelPinA = 2;

int PPR = 20;
//volatile int ISRCounter = 0;
unsigned int pulsos = 0;
unsigned long Time = 0; 
unsigned int RPM = 0;

void setup() { 
  pinMode(channelPinA, INPUT_PULLUP);
  
  Serial.begin(9600);
  attachInterrupt(digitalPinToInterrupt(channelPinA), doEncode, CHANGE);
  Time = millis();

  pinMode(54,OUTPUT);
  digitalWrite(5,HIGH);
  
}

void loop() {
  
  // Código encoder
  //if(millis() - Time >=50) {
    
    //pulsos = ISRCounter;
    RPM = 60 * pulsos/PPR;
    velocidad = RPM*PI/30;

    /*
    Serial.print("Pulsos por segundo:");
    Serial.println(pulsos);

    Serial.print("Revoluciones por minuto:");
    Serial.println(RPM);
    */
    //se reestablecen los valores
    //ISRCounter = 0;
    pulsos = 0;
    //Time = millis();
    
  //}

  // Código matlab
  pwmValue = 200;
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

  Serial.println(velocidad);
  Serial.println(pwmValue);
  delay(50);
}

void doEncode(){
  //ISRCounter++;  
  pulsos++;
}

void girar(int pwm){

  digitalWrite(L_PWM, HIGH);
  digitalWrite(R_PWM, LOW);
  analogWrite(EN, pwm);
  
}
