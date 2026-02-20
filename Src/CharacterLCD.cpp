#include "CharacterLCD.hpp"

namespace CharacterLCD {
    LCD_I2C::LCD_I2C(I2C_HandleTypeDef* i2c, uint8_t Address)
        : _hi2c(i2c), _address(Address)
    {

    }

    //public functions
    void LCD_I2C::initialize(uint8_t cols, uint8_t rows){
        // Initialize the LCD
        _cols = cols;
        _rows = rows;

        HAL_Delay(50);
        sendData(0x03, _backlight);
        HAL_Delay(5);
        sendData(0x03, _backlight);
        HAL_Delay(1);
        sendData(0x03, _backlight);
        HAL_Delay(1);

        // set lcd to 4 bit mode
        sendData(0x02, _backlight);
        HAL_Delay(1);

        sendCommand(0x28);
        HAL_Delay(1);

        sendCommand(0x08);
        HAL_Delay(1);

        sendCommand(0x01);
        HAL_Delay(1);

        sendCommand(0x03);
        HAL_Delay(1);

        sendCommand(0x0C);
        HAL_Delay(1);
    }

    void LCD_I2C::sendCommand(uint8_t command) const{
        // Send a command to the LCD

        sendData(command >> 4, _backlight);
        sendData(command, _backlight);
    }

    void LCD_I2C::sendChar(uint8_t ch) const{
        // Send a charater to the LCD

        sendData(ch >> 4, _backlight | LCD_RS);
        sendData(ch, _backlight | LCD_RS);
    }

    void LCD_I2C::print(const char * str) const{
        // Print a string to the LCD

        while(*str){
            sendChar(*str);

            ++str;
        }
    }

    void LCD_I2C::clearDisplay() const{
        // Clear the display
        sendCommand(CLEAR_DISPLAY);
        HAL_Delay(2);
    }

    void LCD_I2C::returnHome() const{
        // Return the cursor to the home position
        sendCommand(RETURN_HOME);
        HAL_Delay(2);
    }

    void LCD_I2C::setCursor(uint8_t col, uint8_t row) const{
        // Set the cursor to a specific position

        uint8_t row_offsets[] = {0x00, 0x40, 0x14, 0x54};

        if(row >= _rows){
            row = _rows - 1;
        }

        sendCommand(SET_DDRAM_ADDR | (col + row_offsets[row]));
    }

    // private functions

    void LCD_I2C::sendData(uint8_t data, uint8_t mode) const{
        // Send 4 bits to the LCD

        uint8_t arr[] = {0x00,};

        data <<= 4;

        arr[0] = (data | mode) | LCD_EN;
        arr[1] = (data | mode) & ~LCD_EN;

        HAL_I2C_Master_Transmit(_hi2c, _address, arr, 2,100);
    }
}