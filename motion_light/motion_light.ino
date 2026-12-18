// Motion-activated light for an Arduino Uno. The status LED works without a relay.
constexpr byte kMotionPin = 8;
constexpr byte kRelayPin = 9;
constexpr unsigned long kHoldMs = 5000UL;

bool lightOn = false;
unsigned long lastMotionMs = 0;

void setLight(bool enabled) {
  lightOn = enabled;
  digitalWrite(kRelayPin, enabled ? LOW : HIGH);  // Active-low input
  digitalWrite(LED_BUILTIN, enabled ? HIGH : LOW);
}

void setup() {
  pinMode(kMotionPin, INPUT);
  digitalWrite(kRelayPin, HIGH);  // Preload the inactive level before enabling output
  pinMode(kRelayPin, OUTPUT);
  pinMode(LED_BUILTIN, OUTPUT);
  setLight(false);
}

void loop() {
  const unsigned long now = millis();
  if (digitalRead(kMotionPin) == HIGH) {
    lastMotionMs = now;
    if (!lightOn) setLight(true);
  } else if (lightOn && now - lastMotionMs >= kHoldMs) {
    setLight(false);
  }
}
