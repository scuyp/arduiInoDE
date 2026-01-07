#ifndef FILPILOTE4_H
#define FILPILOTE4_H
class FilPilote4 {
private:
    int gpioAlternancesPositives; 
    int gpioAlternancesNegatives;

public:
    FilPilote4(int gpioAlternancesPositives, int gpioAlternancesNegatives) {
        this->gpioAlternancesPositives = gpioAlternancesPositives;
        this->gpioAlternancesNegatives = gpioAlternancesNegatives;
        pinMode(this->gpioAlternancesPositives, OUTPUT);
        pinMode(this->gpioAlternancesNegatives, OUTPUT);
        confort(); // en confort au départ
    }

    void eco() {
    digitalWrite(this->gpioAlternancesPositives, HIGH);  //eco=2 alternances
    digitalWrite(this->gpioAlternancesNegatives, HIGH);
  }

  void confort() {
    digitalWrite(this->gpioAlternancesPositives, LOW);  // econfortco= rien
    digitalWrite(this->gpioAlternancesNegatives, LOW);
  }

    void horsGel() {
        digitalWrite(this->gpioAlternancesPositives, LOW); // Hors gel = alternance négative seulement
        digitalWrite(this->gpioAlternancesNegatives, HIGH);
    }

    void arret() {
        digitalWrite(this->gpioAlternancesPositives, HIGH); // arrêt = alternance positive seulement
        digitalWrite(this->gpioAlternancesNegatives, LOW);
    }
};
#endif // FILPILOTE4_H