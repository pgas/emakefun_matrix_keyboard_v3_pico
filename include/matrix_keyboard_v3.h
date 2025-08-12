#ifndef EMAKEFUN_MATRIX_KEY_BOARD_V3_H_
#define EMAKEFUN_MATRIX_KEY_BOARD_V3_H_

#include "pico/stdlib.h"
#include "hardware/i2c.h" // Added to define i2c_inst_t
#include <stdint.h>
#include "debouncer.h"

namespace emakefun {
/**
 * @brief Matrix Keyboard V3 for Raspberry Pi Pico
 * @class MatrixKeyboardV3
 */
class MatrixKeyboardV3 {
 public:
  /**
   * @brief Default I2C address
   */
  static constexpr uint8_t kDefaultI2cAddress = 0x65; /**< 0x65: Default I2C address */

  /**
   * @enum ErrorCode
   * @brief Error codes
   */
  enum ErrorCode : uint32_t {
    kOK = 0,                                  /**< 0: Success */
    kI2cDataTooLongToFitInTransmitBuffer = 1, /**< 1: I2C data too long to fit in transmit buffer */
    kI2cReceivedNackOnTransmitOfAddress = 2,  /**< 2: Received NACK on transmit of address */
    kI2cReceivedNackOnTransmitOfData = 3,     /**< 3: Received NACK on transmit of data */
    kI2cOtherError = 4,                       /**< 4: Other I2C error */
    kI2cTimeout = 5,                          /**< 5: I2C communication timeout */
    kInvalidParameter = 6,                    /**< 6: Invalid parameter */
    kUnknownError = 7,                        /**< 7: Unknown error */
  };

  /**
   * @enum Key
   * @brief Key values
   */
  enum Key : uint16_t {
    kKeyNone = static_cast<Key>(0),             /**< No key pressed */
    kKey0 = static_cast<Key>(1) << 7,           /**< Key 0 */
    kKey1 = static_cast<Key>(1) << 0,           /**< Key 1 */
    kKey2 = static_cast<Key>(1) << 4,           /**< Key 2 */
    kKey3 = static_cast<Key>(1) << 8,           /**< Key 3 */
    kKey4 = static_cast<Key>(1) << 1,           /**< Key 4 */
    kKey5 = static_cast<Key>(1) << 5,           /**< Key 5 */
    kKey6 = static_cast<Key>(1) << 9,           /**< Key 6 */
    kKey7 = static_cast<Key>(1) << 2,           /**< Key 7 */
    kKey8 = static_cast<Key>(1) << 6,           /**< Key 8 */
    kKey9 = static_cast<Key>(1) << 10,          /**< Key 9 */
    kKeyA = static_cast<Key>(1) << 12,          /**< Key A */
    kKeyB = static_cast<Key>(1) << 13,          /**< Key B */
    kKeyC = static_cast<Key>(1) << 14,          /**< Key C */
    kKeyD = static_cast<Key>(1) << 15,          /**< Key D */
    kKeyAsterisk = static_cast<Key>(1) << 3,    /**< Key * (asterisk) */
    kKeyNumberSign = static_cast<Key>(1) << 11, /**< Key # (number sign) */
  };

  // Define all possible keys for easy iteration
  static constexpr Key all_keys[] = {
      kKey0,
      kKey1,
      kKey2,
      kKey3,
      kKey4,
      kKey5,
      kKey6,
      kKey7,
      kKey8,
      kKey9,
      kKeyA,
      kKeyB,
      kKeyC,
      kKeyD,
      kKeyAsterisk,
      kKeyNumberSign
  };

  /**
   * @enum KeyState
   * @brief Key states
   */
  enum KeyState : uint8_t {
    kKeyStateIdle,     /**< Key idle */
    kKeyStatePressed,  /**< Key pressed */
    kKeyStatePressing, /**< Key being held */
    kKeyStateReleased, /**< Key released */
  };

  /**
   * @brief Constructor
   * @param [in] i2c_instance I2C instance (i2c0 or i2c1)
   * @param [in] i2c_address Matrix keyboard I2C address, default is 0x65
   */
  explicit MatrixKeyboardV3(i2c_inst_t* i2c_instance, const uint8_t i2c_address = kDefaultI2cAddress);

  /**
   * @brief Initialize the matrix keyboard
   * @return Error code, see @ref ErrorCode
   */
  ErrorCode Initialize();

  /**
   * @brief Scan keys, call this function in the main loop before querying key states
   */
  void Tick();

  /**
   * @brief Check if a key was pressed (transition from not pressed to pressed)
   * @param key Key to check, see enum @ref Key
   * @return true if key was just pressed
   */
  bool Pressed(const Key key) const;

  /**
   * @brief Check if a key is being held down
   * @param key Key to check, see enum @ref Key
   * @return true if key is being held
   */
  bool Pressing(const Key key) const;

  /**
   * @brief Check if a key was released (transition from pressed to not pressed)
   * @param key Key to check, see enum @ref Key
   * @return true if key was just released
   */
  bool Released(const Key key) const;

  /**
   * @brief Check if a key is idle (not pressed)
   * @param key Key to check, see enum @ref Key
   * @return true if key is idle
   */
  bool Idle(const Key key) const;

  /**
   * @brief Get the current state of a key
   * @param key Key to check, see enum @ref Key
   * @return Key state, see enum @ref KeyState
   */
  KeyState GetKeyState(const Key key) const;

  /**
   * @brief Get a human-readable string for a key
   * @param key Key to convert
   * @return String representation of the key
   */
  static const char* KeyToString(const Key key);

 private:
  MatrixKeyboardV3(const MatrixKeyboardV3&) = delete;
  MatrixKeyboardV3& operator=(const MatrixKeyboardV3&) = delete;
  
  /**
   * @brief Read key data from the I2C device
   * @return Current key state
   */
  Key ReadKey();

  i2c_inst_t* i2c_instance_;
  const uint8_t i2c_address_;
  Debouncer<Key> key_;
  Key last_key_ = kKeyNone;
};
}  // namespace emakefun
#endif
