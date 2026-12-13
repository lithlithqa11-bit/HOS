#include <Adafruit_PN532.h>
#include <Wire.h>

// نفس منافذ مشروع  MediLink
constexpr int8_t SDA_PIN = 8;
constexpr int8_t SCL_PIN = 9;
constexpr int8_t BUZZER_PIN = 4;
constexpr int8_t GREEN_LED_PIN = 7;
constexpr int8_t RED_LED_PIN = 6;

Adafruit_PN532 nfc(-1, -1, &Wire);
bool pn532Ok = false;

void printMenu() {
  Serial.println(F("\n=== فحص عتاد ESP32-S3 + PN532 ==="));
  Serial.println(F("اكتب الرقم في Serial Monitor واضغط Enter:"));
  Serial.println(F("  1 -> فحص الليد الاخضر (GPIO 5) لمدة ثانيتين"));
  Serial.println(F("  2 -> فحص الليد الاحمر (GPIO 6) لمدة ثانيتين"));
  Serial.println(F("  3 -> فحص البزر / الصوت (GPIO 4)"));
  Serial.println(F("  4 -> فحص قراءة بطاقة PN532 (انتظار 5 ثوانٍ)"));
  Serial.println(F("  5 -> فحص شامل (الكل بالترتيب)"));
  Serial.println(F("=================================="));
}

void testGreenLed() {
  Serial.println(F("[فحص] تشغيل الليد الاخضر (GPIO 5) لمدة ثانيتين..."));
  digitalWrite(RED_LED_PIN, LOW);
  digitalWrite(GREEN_LED_PIN, HIGH);
  delay(2000);
  digitalWrite(GREEN_LED_PIN, LOW);
  Serial.println(F("[انتهى] اطفاء الليد الاخضر."));
}

void testRedLed() {
  Serial.println(F("[فحص] تشغيل الليد الاحمر (GPIO 6) لمدة ثانيتين..."));
  digitalWrite(GREEN_LED_PIN, LOW);
  digitalWrite(RED_LED_PIN, HIGH);
  delay(2000);
  digitalWrite(RED_LED_PIN, LOW);
  Serial.println(F("[انتهى] اطفاء الليد الاحمر."));
}

void testBuzzer() {
  Serial.println(F("[فحص] تشغيل البزر (GPIO 4)..."));
  tone(BUZZER_PIN, 1800, 150);
  delay(200);
  tone(BUZZER_PIN, 2400, 200);
  delay(250);
  Serial.println(F("[انتهى] البزر."));
}

void testPN532() {
  if (!pn532Ok) {
    Serial.println(F("[خطأ] قارئ PN532 غير متصل على SDA=8 / SCL=9."));
    return;
  }
  Serial.println(F("[فحص] قرّب بطاقة NFC خلال 5 ثوانٍ..."));
  uint8_t uid[7] = {0};
  uint8_t uidLength = 0;
  if (nfc.readPassiveTargetID(PN532_MIFARE_ISO14443A, uid, &uidLength, 5000)) {
    Serial.print(F("[نجاح] تم قراءة UID: "));
    for (uint8_t i = 0; i < uidLength; i++) {
      if (uid[i] < 0x10)
        Serial.print('0');
      Serial.print(uid[i], HEX);
      if (i < uidLength - 1)
        Serial.print(':');
    }
    Serial.println();
  } else {
    Serial.println(F("[تنبيه] لم يتم تقريب اي بطاقة خلال 5 ثوانٍ."));
  }
}

void setup() {
  Serial.begin(115200);
  delay(800);

  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(GREEN_LED_PIN, OUTPUT);
  pinMode(RED_LED_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);
  digitalWrite(GREEN_LED_PIN, LOW);
  digitalWrite(RED_LED_PIN, LOW);

  Wire.begin(SDA_PIN, SCL_PIN);
  nfc.begin();
  uint32_t ver = nfc.getFirmwareVersion();
  if (ver) {
    pn532Ok = true;
    nfc.SAMConfig();
    Serial.print(F("PN532 متصل! الاصدار: 0x"));
    Serial.println((ver >> 16) & 0xFF, HEX);
  } else {
    Serial.println(F("تحذير: لم يتم العثور على PN532!"));
  }

  printMenu();
}

void loop() {
  if (!Serial.available())
    return;

  char cmd = Serial.read();
  if (cmd == '\r' || cmd == '\n' || cmd == ' ')
    return;

  if (cmd == '1') {
    testGreenLed();
  } else if (cmd == '2') {
    testRedLed();
  } else if (cmd == '3') {
    testBuzzer();
  } else if (cmd == '4') {
    testPN532();
  } else if (cmd == '5') {
    testGreenLed();
    delay(300);
    testRedLed();
    delay(300);
    testBuzzer();
    delay(300);
    testPN532();
  } else {
    printMenu();
  }
}
