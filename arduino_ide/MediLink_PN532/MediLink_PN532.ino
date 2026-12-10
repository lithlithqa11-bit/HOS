#include <Wire.h>
#include <Adafruit_PN532.h>

#if defined(ESP32)
  #define SDA_PIN       8
  #define SCL_PIN       9
  #define BUZZER_PIN    14
  #define GREEN_LED_PIN 12
  #define RED_LED_PIN   13
#elif defined(ESP8266)
  #define SDA_PIN       4   // D2
  #define SCL_PIN       5   // D1
  #define BUZZER_PIN    14  // D5
  #define GREEN_LED_PIN 12  // D6
  #define RED_LED_PIN   13  // D7
#endif

Adafruit_PN532 nfc(-1, -1);

const String allowedCards[] = {
  "EEAD2303",
  "6A862C03",
  "29BB1E03",
  "95109102"
};
const int allowedCount = sizeof(allowedCards) / sizeof(allowedCards[0]);

bool isCardAllowed(String uid) {
  for (int i = 0; i < allowedCount; i++) {
    if (uid == allowedCards[i]) return true;
  }
  return false;
}

// نجاح سريع: أخضر + صفارتين
void playSuccess() {
  digitalWrite(GREEN_LED_PIN, HIGH);
  digitalWrite(BUZZER_PIN, HIGH);
  delay(80);
  digitalWrite(BUZZER_PIN, LOW);
  delay(60);
  digitalWrite(BUZZER_PIN, HIGH);
  delay(80);
  digitalWrite(BUZZER_PIN, LOW);
  delay(250);
  digitalWrite(GREEN_LED_PIN, LOW);
}

// خطأ سريع وواضح: أحمر + صفارة طويلة (نص ثانية)
void playError() {
  digitalWrite(RED_LED_PIN, HIGH);
  digitalWrite(BUZZER_PIN, HIGH);
  delay(500);
  digitalWrite(BUZZER_PIN, LOW);
  digitalWrite(RED_LED_PIN, LOW);
}

void setup() {
  Serial.begin(115200);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(GREEN_LED_PIN, OUTPUT);
  pinMode(RED_LED_PIN, OUTPUT);

  digitalWrite(BUZZER_PIN, LOW);
  digitalWrite(GREEN_LED_PIN, LOW);
  digitalWrite(RED_LED_PIN, LOW);

  Wire.begin(SDA_PIN, SCL_PIN);
  nfc.begin();

  if (!nfc.getFirmwareVersion()) {
    Serial.println("ERROR: PN532 not found!");
    playError();
    while (1) delay(1000);
  }

  Serial.println("PN532 Ready!");
  nfc.SAMConfig();
  playSuccess();
}

void loop() {
  uint8_t uid[7] = {0};
  uint8_t uidLength;

  // وقت انتظار 50ms بس حتى يستجيب فوراً
  if (nfc.readPassiveTargetID(PN532_MIFARE_ISO14443A, uid, &uidLength, 50)) {
    String cardUID = "";
    for (uint8_t i = 0; i < uidLength; i++) {
      if (uid[i] < 0x10) cardUID += "0";
      cardUID += String(uid[i], HEX);
    }
    cardUID.toUpperCase();

    Serial.print("UID:");
    Serial.println(cardUID);

    if (isCardAllowed(cardUID)) {
      Serial.println("STATUS:ACCESS GRANTED");
      playSuccess();
    } else {
      Serial.println("STATUS:ACCESS DENIED");
      playError();
    }

    delay(300); // استراحة بسيطة بس حتى ما يقرأ نفس البطاقة مرتين
  }
}