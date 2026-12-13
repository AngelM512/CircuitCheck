import serial
import time
import os



arduino = serial.Serial(
    port="COM3",
    baudrate=9600,
    timeout=2
)

try:
    while True:
        expected_voltage_input = input("Voltage: ")
        expected_tolarance_input = input("Tolarance: ")

        #input validation

        if 0 <= float(expected_tolarance_input) <= 100 and 0 < float(expected_voltage_input) <= 5:            
            message = expected_voltage_input +"," +expected_tolarance_input

            arduino.write((message + "\n").encode("utf-8"))
            response = arduino.readline().decode("utf-8").strip()


            while response != "===========================":

                #print("message: ", message) #POTETIAL INPUT FROM USER OR READER
                print( response)
                response = arduino.readline().decode("utf-8").strip()

            print( response) #print the last line once firmware proccess everything
                            # "==========================="  
        else:
            os.system('cls')

            print("\n\t***ERROR: INPUT ACCEPTED TRESHHOLD:*** ")
            print("\n\tVOLTAGE: 0.0volts to 5.0volts ")
            print("\n\tTOLERANCE: 0% TO 100% ")
            
     
except KeyboardInterrupt:
    print("Connection terminated.")

finally:
    arduino.close()