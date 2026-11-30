#include <Arduino.h>

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <RTClib.h>
#include <DHT.h>

// Pin Definitions
#define DHTPIN 4
#define DHTTYPE DHT11
#define BUZZER_PIN 5
#define LED_PIN 18
#define BUTTON_PIN 19

// Objects
DHT dht(DHTPIN, DHTTYPE);
RTC_DS3231 rtc;
Adafruit_SSD1306 display(128, 64, &Wire, -1);
unsigned long lastAlarmCheck = 0;

// Variables
bool alarmActive = false;
unsigned long lastButtonPress = 0;
const long debounceDelay = 200;

// Snooze System Variables
int snoozeCount = 0;
bool isSnoozing = false;
unsigned long snoozeStartTime = 0;
const long snoozeDuration = 30000; 

// OLED Paging Variables
int displayPage = 0;
unsigned long lastPageSwitch = 0;
const long pageInterval = 4000;

// Demonstration reminder times in 24-hour format.
int alarm1_H = 9, alarm1_M = 0;
int alarm2_H = 14, alarm2_M = 0;
int alarm3_H = 19, alarm3_M = 0;

void checkTimeAndAlarms();
void triggerAlarm();
void checkButton();
void acknowledgeMedicine();
void updateDisplayNormal(DateTime now);
String getRemainingTime(DateTime now);
void handleButtonAction();

void setup() {
  Serial.begin(115200);
  Serial.println("\n--- System Booting Up ---");
  
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  
  digitalWrite(BUZZER_PIN, LOW);
  digitalWrite(LED_PIN, LOW);
  
  dht.begin();
  
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("[Error] OLED failed! Change address to 0x3D.");
  } else {
    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(WHITE);
    display.setCursor(10, 20);
    display.println("MEDICINE ALERT");
    display.setCursor(45, 35);
    display.println("SYSTEM");
    display.display();
    delay(3000); 
  }
  
  if (!rtc.begin()) {
    Serial.println("[Error] RTC module not found!");
  } else {
    if (rtc.lostPower()) {
      Serial.println("[Warning] RTC battery low or new! Auto-setting compile time.");
      rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
    }
  }
  
}

void loop() {
  const unsigned long now = millis();
  if (now - lastAlarmCheck >= 1000) {
    lastAlarmCheck = now;
    checkTimeAndAlarms();
  }

  checkButton();
}


void checkTimeAndAlarms() {
  DateTime now = rtc.now();
  
  if (alarmActive && isSnoozing) {
    if (millis() - snoozeStartTime >= snoozeDuration) {
      if (snoozeCount >= 3) {
         Serial.println("[Status] Max snoozes reached. Auto acknowledging.");
         acknowledgeMedicine();
      } else {
         isSnoozing = false; 
         triggerAlarm(); 
      }
    }
  }
  
  if ((now.hour() == alarm1_H && now.minute() == alarm1_M) ||
      (now.hour() == alarm2_H && now.minute() == alarm2_M) ||
      (now.hour() == alarm3_H && now.minute() == alarm3_M)) {
      
      if(now.second() == 0 && !alarmActive) { 
          snoozeCount = 0; 
          triggerAlarm();
      }
  }
  
  if(!alarmActive) {
      updateDisplayNormal(now);
  }
}

void triggerAlarm() {
  alarmActive = true;
  isSnoozing = false;
  
  digitalWrite(BUZZER_PIN, HIGH);
  digitalWrite(LED_PIN, HIGH);
  
  display.clearDisplay();
  display.setTextSize(2);
  display.setCursor(15, 10);
  display.println("MEDICINE");
  display.setCursor(35, 35);
  display.println("TIME!");
  display.display();
  
  // FIX: Sets V0 to 255 (Full ON) for the 0-255 Integer gauge/button
}

void checkButton() {
  int buttonState = digitalRead(BUTTON_PIN);
  if (buttonState == LOW && (millis() - lastButtonPress) > debounceDelay) {
    handleButtonAction();
    lastButtonPress = millis();
  }
}

void handleButtonAction() {
  if (alarmActive && !isSnoozing) {
    if (snoozeCount < 3) {
      snoozeCount++;
      isSnoozing = true;
      snoozeStartTime = millis();
      
      digitalWrite(BUZZER_PIN, LOW);
      digitalWrite(LED_PIN, LOW);
      
      display.clearDisplay();
      display.setTextSize(1);
      display.setCursor(0, 10);
      display.println("Snoozed!");
      display.setCursor(0, 30);
      display.printf("Attempt: %d/3\n", snoozeCount);
      display.setCursor(0, 50);
      display.println("Next ring in 30s");
      display.display();
      
      
    } else {
      acknowledgeMedicine(); 
    }
  }
}


void acknowledgeMedicine() {
  alarmActive = false;
  isSnoozing = false;
  snoozeCount = 0;
  
  digitalWrite(BUZZER_PIN, LOW);
  digitalWrite(LED_PIN, LOW);
  
  DateTime now = rtc.now();
  String remainStr = getRemainingTime(now);
  
  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(0, 10);
  display.println("Medicine Taken Success");
  display.setCursor(0, 35);
  display.println("Next Dose:");
  display.setCursor(0, 50);
  display.println(remainStr);
  display.display();
  
  
  delay(5000); 
}

String getRemainingTime(DateTime now) {
  int currentMins = now.hour() * 60 + now.minute();
  int a1Mins = alarm1_H * 60 + alarm1_M;
  int a2Mins = alarm2_H * 60 + alarm2_M;
  int a3Mins = alarm3_H * 60 + alarm3_M;
  
  int diff = 0;
  
  if (currentMins < a1Mins) {
    diff = a1Mins - currentMins;
  } else if (currentMins < a2Mins) {
    diff = a2Mins - currentMins;
  } else if (currentMins < a3Mins) {
    diff = a3Mins - currentMins;
  } else {
    diff = (24 * 60 - currentMins) + a1Mins;
  }
  
  int hOut = diff / 60;
  int mOut = diff % 60;
  
  return String(hOut) + "h " + String(mOut) + "m";
}

void updateDisplayNormal(DateTime now) {
  if (millis() - lastPageSwitch > pageInterval) {
    displayPage++;
    if (displayPage > 2) displayPage = 0; 
    lastPageSwitch = millis();
  }
  
  display.clearDisplay();
  display.setTextSize(1);
  
  if (displayPage == 0) {
    display.setCursor(0, 0);
    display.print("Current Time:");
    display.setCursor(0, 15);
    display.setTextSize(2);
    char tBuf[10];
    sprintf(tBuf, "%02d:%02d", now.hour(), now.minute());
    display.print(tBuf);
    
    display.setTextSize(1);
    display.setCursor(0, 40);
    float t = dht.readTemperature();
    float h = dht.readHumidity();
    display.print("Temp: "); display.print(t, 1); display.print("C");
    display.setCursor(0, 50);
    display.print("Hum:  "); display.print(h, 1); display.print("%");
    
  } else if (displayPage == 1) {
    display.setCursor(0, 0);
    display.println("-- Daily Schedule --");
    display.setCursor(0, 20);
    display.printf("Brkfst: %02d:%02d\n", alarm1_H, alarm1_M);
    display.setCursor(0, 35);
    display.printf("Lunch : %02d:%02d\n", alarm2_H, alarm2_M);
    display.setCursor(0, 50);
    display.printf("Dinner: %02d:%02d\n", alarm3_H, alarm3_M);
    
  } else if (displayPage == 2) {
    display.setCursor(0, 15);
    display.println("Next Medicine In:");
    display.setTextSize(2);
    display.setCursor(0, 35);
    display.print(getRemainingTime(now));
  }
  
  display.display();
}
