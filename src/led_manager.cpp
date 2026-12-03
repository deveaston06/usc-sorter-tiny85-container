#include <led_manager.h>

static uint8_t baseColor = COLOR_RED;
static uint8_t blinkToggles = 0;
static bool blinkOn = false;
static uint32_t lastToggleMs = 0;

static void writePin(int8_t pin, bool on) {
  if (pin < 0)
    return;
  uint8_t offLevel = (LED_ON_LEVEL == HIGH) ? LOW : HIGH;
  digitalWrite(pin, on ? LED_ON_LEVEL : offLevel);
}

static void writeColor(uint8_t color) {
  writePin(LED_R_PIN, color == COLOR_RED);
  writePin(LED_G_PIN, color == COLOR_GREEN);
  writePin(LED_B_PIN, color == COLOR_BLUE);
}

static void setBase(uint8_t color) {
  baseColor = color;
  if (blinkToggles == 0)
    writeColor(baseColor);
}

void led_init() {
  if (LED_R_PIN >= 0)
    pinMode(LED_R_PIN, OUTPUT);
  if (LED_G_PIN >= 0)
    pinMode(LED_G_PIN, OUTPUT);
  if (LED_B_PIN >= 0)
    pinMode(LED_B_PIN, OUTPUT);

  baseColor = COLOR_RED;
  blinkToggles = 0;
  writeColor(baseColor);
}

void led_setRed() { setBase(COLOR_RED); }
void led_setGreen() { setBase(COLOR_GREEN); }

// Blue is not wired on this board, so the command is ignored
void led_setBlue() {
  if (LED_B_PIN < 0)
    return;
  setBase(COLOR_BLUE);
}

void led_blinkRedOnAssignment() {
  blinkToggles = BLINK_TOGGLES;
  blinkOn = true;
  lastToggleMs = millis();
  writeColor(COLOR_RED);
}

void led_update() {
  if (blinkToggles == 0)
    return;
  if (millis() - lastToggleMs < BLINK_STEP_MS)
    return;

  lastToggleMs = millis();
  blinkOn = !blinkOn;
  blinkToggles--;

  if (blinkToggles == 0)
    writeColor(baseColor);
  else
    writeColor(blinkOn ? COLOR_RED : COLOR_OFF);
}