/* Smart Classroom — Entry/Exit count + Fire blink + Manual switch + Auto door (ESP8266 + Blynk)
   Pin & V-pin mapping (edit below if you want different pins)
*/

#define BLYNK_TEMPLATE_ID "TMPL3teMKX9NS"
#define BLYNK_TEMPLATE_NAME "EduSense"
#define BLYNK_AUTH_TOKEN "SEL_rQ9yUr-gVXgFvcRfD5xdd-TzR4Da"


#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>
#include <Servo.h>

// ---- Pin Setup ----


// Blynk auth token
char auth[] = "SEL_rQ9yUr-gVXgFvcRfD5xdd-TzR4Da";

// WiFi credentials
char ssid[] = "GALAXY A54 5G";
char pass[] = "12345678";

// Pin definitions
#define IR_ENTRY_PIN D4
#define IR_EXIT_PIN  D5
#define FIRE_PIN     D6
#define SERVO_PIN    D3

// Variables
int entryCount = 0;
bool lastEntryState = LOW;
bool lastExitState = LOW;
bool lastFireState = LOW;

// Servo
Servo doorServo;

// Blynk virtual pins
#define VLED_ENTRY  V0
#define VLED_EXIT   V1
#define VLED_COUNT  V2
#define VLED_FIRE   V4
#define VLED_MANUAL V3

BLYNK_WRITE(VLED_MANUAL) {
  int val = param.asInt();
  digitalWrite(LED_BUILTIN, val); // Control onboard LED as manual LED
}
int peopleCount = 0;  // global variable to count the number of people


void setup() {
  Serial.begin(115200);

  // Pin modes
  pinMode(IR_ENTRY_PIN, INPUT);
  pinMode(IR_EXIT_PIN, INPUT);
  pinMode(FIRE_PIN, INPUT);
  pinMode(LED_BUILTIN, OUTPUT);

  doorServo.attach(SERVO_PIN);
  doorServo.write(0); // Door closed initially

  Blynk.begin(auth, ssid, pass);
}

void loop() {
  Blynk.run();

  // --- Entry IR sensor ---
  bool entryState = digitalRead(IR_ENTRY_PIN);
  if (entryState == HIGH && lastEntryState == LOW) { // Rising edge
    entryCount++;
    Blynk.virtualWrite(VLED_ENTRY, HIGH);
    delay(200); // small blink
    Blynk.virtualWrite(VLED_ENTRY, LOW);

    // Send attendee count
    Blynk.virtualWrite(VLED_COUNT, entryCount);
    Blynk.logEvent("no_of_attendees", String("Entry detected. Count: ") + peopleCount);
    delay(500);


    // Open servo door for 2 sec
    doorServo.write(90);
    delay(2000);
    doorServo.write(0);
  }
  lastEntryState = entryState;

  // --- Exit IR sensor ---
  bool exitState = digitalRead(IR_EXIT_PIN);
  if (exitState == HIGH && lastExitState == LOW) {
    Blynk.virtualWrite(VLED_EXIT, HIGH);
    delay(200);
    Blynk.virtualWrite(VLED_EXIT, LOW);
  }
  lastExitState = exitState;

  // --- Fire sensor ---
  bool fireState = digitalRead(FIRE_PIN);
  if (fireState == HIGH && lastFireState == LOW) {
    Blynk.virtualWrite(VLED_FIRE, HIGH);
    Blynk.logEvent("fire_alert", "FIRE detected!");
    delay(500);
    Blynk.virtualWrite(VLED_FIRE, LOW);
  }
  lastFireState = fireState;
}