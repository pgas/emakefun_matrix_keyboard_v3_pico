#include "matrix_keyboard_v3.h"
#include <stdio.h>

namespace emakefun {

MatrixKeyboardV3::MatrixKeyboardV3(i2c_inst_t* i2c_instance, const uint8_t i2c_address)
    : i2c_instance_(i2c_instance), i2c_address_(i2c_address), key_(kKeyNone) {
}

MatrixKeyboardV3::ErrorCode MatrixKeyboardV3::Initialize() {
  ErrorCode ret = kUnknownError;
  
  // Try to communicate with the device up to 5 times
  for (uint8_t i = 0; i < 5; i++) {
    // Try to read a dummy byte to check if device is present
    uint8_t dummy;
    int result = i2c_read_blocking(i2c_instance_, i2c_address_, &dummy, 1, false);
    
    if (result >= 0) {
      ret = kOK;
      printf("Matrix Keyboard V3 initialized successfully at address 0x%02X\n", i2c_address_);
      return ret;
    } else if (result == PICO_ERROR_GENERIC) {
      ret = kI2cOtherError;
    } else if (result == PICO_ERROR_TIMEOUT) {
      ret = kI2cTimeout;
    } else {
      ret = kI2cReceivedNackOnTransmitOfAddress;
    }
    
    // Small delay between attempts
    sleep_ms(10);
  }
  
  printf("Failed to initialize Matrix Keyboard V3 at address 0x%02X (error: %u)\n", 
         i2c_address_, static_cast<uint32_t>(ret));
  return ret;
}

void MatrixKeyboardV3::Tick() {
  last_key_ = key_();
  key_ = ReadKey();
  // printf("Current key state: 0x%04X\n", static_cast<uint16_t>(key_()));
}

bool MatrixKeyboardV3::Pressed(const MatrixKeyboardV3::Key key) const {
  return (last_key_ & key) == 0 && (key_() & key) != 0;
}

bool MatrixKeyboardV3::Pressing(const MatrixKeyboardV3::Key key) const {
  return (last_key_ & key) != 0 && (key_() & key) != 0;
}

bool MatrixKeyboardV3::Released(const MatrixKeyboardV3::Key key) const {
  return (last_key_ & key) != 0 && (key_() & key) == 0;
}

bool MatrixKeyboardV3::Idle(const MatrixKeyboardV3::Key key) const {
  return (last_key_ & key) == 0 && (key_() & key) == 0;
}

MatrixKeyboardV3::KeyState MatrixKeyboardV3::GetKeyState(const Key key) const {
  if (Pressed(key)) {
    return kKeyStatePressed;
  } else if (Pressing(key)) {
    return kKeyStatePressing;
  } else if (Released(key)) {
    return kKeyStateReleased;
  }

  return kKeyStateIdle;
}

MatrixKeyboardV3::Key MatrixKeyboardV3::ReadKey() {
  Key key = kKeyNone;
  
  // Read key data from I2C device
  int result = i2c_read_blocking(i2c_instance_, i2c_address_, 
                                reinterpret_cast<uint8_t*>(&key), sizeof(key), false);
  
  if (result != sizeof(key)) {
    // Return kKeyNone on communication error
    return kKeyNone;
  }

  return key;
}

const char* MatrixKeyboardV3::KeyToString(const Key key) {
  switch (key) {
    case kKey0: return "0";
    case kKey1: return "1";
    case kKey2: return "2";
    case kKey3: return "3";
    case kKey4: return "4";
    case kKey5: return "5";
    case kKey6: return "6";
    case kKey7: return "7";
    case kKey8: return "8";
    case kKey9: return "9";
    case kKeyA: return "A";
    case kKeyB: return "B";
    case kKeyC: return "C";
    case kKeyD: return "D";
    case kKeyAsterisk: return "*";
    case kKeyNumberSign: return "#";
    case kKeyNone: return "None";
    default: return "Unknown";
  }
}

}  // namespace emakefun
