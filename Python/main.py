import serial
from serial.tools.list_ports import comports
import time
from pynput.mouse import Controller, Button

# -------- CONFIG --------
SERIAL_PORT = "COM3"     # Windows: COM3 | Linux: /dev/ttyUSB0
BAUDRATE = 115200
SCALE = 0.2              # sensibilidad extra
DELAY = 0.01             # segundos
ZERO_ZONE = 51          # zona zero para evitar movimientos si esta en reposo
# ------------------------
mouse = Controller()

print("Puertos seriales disponibles:")
for elemento in comports():
    print(elemento)
select = input("Seleccione el puerto serial (ejemplo COM3 o /dev/ttyUSB0): ")    
try:
    ser = serial.Serial(select, BAUDRATE, timeout=1)
except Exception as e:
    print("Error al conectar al puerto serial:", e)
    exit()
 
print("Conectado al ESP32...")
print("Gire en Circulos para calibrar+...")
time.sleep(2)

last_x_pos = 0
last_y_pos = 0
last_click = "released"
last_pressure = 0

while True:
    try:
        line = ser.readline().decode().strip()
        if not line:
            continue

        parts = line.split(",")
        if len(parts) != 4:
            continue

        mx = int(parts[0])*-1
        my = int(parts[1])*-1
        click = int(parts[2])
        pressure = int(parts[3])
        print(f"mx: {mx}, my: {my}, click: {last_click}, pressure: {pressure}")
        
        # Movimiento
        if mx > ZERO_ZONE or mx < (-ZERO_ZONE):
            x_move = mx
        else:
            x_move = 0

        if my > ZERO_ZONE or my < (-ZERO_ZONE):
            y_move = my
        else:
            y_move = 0

        mouse.move(x_move * SCALE, y_move * SCALE)

        # Click (flanco)
        if pressure > 1000000 and last_pressure < 1000000:
            mouse.press(Button.left)
            last_click = "pressed"
        elif pressure < 1000000 and last_pressure > 1000000:
            mouse.release(Button.left)
            last_click = "released"

        last_pressure = pressure

    except Exception as e:
        print("Error:", e)
        time.sleep(DELAY)
