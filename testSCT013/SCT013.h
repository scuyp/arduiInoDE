#include <Arduino.h>
#include <Ticker.h>

class SCT013 {
private:
  int pinCapteur;           // Broche GPIO à laquelle le capteur est connecté
  float sensibiliteSCT013;  // courant de référence pour la conversion ADC pour 1 volt
  float courantEfficace;    // Courant efficace mesuré
  float echantillons[20];   // Tableau pour stocker les échantillons
  int indexEchantillon;     // Index actuel pour l'ajout d'échantillons
  Ticker ticker;            //ticker ppour l'échantillonnage
public:
  // Constructeur
  SCT013(int pinCapteur, float sensibiliteSCT013)
    : pinCapteur(pinCapteur), sensibiliteSCT013(sensibiliteSCT013), courantEfficace(0) {
    pinMode(pinCapteur, INPUT);  // Configuration de la broche du capteur en entrée
  }

  // Méthode pour lire le courant instantané
  float lireCourantInstantannee() {
    int valeurAnalogique = analogRead(pinCapteur);  // Lecture de la valeur analogique

    // Conversion de la valeur analogique en tension (en volts)
    float tension = (float)valeurAnalogique / 4095.0 * 3.3;  // Tension réf = 3,3V qui coreespond à 4095 sur ADC

    //  courant mesuré (en ampères) proportionnel à la tension selon sensibilité SCT013
    float courant = tension * sensibiliteSCT013;  //
    //Serial.print(".");  //pour test
    return courant;
  }

  // Méthode pour échantillonner le courant à 1 kHz et conserver les 20 dernières mesures dans le tableau
  void demarrerEchantillonnage() {
    indexEchantillon = 0;                            // Réinitialiser l'index de l'échantillon à 0
    ticker.attach_ms(1, onTickerCallback, this);  // Démarrer le ticker avec une fréquence de 1 kHz, appel callback avec parametre = this
  }

  // callback pour le ticker, reçoit en paramtre l'objet en cours
  static void onTickerCallback(SCT013* objet) {
    objet->echantillonnerCourant();  // Appel de la méthode qui fait une acquisition
  }


  // Fonction  qui lit le courant instantannée et le stocke dans le tableau echatillon en ne gardant que les 20 dernières mesures
  void echantillonnerCourant() {
    float courantInstantane = lireCourantInstantannee();  // Lire le courant instantané
    echantillons[indexEchantillon] = courantInstantane;   // Ajouter l'échantillon au tableau
    indexEchantillon = (indexEchantillon + 1) % 20;       // Incrémenter l'index de l'échantillon et le ramener à 0 si nécessaire on garde 20 mesures!
  }

  // Méthode pour calculer et retourner le courant efficace à partir des échantillons
  float lireCourantEfficace() {
    float sommeCarres = 0;
    // Calculer la somme des carrés des échantillons
    for (int i = 0; i < 20; i++) {
      sommeCarres += echantillons[i] * echantillons[i];
    }
    // Calculer la moyenne des carrés
    float moyenneCarres = sommeCarres / 20;
    // Calculer la racine carrée de la moyenne des carrés pour obtenir le courant efficace
    courantEfficace = sqrt(moyenneCarres);
    return courantEfficace;
  }
  // Méthode pour calculer et retourner le courant efficace à partir des échantillons en recherchant Imax
  float lireCourantEfficaceSinus() {
    float Imax = 0;
    // Recherche de Imax dans les échantillons
    for (int i = 0; i < 20; i++) {
      if (echantillons[i] > Imax) {
        Imax = echantillons[i];
      }
    }
    // Calculer le courant efficace à partir de Imax
    courantEfficace = Imax / sqrt(2);  // Pour un signal sinusoïdal, la valeur efficace est égale à Imax / racine(2)
    return courantEfficace;
  }
};
