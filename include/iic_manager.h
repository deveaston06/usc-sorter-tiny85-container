#ifndef IIC_MANAGER_H
#define IIC_MANAGER_H

#include <Arduino.h>

static constexpr int8_t ALERT_PIN = 1; // PB1

static constexpr int EEPROM_UDID_OFFSET = 0; // 9 bytes: offsets 0..8

#define WAIT_FOR_RP2040_MS 650
#define SLOT_MS 6
#define MAX_STAGGER_MS 1350

#define CMD_LED_GREEN 0x10
#define CMD_LED_RED 0x11
#define CMD_LED_BLUE 0x12

#define PROTOCOL_VERSION 0x0001
#define DEVICE_TYPE_ATTINY85 0x0085
#define CAPABILITIES 0x01

#define RETRY_COUNT 3
#define DEBOUNCE_MS 20

void iic_init();
void iic_update();
void iic_writeUDID(uint32_t serialNumber); // first flash only

bool iic_isResolved();
uint8_t iic_getAddr();

#endif