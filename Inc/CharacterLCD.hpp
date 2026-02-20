#ifdef __cplusplus

#ifndef __CHAR_LCD_LIB_H__
#define __CHAR_LCD_LIB_H__

#include "stm32f4xx_hal.h"

namespace CharacterLCD {
    class LCD_I2C {
    private:
        // static variables
        static const uint8_t LCD_BACKLIGHT = 0x08;
        static const uint8_t LCD_EN = 0x04;
        static const uint8_t LCD_RW = 0x02;
        static const uint8_t LCD_RS = 0x01;

        enum COMMANDS : uint8_t{
            CLEAR_DISPLAY = 0x01,
            RETURN_HOME = 0x02,
            ENTRY_MODE_SET = 0x04,
            DISPLAY_CONTROL = 0x08,
            CURSOR_SHIFT = 0x10,
            FUNCTION_SET = 0x20,
            SET_CGRAM_ADDR = 0x40,
            SET_DDRAM_ADDR = 0x80,
        };

        static const uint8_t LCD_DEFAULT_ADDRESS =  0x27 << 1;

        // variables
        I2C_HandleTypeDef* _hi2c;
        uint8_t _address;
        uint8_t _cols;
        uint8_t _rows;

        uint8_t _backlight = 0x08;

        //functions
        void sendData(uint8_t data, uint8_t mode) const;
    public:
        LCD_I2C(I2C_HandleTypeDef* i2c, uint8_t Address = LCD_DEFAULT_ADDRESS);
        void initialize(uint8_t cols = 16, uint8_t rows = 2);

        void sendCommand(uint8_t command) const;
        void sendChar(uint8_t ch) const;

        void print(const char * str) const;

        void clearDisplay() const;
        void returnHome() const;
        void setCursor(uint8_t col, uint8_t row) const;
    };
}

#endif // __CHAR_LCD_LIB_H__

#endif // __cplusplus