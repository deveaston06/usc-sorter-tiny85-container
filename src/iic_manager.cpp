#include <iic_manager.h>
#include <arc_bus.h>
#include <led_manager.h>

static ARCBus bus;
static volatile uint8_t pendingLed = 0;
static bool wasResolved = false;

// Receive callback (ISR context), LED frame is [CMD_LED_x]
static void onReceive(int numBytes) {
  (void)numBytes;

  uint8_t cmd;
  if (ARCBus::copyLastRx(&cmd, 1) == 0)
    return;

  if (cmd == CMD_LED_GREEN || cmd == CMD_LED_RED || cmd == CMD_LED_BLUE)
    pendingLed = cmd;
}

void iic_writeUDID(uint32_t serialNumber) {
  uint8_t u[ARC_UDID_SIZE];
  u[0] = (uint8_t)(PROTOCOL_VERSION >> 8);
  u[1] = (uint8_t)(PROTOCOL_VERSION);
  u[2] = (uint8_t)(DEVICE_TYPE_ATTINY85 >> 8);
  u[3] = (uint8_t)(DEVICE_TYPE_ATTINY85);
  u[4] = (uint8_t)(serialNumber >> 24);
  u[5] = (uint8_t)(serialNumber >> 16);
  u[6] = (uint8_t)(serialNumber >> 8);
  u[7] = (uint8_t)(serialNumber);
  u[8] = CAPABILITIES;

  bus.enablePersistentUdid(EEPROM_UDID_OFFSET);
  bus.savePersistentUdid(u);
}

void iic_init() {
  bus.attachAlertPin(ALERT_PIN);
  bus.enablePersistentUdid(EEPROM_UDID_OFFSET);
  bus.loadPersistentUdid(nullptr);
  bus.setRetryAndTimingParameters(RETRY_COUNT, DEBOUNCE_MS, SLOT_MS, MAX_STAGGER_MS);

  delay(WAIT_FOR_RP2040_MS);

  bus.beginSlave(ARC_ADDR_DEFAULT, false);
  bus.onReceive(onReceive);
  bus.assertAlert();
}

void iic_update() {
  bus.update();

  noInterrupts();
  uint8_t cmd = pendingLed;
  pendingLed = 0;
  interrupts();

  if (cmd == CMD_LED_GREEN)
    led_setGreen();
  else if (cmd == CMD_LED_RED)
    led_setRed();
  else if (cmd == CMD_LED_BLUE)
    led_setBlue();

  bool resolved = bus.isResolved();
  if (resolved && !wasResolved)
    led_blinkRedOnAssignment();
  wasResolved = resolved;
}

bool iic_isResolved() { return bus.isResolved(); }

uint8_t iic_getAddr() { return bus.getSlaveAddress(); }