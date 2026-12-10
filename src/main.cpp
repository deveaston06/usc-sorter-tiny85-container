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

  iic_init();
}

void loop() {
  iic_update();
  led_update();
}