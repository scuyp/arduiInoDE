#include <Arduino.h>
#include <functional>
#include <Ticker.h>

Ticker ticker;

class Test {
public:
    void start() {
        Serial.begin(9600);
        delay(500);
        Serial.println("Hello1");
        doSomething();
        delay(500);
        ticker.attach_ms(1000, onTickerCallback, this); // Utilisez attach_ms pour spécifier le délai en millisecondes, this en parametre

    }

    static void onTickerCallback(Test* testInstance) {
        testInstance->doSomething(); // Appel de la méthode de l'instance
    }

    void doSomething() {
        Serial.println("Hello");
    }
};

void setup() {
    Serial.begin(9600);
    delay(500);
    Test t;
    delay(500);
    t.start();
}

void loop() {
    // Ne rien faire dans la boucle principale
}

