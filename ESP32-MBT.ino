#include <BluetoothSerial.h>
//bluetooth
BluetoothSerial SerialBT;
//variables
#define P_LED_TEST 20
bool LED_TEST = false;
//asignacion de pines y nombre del dispositivo
void setup() {
  Serial.begin(9600);
  SerialBT.begin("ESP32-BT");
}
//interpretacion de comandos
void loop() {
  if(SerialBT.available()){
    String cmd = SerialBT.readStringUntil('\n');
    cmd.trim();
    Serial.println("Comando recibido: " + cmd);
    //separador de comando y valor
    int separatorIndex = cmd.indexOf(':');
    if (separatorIndex > 0) {
      String key = cmd.substring(0, separatorIndex);
      String value = cmd.substring(separatorIndex + 1);
      Serial.println("Clave: " + key); //depuracion, ver si recibe el comando
      Serial.println("Valor: " + value); //depuracion, ver si recibe el valor
       //comandos
      if(key == "L_T" && value == "on"){
        LED_TEST = true;
      }
      else if(key == "L_T" && value == "off"){
        LED_TEST = false;
      }
    }
  }
  digitalWrite(P_LED_TEST, LED_TEST ? HIGH : LOW);
}
