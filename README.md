# 🖱️ ESP32 Serial Mouse Controller  
**Joystick + HX710B (Click por Succión)**

## 📐 Diagrama general del sistema

```
┌────────────┐      USB / Serial       ┌──────────────┐
│            │  ───────────────────▶  │              │
│   ESP32    │                         │   PC / SO    │
│            │  ◀───────────────────  │  Python App  │
└─────┬──────┘                          └──────────────┘
      │
      │
 ┌────┴───────────┐
 │                │
 │   Sensores     │
 │                │
 ├───────────────┤
 │ Joystick       │ → Movimiento
 │ HX710B         │ → Click (Succión)
 └────────────────┘
```

---

## 🔌 Diagrama de conexiones – ESP32

### 🎮 Joystick analógico

```
Joystick        ESP32
-----------------------
VCC     ─────▶  3.3V
GND     ─────▶  GND
VRx     ─────▶  GPIO 34
VRy     ─────▶  GPIO 35
```

---

### 🧪 HX710B – Sensor de presión

```
HX710B          ESP32
-----------------------
VCC     ─────▶  3.3V
GND     ─────▶  GND
DOUT    ─────▶  GPIO 33
SCK     ─────▶  GPIO 25
```

Sensor de presión conectado a HX710B:

```
Sensor +  ─────▶  A+
Sensor -  ─────▶  A-
```

---

## 📡 Protocolo Serial

Formato enviado por el ESP32:

```
MX,MY,CLICK,PRESSURE
```

Ejemplo:
```
15,-8,1,-9200
```

| Campo | Descripción |
|----|-------------|
| MX | Movimiento horizontal |
| MY | Movimiento vertical |
| CLICK | 1 = presionado |
| PRESSURE | Valor HX710B |

---

## ⚙️ Funcionamiento

1. El joystick controla el movimiento del cursor  
2. El HX710B detecta succión (presión negativa)  
3. El ESP32 envía datos por Serial  
4. Python interpreta los datos  
5. El sistema operativo recibe eventos de mouse  

---

## 🐍 Python

El script Python:
- Lee Serial
- Mueve el cursor
- Ejecuta click / release

Librerías:
```bash
pip install pyserial pyautogui
```

---

## 🎯 Objetivo

Proyecto open-source orientado a:
- Accesibilidad
- Bajo costo
- Educación
- Democratización del conocimiento

---

## 🚀 Próximas mejoras

- BLE HID directo
- Calibración gráfica
- Doble click / drag
- Perfiles de usuario


## Datos Importantes

1️⃣ Calibración automática

Al iniciar, el sistema:
- Lee los valores mínimos y máximos del joystick
- Ajusta el rango dinámico real del hardware
 
Esto evita problemas por:
- Diferencias entre joysticks
- Desalineaciones mecánicas

2️⃣ Click por succión (HX710B)

El sensor detecta presión negativa.
Se usa histéresis para evitar falsos clicks
Esto permite:
- Click estable
- Sin rebotes
- Menor fatiga