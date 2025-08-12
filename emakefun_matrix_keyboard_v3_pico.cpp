#include <stdio.h>
#include <vector>
#include "pico/stdlib.h"
#include "hardware/i2c.h"
#include "hardware/gpio.h"
#include "matrix_keyboard_v3.h"

// I2C Configuration for pins 9 and 10
// Pin 9 (GP6) = SDA
// Pin 10 (GP7) = SCL
// These pins use I2C1 peripheral
#define I2C_SDA_PIN 8
#define I2C_SCL_PIN 9
#define I2C_BAUDRATE 100000  // 100kHz

// Matrix Keyboard V3 I2C address
#define MATRIX_KEYBOARD_ADDRESS 0x65

/**
 * @brief Simple I2C bus scanner function
 */
std::vector<uint8_t> scan_i2c_bus(i2c_inst_t* i2c_instance) {
    std::vector<uint8_t> found_devices;
    
    printf("Scanning I2C bus...\n");
    printf("   0  1  2  3  4  5  6  7  8  9  A  B  C  D  E  F\n");
    
    for (int addr = 0; addr < (1 << 7); ++addr) {
        if (addr % 16 == 0) {
            printf("%02x ", addr);
        }
        
        // Skip reserved addresses
        if ((addr & 0x78) == 0 || (addr & 0x78) == 0x78) {
            printf("   ");
        } else {
            uint8_t dummy;
            int result = i2c_read_blocking(i2c_instance, addr, &dummy, 1, false);
            if (result >= 0) {
                printf("%02x ", addr);
                found_devices.push_back(addr);
            } else {
                printf("-- ");
            }
        }
        
        if (addr % 16 == 15) {
            printf("\n");
        }
    }
    
    printf("Found %zu device(s)\n", found_devices.size());
    return found_devices;
}

/**
 * @brief Example function demonstrating Matrix Keyboard V3 usage
 */
void example_matrix_keyboard(emakefun::MatrixKeyboardV3& keyboard) {
    printf("\n=== Matrix Keyboard V3 Example ===\n");
    
   
  
}

/**
 * @brief Main function
 */
int main() {
    // Initialize stdio for USB serial communication
    stdio_init_all();
   
    printf("\n=== Raspberry Pi Pico Matrix Keyboard V3 Project ===\n");
    printf("I2C pins: GP%d (SDA), GP%d (SCL)\n", I2C_SDA_PIN, I2C_SCL_PIN);
    printf("Using I2C1 peripheral\n");
    printf("Matrix Keyboard address: 0x%02X\n\n", MATRIX_KEYBOARD_ADDRESS);
    
    // Initialize I2C peripheral
    uint actual_baudrate = i2c_init(i2c0, I2C_BAUDRATE);
    
    // Set up GPIO pins for I2C
    gpio_set_function(I2C_SDA_PIN, GPIO_FUNC_I2C);
    gpio_set_function(I2C_SCL_PIN, GPIO_FUNC_I2C);
    
    // // Enable pull-ups on I2C pins
    gpio_pull_up(I2C_SDA_PIN);
    gpio_pull_up(I2C_SCL_PIN);
    
     printf("I2C initialized at %u Hz (requested %u Hz)\n", actual_baudrate, I2C_BAUDRATE);
    
    // Scan I2C bus to find connected devices
    printf("\nScanning for I2C devices...\n");
    auto found_devices = scan_i2c_bus(i2c0);
    
    if (!found_devices.empty()) {
        printf("\nFound devices at addresses: ");
        for (uint8_t addr : found_devices) {
            printf("0x%02X ", addr);
        }
        printf("\n");
    } else {
        printf("No I2C devices found.\n");
    }
    
    // Check if Matrix Keyboard V3 is found
    bool keyboard_found = false;
    for (uint8_t addr : found_devices) {
        if (addr == MATRIX_KEYBOARD_ADDRESS) {
            keyboard_found = true;
            break;
        }
    }
    
    if (keyboard_found) {
        printf("\nMatrix Keyboard V3 detected! Starting keyboard demo...\n");
        
        // Create Matrix Keyboard V3 instance
        emakefun::MatrixKeyboardV3 keyboard(i2c0, MATRIX_KEYBOARD_ADDRESS);
        
        // Initialize the keyboard
    auto init_result = keyboard.Initialize();
    if (init_result != emakefun::MatrixKeyboardV3::kOK) {
        printf("Failed to initialize Matrix Keyboard V3 (error: %u)\n", 
               static_cast<uint32_t>(init_result));
        return -1;
    }
    
    printf("Matrix Keyboard V3 initialized successfully!\n");
    printf("Press keys on the matrix keyboard...\n\n");
    
    
    
    uint32_t loop_count = 0;
    while (true) {
        // Update keyboard state
        keyboard.Tick();
        
        // Check all keys for state changes
        for (const auto& key : emakefun::MatrixKeyboardV3::all_keys) {
            auto state = keyboard.GetKeyState(key);
            
            switch (state) {
                case emakefun::MatrixKeyboardV3::kKeyStatePressed:
                    printf("Key %s PRESSED\n", emakefun::MatrixKeyboardV3::KeyToString(key));
                    break;
                case emakefun::MatrixKeyboardV3::kKeyStateReleased:
                    printf("Key %s RELEASED\n", emakefun::MatrixKeyboardV3::KeyToString(key));
                    break;
                case emakefun::MatrixKeyboardV3::kKeyStatePressing:
                    // Optionally report long presses every second
                    if (loop_count % 100 == 0) {
                        printf("Key %s HOLDING...\n", emakefun::MatrixKeyboardV3::KeyToString(key));
                    }
                    break;
                case emakefun::MatrixKeyboardV3::kKeyStateIdle:
                    // Key is idle, no action needed
                    break;
            }
        }
        
        // Small delay to prevent overwhelming the output and allow debouncing
        sleep_ms(10);  
       
    }
        
        
    } else {
        printf("\nMatrix Keyboard V3 not found at address 0x%02X.\n", MATRIX_KEYBOARD_ADDRESS);
        printf("Please check:\n");
        printf("1. Device is connected to GP%d (SDA) and GP%d (SCL)\n", I2C_SDA_PIN, I2C_SCL_PIN);
        printf("2. Device is powered correctly\n");
        printf("3. I2C address is correct (default: 0x%02X)\n", MATRIX_KEYBOARD_ADDRESS);
    }
    
  
    
    return 0;
}