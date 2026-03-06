#define S0  2
#define S1  3
#define S2  4
#define S3  5
#define Sout  8

int redMin = ;
int redMax = ;
int greenMin = ;
int greenMax = ;
int blueMin = ;
int blueMax = ;

int red = 0;
int green = 0;
int blue = 0;

int redValue;
int greenValue;
int blueValue;

void setup() {
  // Setting the outputs
  pinMode(S0, OUTPUT);
  pinMode(S1, OUTPUT);
  pinMode(S2, OUTPUT);
  pinMode(S3, OUTPUT);
  
  // Setting the sensorOut as an input
  pinMode(Sout, INPUT);
  // Setting frequency scaling
  digitalWrite(S0,HIGH);
  digitalWrite(S1,HIGH);
  
  // Begins serial communication 
  Serial.begin(9600);

}

void readRGB() {
  
  // Read Red Pulse Width
  red = getred();
  // Delay to stabilize sensor
  delay(200);
  
  // Read Green Pulse Width
  green = getgreen();
  // Delay to stabilize sensor
  delay(200);
  
  // Read Blue Pulse Width
  blue = blue();
  // Delay to stabilize sensor
  delay(200);
  
  // Print output to Serial Monitor
  Serial.print("Red PW = ");
  Serial.print(redPW);
  Serial.print(" - Green PW = ");
  Serial.print(greenPW);
  Serial.print(" - Blue PW = ");
  Serial.println(bluePW);

}
int getRedPW() {
 
  // Set sensor to read Red only
  digitalWrite(S2,LOW);
  digitalWrite(S3,LOW);
  // Define integer to represent Pulse Width
  int PW;
  // Read the output Pulse Width
  PW = pulseIn(sensorOut, LOW);
  // Return the value
  return PW;
 
}
 
// Function to read Green Pulse Widths
int getGreenPW() {
 
  // Set sensor to read Green only
  digitalWrite(S2,HIGH);
  digitalWrite(S3,HIGH);
  // Define integer to represent Pulse Width
  int PW;
  // Read the output Pulse Width
  PW = pulseIn(sensorOut, LOW);
  // Return the value
  return PW;
 
}
 
// Function to read Blue Pulse Widths
int getBluePW() {
 
  // Set sensor to read Blue only
  digitalWrite(S2,LOW);
  digitalWrite(S3,HIGH);
  // Define integer to represent Pulse Width
  int PW;
  // Read the output Pulse Width
  PW = pulseIn(sensorOut, LOW);
  // Return the value
  return PW;
 
}
