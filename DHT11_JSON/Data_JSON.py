import serial
import json

PORT = "/dev/ttyACM0"   # Su Windows: "COM3", su Mac: "/dev/cu.usbmodem..."
BAUD = 9600

ser = serial.Serial(PORT, BAUD, timeout=2)
print("In ascolto...")

while True:
    line = ser.readline().decode("utf-8").strip()
    if not line:
        continue
    try:
        data = json.loads(line)
        print(f"Temp: {data['temp']} °C  |  Umidità: {data['hum']} %")
    except json.JSONDecodeError:
        pass
