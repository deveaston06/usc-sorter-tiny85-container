#include <Arduino.h>
#include <iic_manager.h>
#include <led_manager.h>

// ─────────────────────────────────────────────────────────────
// SETUP
// ─────────────────────────────────────────────────────────────
void setup() {
  led_init();

  // ── FIRST TIME ONLY: write unique UDID to EEPROM ──────────
  // Uncomment, flash with unique serial per device, then recomment.
  // ATtiny doesn't need EEPROM.begin before EEPROM.write
  // iic_writeUDID(0x00000001); // device 1
  // iic_writeUDID(0x00000002); // device 2
  // iic_writeUDID(0x00000003); // device 3
  // iic_writeUDID(0x00000004); // device 4
  // iic_writeUDID(0x00000005); // device 5
  // iic_writeUDID(0x00000006); // device 6
  // iic_writeUDID(0x00000007); // device 7
  // iic_writeUDID(0x00000008); // device 8

  iic_init();
  // asserts ALERT triggers RP2040 to begin enumeration automatically.
}

// ─────────────────────────────────────────────────────────────
// LOOP
// ─────────────────────────────────────────────────────────────
void loop() {
  iic_update();
  // TinyWireS requires stop check if using TinyWireS library.
  // ATTinyCore Wire handles this internally — no extra call needed.
}
