#include "ADS7128.h"
#define ADS7128_REG_CONFIG 0x01
ADS7128::ADS7128(uint8_t addr) {
  _i2cAddr = addr;
}

bool ADS7128::begin(TwoWire &wirePort) {
  _wire = &wirePort;
  _wire->begin();
  _wire->beginTransmission(_i2cAddr);
  return _wire->endTransmission() == 0;
}

uint16_t ADS7128::readChannel(uint8_t channel) {
  if (channel > 7) return 0;
  _wire->beginTransmission(_i2cAddr);
  _wire->write(ADS7128_REG_CONFIG);
  _wire->write(0x80 | (channel << 4));
  _wire->endTransmission();
  delay(10);
  _wire->requestFrom(_i2cAddr, 2);
  if (_wire->available() == 2) {
    uint16_t msb = _wire->read();
    uint16_t lsb = _wire->read();
    return ((msb & 0x0F) << 8) | lsb;
  }
  return 0;
}
