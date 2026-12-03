#include <Arduino.h>

// put function declarations here:


void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
}

float percentageError(int value, int expected) {

  float result = (abs( float(value) - float(expected) ) / float(expected));
  
  result = result * 100;

  return result;

}

int calculateExpectedADC(float AnalogVoltageIpt)
{

  float LSB = (5.0f/1024.0f);

  float result = (AnalogVoltageIpt/LSB);

  return round(result);


}

void loop() {
  
  float FinalPercentage;
  int value = analogRead(A0); //0 - 1023 steps
  int expected = 512;
  float tolerance = 2.0;



  //ECHO TEST FROM VALIDATOR.PY
  if (Serial.available() > 0 )
  {

    //        message = "3.5,2.0"  //expected, tolarance

    String message = Serial.readStringUntil('\n');
    //Serial.println(message);
    

    int commaIndex = message.indexOf(',');
    
    float expectedVol = message.substring(0,commaIndex).toFloat();
    float tolerance = message.substring(commaIndex + 1).toFloat();




    int ADC = calculateExpectedADC(expectedVol);//TEST AND SENT DISPLAYED

  
    FinalPercentage = percentageError(value, ADC);
    Serial.println("ADC:   ");
    Serial.println(ADC);

    delay(500);

    
    Serial.println("FinalPercentage:   ");
    Serial.println(FinalPercentage);
    delay(500);
}
}
