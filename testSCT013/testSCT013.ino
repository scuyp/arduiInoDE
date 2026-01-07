#include <Arduino.h>
#include <functional>
#include "SCT013.h"
#include <Ticker.h>

Ticker ticker;

SCT013 sct013(A0, 10);  // Initialisation avec la broche A0 et une sensibilité de 10A/V (exemple)

void setup() {
  Serial.begin(115200);


  // Démarrer l'échantillonnage
  sct013.demarrerEchantillonnage();
}

void loop() {
  // Attendre 5 secondes pour collecter des échantillons
  delay(1000);



  // Lire le courant efficace en utilisant la méthode avec recherche de l'Imax
  float courantEfficace = sct013.lireCourantEfficace();

  // Afficher le résultat
  Serial.print("Courant efficace : ");
  Serial.print(courantEfficace);
  Serial.println(" A");
}
