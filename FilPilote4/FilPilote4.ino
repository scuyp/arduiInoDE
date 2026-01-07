#include "FilPilote4.h"
FilPilote4 filPilote(4,3); // ligbne GPiO 3 et 4 , test du constructeur
void setup() {
Serial.begin(115200);
Serial.println("radiateur avec fil pilote sur gpio4 (+) et gpio3(-)");
Serial.println("le radiateur doit être en confort ... pendant 5s");
delay(5000);
filPilote.eco();
Serial.println("le radiateur doit être en eco ... pendant 5s");
delay(5000);
filPilote.arret();
Serial.println("le radiateur doit être en arret ... pendant 5s");
delay(5000);
filPilote.horsGel();
Serial.println("le radiateur doit être en horsgel ... pendant 5s");
delay(5000);
Serial.println("test unitaire terminé");
}


void loop()
{

}