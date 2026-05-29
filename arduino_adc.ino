const int ecgSignalPin  = A0;
const int p1SignalPin   = A1;
const int spo2SignalPin = A2;
const int respSignalPin = A3;

int ecgSignalValue;
int p1SignalValue;
int spo2SignalValue;
int respSignalValue;

bool recording = false;

int samplesTaken = 0;
int targetSamplingFrequencyHz = 1000;
float samplingFrequencyHz = 0; 
u_long prevSamplePerSecCalcTime = 0;

u_long prevSampleTime = 0;

void splitLine(String str, String* result) {
  int stringCount = 0;

  while (str.length() > 0)
  {
    int index = str.indexOf(' ');
    if (index == -1)
    {
      result[stringCount++] = str;
      break;
    }
    else
    {
      result[stringCount++] = str.substring(0, index);
      str = str.substring(index+1);
    }
  }
}

void readCommand() {
  String cmd[3];
  splitLine(Serial.readStringUntil('\n'), cmd);
  if (cmd[0] == "START") {
    recording = true;
    digitalWrite(LED_BUILTIN, HIGH);
  }
  else if (cmd[0] == "STOP") {
    recording = false;
    digitalWrite(LED_BUILTIN, LOW);
  }
  else if (cmd[0] == "INFO") Serial.println("ECG,SPO2,P1,RESP");
  else if (cmd[0] == "SET") {
    if (cmd[1] == "SAMPLING_FREQUENCY_HZ") {
      targetSamplingFrequencyHz = cmd[2].toInt();
    }
  }
}

void calcSamplingFrequency() {
  u_long dt = millis() - prevSamplePerSecCalcTime;
  if (dt >= 1000) {
    samplingFrequencyHz = samplesTaken * 1000.0 / dt;
    samplesTaken = 0;
    prevSamplePerSecCalcTime = millis();
  }
}

void sampleSignals() {
  u_long dt = millis() - prevSampleTime;
  if (dt >= 1000.0 / targetSamplingFrequencyHz) {
    ecgSignalValue  = analogRead(ecgSignalPin);
    p1SignalValue   = analogRead(p1SignalPin);
    spo2SignalValue = analogRead(spo2SignalPin);
    respSignalValue = analogRead(respSignalPin);
    
    printSignalValues();

    samplesTaken++;
    prevSampleTime = millis();
  }
}

void printSignalValues() {
  Serial.print(samplingFrequencyHz);
  Serial.print(',');
  Serial.print(ecgSignalValue);
  Serial.print(',');
  Serial.print(p1SignalValue);
  Serial.print(',');
  Serial.print(spo2SignalValue);
  Serial.print(',');
  Serial.println(respSignalValue); 
}

void setup() {
  pinMode(ecgSignalPin,  INPUT);  
  pinMode(p1SignalPin,   INPUT);
  pinMode(spo2SignalPin, INPUT);
  pinMode(respSignalPin, INPUT);

  pinMode(LED_BUILTIN, OUTPUT);
  digitalWrite(LED_BUILTIN, LOW);

  Serial.begin(115200);
  Serial.setTimeout(10);
}

void loop() {
  if (Serial.available() > 0) {
   readCommand();
  }

  if (recording) {
    calcSamplingFrequency();
    sampleSignals();
  }
}







