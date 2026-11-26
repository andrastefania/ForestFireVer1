// #include "MyDHTSensor.h"
// #include "FlameSensor.h"
// #include "MQ2Sensor.h"
// #include "HallSensor.h"
// #include "PumpControl.h"

// void setup() {
//   Serial.begin(9600);
//   initDHT();
//   initFlame();
//   initMQ2();
//   initHall();
//   initPump();
// }

// void loop() {
//   float temp = readTemperature();
//   //float temp=23;
//   bool flameDetected = isFlameDetected();
//   int mq2Val = readMQ2();
//   bool hallDetected = isMagneticFieldDetected();

//   bool pumpActive = false;

//   if (!isnan(temp)) {
//     Serial.print("Temperatura: ");
//     Serial.println(temp);
//     if (!pumpActive && temp > 30 && flameDetected) {
//       Serial.println("🔥 ALERTA: Flacara detectata!");
//        pumpActive = true;
//       activatePump(10000);
//       pumpActive = false;
//     }
   
//     if (temp > 50) {
//       Serial.println("🌡️ ALERTA: Temperatura > 50°C !");
//     }
//   }

//   if (hallDetected) {
//     Serial.println("🧲 ALERTA: Camp magnetic detectat!");
//   }

//   Serial.print("CO (MQ-2): ");
//   Serial.println(mq2Val);
//   if (mq2Val > MQ2_THRESHOLD) {
//     Serial.println("💨 ALERTA: Fum detectat!");
//    // activatePump(10000);
//   }

//   delay(2000);
// }


//var 2 

// #include "MyDHTSensor.h"
// #include "FlameSensor.h"
// #include "MQ2Sensor.h"
// #include "HallSensor.h"
// #include "PumpControl.h"
// #include "WaterSensor.h"

// unsigned long lastTempCheck = 0;
// const unsigned long tempInterval = 1000; // 1s
// bool pumpActive = false;

// void setup() {
//   Serial.begin(9600);
//   initDHT();
//   initFlame();
//   initMQ2();
//   initHall();
//   initPump();
// }

// void loop() {
//   unsigned long now = millis();

//   // Verificare la fiecare 1s temperatura si flacara
//   if (now - lastTempCheck >= tempInterval) {
//     lastTempCheck = now;

//     float temp = readTemperature();
//     bool flameDetected = isFlameDetected();
//     int mq2Val = readMQ2();
//     bool hallDetected = isMagneticFieldDetected();

//     if (!isnan(temp)) {
//       Serial.print("Temperatura: ");
//       Serial.println(temp);

//       if (!pumpActive && temp > 30 && flameDetected && isWaterAvailable()) {
//         Serial.println("🔥 ALERTA: Flacara detectata!");
//         pumpActive = true;
//         activatePump(10000);
//       }
//       if(!isWaterAvailable() && pumpActive)
//       {
//           pumpActive = false;
//           stopPump();

//       }

//       if (temp > 50) {
//         Serial.println("🌡️ ALERTA: Temperatura > 50°C !");
//       }
//     }

//     if (hallDetected) {
//       Serial.println("🧲 ALERTA: Camp magnetic detectat!");
//     }

//     Serial.print("CO (MQ-2): ");
//     Serial.println(mq2Val);
//     if (mq2Val > MQ2_THRESHOLD && isWaterAvailable()) {
//       Serial.println("💨 ALERTA: Fum detectat!");
//       activatePump(10000);
//     }
//   }

//   // Nu mai folosim delay(); evitam blocarea
// }


// #include "MyDHTSensor.h"
// #include "FlameSensor.h"
// #include "MQ2Sensor.h"
// #include "HallSensor.h"
// #include "PumpControl.h"
// #include "WaterSensor.h"

// enum SystemState {
//   IDLE,
//   POMPA_PORNITA
// };

// SystemState currentState = IDLE;
// unsigned long pumpStartTime = 0;
// const unsigned long pumpDuration = 10000;

// void setup() {
//   Serial.begin(9600);
//   initDHT();
//   initFlame();
//   initMQ2();
//   initHall();
//   initPump();
//     //Serial.println("🟢 Cod actual incarcat: versiunea 1.4");

// }

// void loop() {
//   unsigned long now = millis();
//       Serial.println("sunt in la loop");

//   if (currentState == IDLE) {
//           Serial.println("sunt in la IDLE");

//     float temp = readTemperature();
//     bool flame = isFlameDetected();
//     int mq2 = readMQ2();

//     if (!isnan(temp) && temp > 30 && flame && isWaterAvailable()) {
//       Serial.println("🔥 Flacără detectată.");
//      startPump();
//        pumpStartTime = millis();
//       currentState = POMPA_PORNITA;
//     } else if (mq2 > MQ2_THRESHOLD && isWaterAvailable()) {
//       Serial.println("💨 Fum detectat.");
//       startPump();
//        pumpStartTime = millis();
//       currentState = POMPA_PORNITA;
//     }

//     if (isMagneticFieldDetected()) {
//       Serial.println("🧲 Camp magnetic detectat.");
//     }
//   }

//   if (currentState == POMPA_PORNITA) {
//           Serial.println("sunt in la Pompa");

//     if (!isWaterAvailable()) {
//       Serial.println("❌ Apă epuizată.");
//       stopPump();
//       currentState = IDLE;
//     } else if (now - pumpStartTime >= pumpDuration) {
//       Serial.println("⏱️ Timp expirare pompă.");
//       stopPump();
//       currentState = IDLE;
//     }
//   }
// }



#include "MyDHTSensor.h"
#include "FlameSensor.h"
#include "MQ2Sensor.h"
#include "HallSensor.h"
#include "PumpControl.h"
#include "WaterSensor.h"

enum SystemState {
  IDLE,
  POMPA_PORNITA
};

SystemState currentState = IDLE;

unsigned long pumpStartTime = 0;
const unsigned long pumpDuration = 10000;

unsigned long lastSensorCheck = 0;
const unsigned long checkInterval = 1000;  // 1s

bool isMeasuringWind = false;
unsigned long windMeasureStart = 0;
unsigned long lastWindCheck = 0;
const unsigned long WIND_CYCLE = 180000;    // 3 minute = 180.000 ms
const unsigned long WIND_DURATION = 60000;  // 1 minut = 60.000 ms




void setup() {
  Serial.begin(9600);
  initDHT();
  initFlame();
  initMQ2();
  initHall();
  initPump();
  initWaterSensor();
  
}

void loop() {
  unsigned long now = millis();

  if (now - lastSensorCheck >= checkInterval) {
    lastSensorCheck = now;

    Serial.println(currentState == IDLE ? "📥 Sunt în IDLE" : "⚙️  Pompa activă");

    if(isMagneticFieldDetected())
        Serial.print("detectat magnet"); 

    if (currentState == IDLE) {
      float temp = readTemperature();
      bool flame = isFlameDetected();
      int mq2 = readMQ2();
      bool apa = isWaterAvailable();

      Serial.print("🌡️ "); Serial.print(temp);
      Serial.print(" | 🔥 "); Serial.print(flame);
      Serial.print(" | 💧 "); Serial.print(apa);
      Serial.print(" | 💨 "); Serial.println(mq2);

      if (!isnan(temp) && temp > 27 && flame && apa) {

        startPump();
        pumpStartTime = now;
        currentState = POMPA_PORNITA;
        

      } else if (isSmokeDetected() && apa) {
        startPump();
        pumpStartTime = now;
        currentState = POMPA_PORNITA;
      
      }
    }


    if (currentState == POMPA_PORNITA) {
      if (!isWaterAvailable()) {
        stopPump();
        currentState = IDLE;
        Serial.println("❌ Fără apă. Oprit.");
      } else if (now - pumpStartTime >= pumpDuration) {
        stopPump();

        currentState = IDLE;
        Serial.println("⏱️ Pompa oprită — timeout.");
      }
    }
  }
    if (!isMeasuringWind && (now - lastWindCheck >= WIND_CYCLE)) {
    Serial.println("🌀 Încep măsurarea vântului timp de 1 minut...");
    startWindMeasurement();
    isMeasuringWind = true;
    windMeasureStart = now;
    lastWindCheck = now;
  }

  if (isMeasuringWind && (now - windMeasureStart >= WIND_DURATION)) {
    Serial.println("✅ Măsurare completă. Calcul viteză:");
    calculateWindSpeed();
    isMeasuringWind=false;
  }
}



