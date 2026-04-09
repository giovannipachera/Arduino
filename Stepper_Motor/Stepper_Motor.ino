#include <IRremote.hpp>
#include <Stepper.h>

#define IR_PIN       2
#define STEPS_PER_REV 2048   // ULN2003 + stepper 28BYJ-48

// Velocità in RPM (abbassala se il motore vibra)
#define RPM 10

// I tuoi codici IR reali
#define BTN_FORWARD  0xF609FF00
#define BTN_BACKWARD 0xF807FF00
#define BTN_STOP     0xBF40FF00

// Pin IN1-IN4 del driver ULN2003
Stepper stepper(STEPS_PER_REV, 8, 10, 9, 11);

void setup() {
  Serial.begin(9600);
  IrReceiver.begin(IR_PIN, ENABLE_LED_FEEDBACK);
  stepper.setSpeed(RPM);
  Serial.println("Pronto! Premi freccia su/giu sul telecomando.");
}

void loop() {
  if (IrReceiver.decode()) {
    long code = IrReceiver.decodedIRData.decodedRawData;

    if (code == BTN_FORWARD) {
      Serial.println("{\"dir\":\"forward\"}");
      stepper.step(512);   // 1/4 di giro avanti
    }
    else if (code == BTN_BACKWARD) {
      Serial.println("{\"dir\":\"backward\"}");
      stepper.step(-512);  // 1/4 di giro indietro
    }
    else if (code == BTN_STOP) {
      Serial.println("{\"dir\":\"stop\"}");
      // non fa nulla, si ferma da solo
    }

    IrReceiver.resume();
  }
}
