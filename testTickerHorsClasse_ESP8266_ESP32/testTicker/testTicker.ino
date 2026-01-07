#include <Arduino.h>
#include <Ticker.h>

Ticker ticker;

// Callback pour le ticker
void callback() {
  Serial.println("Ticker déclenché !");
}

void setup() {
  Serial.begin(9600);
  
  // Démarrer le ticker avec une fréquence de 1 Hz (une fois par seconde)
  ticker.attach_ms(1000, callback);
}

void loop() {
  // Ne rien faire dans la boucle principale
  delay(8000); // Attendre 8s
  // Arrêter le ticker après 
  
    ticker.detach(); // Arrêter le ticker
    Serial.println("Ticker arrêté !");
  }
