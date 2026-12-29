# ESP32 Utilities (Wi-Fi & Bluetooth Classic)

Plantillas base en C++ listas para usar y adaptar en proyectos de IoT y control remoto. Incluyen ejemplos funcionales para alternar o encender/apagar un LED conectado al pin `GPIO 20` mediante **Wi-Fi (servidor HTTP)** y **Bluetooth Serial (SPP)**.

## Hardware requerido

* Placa basada en **ESP32** (nota: el ejemplo de Bluetooth usa `BluetoothSerial`, compatible con ESP32 clásico).
* LED con resistencia limitadora conectado al pin **`GPIO 20`** (`P_LED_TEST`).

## 1. Control vía Wi-Fi (Servidor HTTP)

Levanta un servidor web en el puerto `80` que permite consultar el estado del dispositivo y ejecutar comandos protegidos con un código de confirmación (`code_confirm`).

### Configuración previa

Edita las credenciales y el código de seguridad antes de cargar el sketch:

```cpp
const char* ssid = "TU_RED_WIFI";
const char* password = "TU_PASSWORD";
const char* code_confirm = "0000"; // Cambia este código por seguridad
```

### Rutas disponibles

| Ruta | Método | Parámetros | Respuesta | Descripción |
| :--- | :---: | :--- | :--- | :--- |
| `/` | `GET` | — | `200 Dispositivo en línea!` | Comprueba que el ESP32 está conectado |
| `/action` | `GET` | `cmd`, `code` | `200 Comando recibido: <cmd>` | Ejecuta una acción si el código coincide (`400` si faltan parámetros, `403` si el código es incorrecto) |

### Ejemplo de uso

Una vez conectado, revisa la IP asignada en el monitor serie (`9600` baudios) y abre en tu navegador o haz una petición `GET`:

```text
http://<IP_DEL_ESP32>/action?cmd=L_T&code=0000
```

* **`cmd=L_T`**: invierte el estado actual del LED en `GPIO 20` (`ON` / `OFF`).

---

## 2. Control vía Bluetooth Classic (`BluetoothSerial`)

Inicia el ESP32 como un dispositivo serial Bluetooth con el nombre **`ESP32-BT`**, ideal para comunicarse desde una terminal serial en Android o PC.

### Formato de comandos

Envía comandos terminados en salto de línea (`\n`) con el formato `clave:valor`:

| Comando | Acción |
| :--- | :--- |
| `L_T:on` | Enciende el LED en `GPIO 20` |
| `L_T:off` | Apaga el LED en `GPIO 20` |

### Depuración

El monitor serie (`9600` baudios) imprime el comando completo recibido, así como la clave y el valor separados después del carácter `:`.

---

## Notas rápidas antes de subir a producción

* En el sketch de **Bluetooth**, falta declarar `pinMode(P_LED_TEST, OUTPUT);` dentro de `setup()` para asegurar que el pin `GPIO 20` se configure correctamente como salida.
* En el sketch de **Wi-Fi**, evita subir contraseñas reales a GitHub; mantén `ssid` y `password` vacíos en la plantilla pública.
