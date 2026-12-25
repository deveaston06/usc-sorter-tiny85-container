#include <Arduino.h>
#include <iic_manager.h>
#include <led_manager.h>

void setup() {
  led_init();

  // First flash only: write a unique serial, then comment it out again
  // iic_writeUDID(0x00000001);
  // iic_writeUDID(0x00000002);
  // iic_writeUDID(0x00000003);
  // iic_writeUDID(0x00000004);
  // iic_writeUDID(0x00000005);
  // iic_writeUDID(0x00000006);
  // iic_writeUDID(0x00000007);
  // iic_writeUDID(0x00000008);

  // D5 Defect Table
  // C1 - 5, 105 (0x00000005 and 0x00000069) cannot be resolved on ARCBus 0.1.9 (mod 100, no round based stagger)
  // iic_writeUDID(0x00000005);
  // iic_writeUDID(0x00000069);
  // C2 - 196613, 786437 (0x00030005 and 0x000C0005) cannot be resolved on ARCBus 0.1.9 (no upper 16bit serial fold)
  // iic_writeUDID(0x00030005);
  // iic_writeUDID(0x000C0005);

  iic_init();
}

void loop() {
  iic_update();
  led_update();
}