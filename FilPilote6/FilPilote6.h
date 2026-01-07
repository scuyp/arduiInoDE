#ifndef FILPILOTE6_H
#define FILPILOTE6_H


#include <Arduino.h>
#include <Ticker.h>

class FilPilote6 {
private:
  Ticker ticker5min;   // durée 5min
  Ticker tickerSalve;  // durée 3 ou 7 sec
  int dureeSalve;      // 3 ou 7 sec
  int gpioAlternancesPositives;
  int gpioAlternancesNegatives;

public:
  FilPilote6(int gpioAlternancesPositives, int gpioAlternancesNegatives) {
    this->gpioAlternancesPositives = gpioAlternancesPositives;
    this->gpioAlternancesNegatives = gpioAlternancesNegatives;
    pinMode(this->gpioAlternancesPositives, OUTPUT);
    pinMode(this->gpioAlternancesNegatives, OUTPUT);
    confort();  // en confort au départ
  }

  void confort() {
    ticker5min.detach();  //arrêt des tickers
    tickerSalve.detach();
    digitalWrite(this->gpioAlternancesPositives, LOW);  // confortco= rien
    digitalWrite(this->gpioAlternancesNegatives, LOW);
  }

  void eco() {
    ticker5min.detach();  //arrêt des tickers
    tickerSalve.detach();
    digitalWrite(this->gpioAlternancesPositives, HIGH);  //eco=2 alternances
    digitalWrite(this->gpioAlternancesNegatives, HIGH);
  }

  void horsGel() {
    ticker5min.detach();  //arrêt des tickers
    tickerSalve.detach();
    digitalWrite(this->gpioAlternancesPositives, LOW);  // Hors gel = alternance négative seulement
    digitalWrite(this->gpioAlternancesNegatives, HIGH);
  }

  void arret() {
    ticker5min.detach();  //arrêt des tickers
    tickerSalve.detach();
    digitalWrite(this->gpioAlternancesPositives, HIGH);  // arrêt = alternance positive seulement
    digitalWrite(this->gpioAlternancesNegatives, LOW);
  }


  // Méthode confortMoins1 non bloquante
  void confortMoins1() {                                        // Mettre le radiateur en confort - 1°C , salve 3sec de 230vAC toutes les 5min
    dureeSalve = 3000;                                          //  3 secondes
    ticker5min.attach_ms(10000, onTicker5minCallback, this);  // toutes les 297sec on lance onTicker5minCallback avec parametre objet=this
  }
  static void onTicker5minCallback(FilPilote6* Objet) {
    Objet->salve230VAC();  // Appel de la méthode Salve230VAC de l'objet
  }

  void salve230VAC() {
    Serial.print(dureeSalve);
    Serial.println("sec pour la salve");                 //  pour le test seulement
    digitalWrite(this->gpioAlternancesPositives, HIGH);  //eco=2 alternances début de la salve 230vAC
    digitalWrite(this->gpioAlternancesNegatives, HIGH);
    tickerSalve.once_ms(dureeSalve, onTickerSalve, this);
  }
  static void onTickerSalve(FilPilote6* Objet) {
    Objet->stopSalve230VAC();  // Appel de la méthode Salve230VAC de l'objet
  }
  void stopSalve230VAC() {
    Serial.println("fin salve");                        //  pour le test seulement
    digitalWrite(this->gpioAlternancesPositives, LOW);  //eco=2 alternances début de la salve 230vAC
    digitalWrite(this->gpioAlternancesNegatives, LOW);
  }
  // Méthode confortMoins2 non bloquante
  void confortMoins2() {                                        // Mettre le radiateur en confort - 2°C,, salve 7sec de 230vAC toutes les 5min
    dureeSalve = 7000;                                          // 3 secondes
    ticker5min.attach_ms(10000, onTicker5minCallback, this);  // toutes les 293sec on lance onTicker5minCallback avec parametre objet=this
  }
};


#endif  // FILPILOTE6_H
