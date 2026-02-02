# ESP32 → Flask (API) + Dashboard (Docker)

Backend en **Flask** para recibir lecturas de un ESP32 por HTTP y mostrarlas en una página web que se actualiza cada segundo.

## Funcionalidades
- **POST** `/sensor_values`: recibe JSON `{ pot_value, voltage }`
- **GET** `/latest`: devuelve el último valor recibido
- **GET** `/`: dashboard web (actualiza cada 1s)

