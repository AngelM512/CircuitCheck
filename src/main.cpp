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




  //ECHO TEST FROM VALIDATOR.PY
  if (Serial.available() > 0 )
  {

    //        message = "3.5,2.0"  //expected, tolarance

    String message = Serial.readStringUntil('\n');
    //String message = "2.5,1.0";
    
    
    Serial.println("====== CIRCUIT CHECK ======");

    Serial.print("Message: ");
    Serial.println(message);
    
    int commaIndex = message.indexOf(',');
    float expectedVol = message.substring(0,commaIndex).toFloat();
    float tolerance = message.substring(commaIndex + 1).toFloat();
    int ADC = calculateExpectedADC(expectedVol);//TEST AND SENT DISPLAYED

    FinalPercentage = percentageError(value, ADC); // CALCULATE % ERROR 
    
    Serial.print("Expected Voltage: ");
    Serial.print(expectedVol);
    Serial.println(" V");

    Serial.print("Tolerance: ");
    Serial.print(tolerance);
    Serial.println("%");

    Serial.print("Expected ADC: ");
    Serial.println(ADC);

    Serial.print("Measured ADC: ");
    Serial.println(value);

    if (FinalPercentage <= tolerance ){
      Serial.println("Result: PASS"); 
    } else {
      Serial.println("Result: FAIL");     
    }
    delay(500);
    Serial.print("Final Percentage Error: ");
    Serial.print(FinalPercentage);
    Serial.println("%");
    Serial.println("===========================");
    delay(500);
}
}
