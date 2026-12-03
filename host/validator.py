import serial
import time



arduino = serial.Serial(
    port="COM3",
    baudrate=9600,
    timeout=2
)

try:
    while True:
        time.sleep(2)

        message = "3.5,2.0"

        arduino.write((message + "\n").encode("utf-8"))


        response = arduino.readline().decode("utf-8").strip()


        print("SENT:", message)
        print("RECEIVED:", response)


        #if message == response:
         #   print(response)
          #  print("\n\t ECHO TEST PAST")
        #else:
         #   print("\n\t ECHO TEST FAILED")


except KeyboardInterrupt:
    print("Connection terminated.")

finally:
    arduino.close()