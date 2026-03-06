#define Turb    A1
#define S0 8
#define S1 9
#define S2 10
#define S3 11
#define sensorOut 7
#define relay1  4
#define relay2  5

float volt;
float SensorValue;
float V;
float VRata2;
float VHasil;

int redFrequency = 0;
int greenFrequency = 0;
int blueFrequency = 0;

int redColor = 0;
int greenColor = 0;
int blueColor = 0;

void setup() {
  
  pinMode(S0,      OUTPUT);
  pinMode(S1,      OUTPUT);
  pinMode(S2,      OUTPUT);
  pinMode(S3,      OUTPUT);
  pinMode(sensorOut, INPUT);
  pinMode(relay1,  OUTPUT);
  pinMode(relay2,  OUTPUT);

  digitalWrite(S0, HIGH);
  digitalWrite(S1, LOW);
  
  Serial.begin(9600);
}

void loop() {
  // put your main code here, to run repeatedly:
  turbidity();
  read_RGB();
  Relay();
}

void turbidity() {
  volt = 0;
  for (int i = 0; i < 800; i++) {
    volt += (analogRead(Turb) / 1024.0) * 5;
  }
  volt /= 800;
  VHasil = roundf(volt * 10.0f) / 10.0f;

 /* if (volt > 3.5 && redColor > 10 && redColor < 120) {
    digitalWrite(relay1, HIGH);
  } else if(volt < 3.5 && redColor > 10 && redColor < 120) {
    digitalWrite(relay1, LOW);
  }
 /* while (Serial.read() != 'c') {
      //do nothing
      ;
    }*/

  Serial.print("\ntegangan :");
  Serial.print(VHasil);
  Serial.println(" V");

  delay(1000);
}

void read_RGB() {
  digitalWrite(S2,LOW);
  digitalWrite(S3,LOW);
  
  // Reading the output frequency
  redFrequency = pulseIn(sensorOut, LOW);
  redColor = map(redFrequency, 44, 92, 255, 0);
   // Printing the RED (R) value
  Serial.print("R = ");
  Serial.print(redColor);
  //Serial.print(redFrequency);
  delay(100);
  
  // Setting GREEN (G) filtered photodiodes to be read
  digitalWrite(S2,HIGH);
  digitalWrite(S3,HIGH);
  
  // Reading the output frequency
  greenFrequency = pulseIn(sensorOut, LOW);
  greenColor = map(greenFrequency, 72, 148, 255, 0);
  // Printing the GREEN (G) value  
  Serial.print("-G = ");
  Serial.print(greenColor);
  //Serial.print(greenFrequency);
  delay(100);
 
  // Setting BLUE (B) filtered photodiodes to be read
  digitalWrite(S2,LOW);
  digitalWrite(S3,HIGH);
  
  // Reading the output frequency
  blueFrequency = pulseIn(sensorOut, LOW);
  blueColor = map(blueFrequency, 73, 131, 255, 0);
  // Printing the BLUE (B) value 
  Serial.print("-B = ");
  Serial.println(blueColor);
  //Serial.println(blueFrequency);
  delay(100);

 /* if (redColor > 10 && redColor < 120) {
    Serial.print("pertalite detect - ");
    digitalWrite(relay1, HIGH);
    digitalWrite(relay2, HIGH);
  } else if (redColor > 150) {
    Serial.print("water - ");
    digitalWrite(relay1, LOW);
    digitalWrite(relay2, LOW);
  } else if (redColor > 200 && redColor < 255) {
    Serial.print("unknown");
  }*/
}

void Relay(){
  if(volt > 3.5 ){
    digitalWrite(relay1, HIGH);
    //digitalWrite(relay2, HIGH);   
  }
  /*else if (redColor > 10 && redColor < 150) {
     Serial.print("pertalite detect - "); 
    //digitalWrite(relay1, HIGH);
    digitalWrite(relay2, HIGH);
  } */
  else  if (redColor < -50){
    Serial.print("pertalite detect - ");
    digitalWrite(relay1, HIGH);
    digitalWrite(relay2,HIGH);
  }
  else if (redColor > -50){
    Serial.print("water - ");
    digitalWrite(relay2,LOW);
    digitalWrite(relay1,LOW);
  }
}
