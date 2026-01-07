#include "FilPilote6.h"
FilPilote6 filPilote(4,3); // ligbne GPiO 3 et 4 , test du constructeur

void setup() {
Serial.begin(9600);
Serial.println("radiateur avec fil pilote sur gpio4 (+) et gpio3(-)");
Serial.println("le radiateur doit être en confort ... pendant 1s");
delay(1000);
Serial.println("confort-1");   
filPilote.confortMoins1();
delay(20000);
Serial.println("confort-2");   
filPilote.confortMoins2();
delay(20000);
Serial.println("Hors gel");   
filPilote.horsGel();
Serial.println("test unitaire terminé");
}


void loop()
{

}