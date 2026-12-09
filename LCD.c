// Inicialização do LCD
#include <stdint.h>
#include "airm_flayer.h"   // HAL + extern hi2c1 + prototipos do LCD
#include "main.h"

// Endereco I2C do modulo PCF8574 (teste 0x27 ou 0x3F deslocados em 1 bit) 
#define LCD_I2C_ADDR      (0x27 << 1)
#define LCD_BACKLIGHT     0x08
#define LCD_ENABLE        0x04
#define LCD_RS_CMD        0x00
#define LCD_RS_DATA       0x01

static uint8_t lcd_luz = LCD_BACKLIGHT;   // estado atual da luz de fundo

static void lcd_i2c_write_nibble(uint8_t nibble_high, uint8_t rs){
    uint8_t data = (nibble_high & 0xF0) | rs | lcd_luz;
    HAL_I2C_Master_Transmit(&hi2c1, LCD_I2C_ADDR, &data, 1, 100);
    
    data |= LCD_ENABLE;
    HAL_I2C_Master_Transmit(&hi2c1, LCD_I2C_ADDR, &data, 1, 100);
    HAL_Delay(1);
    
    data &= (uint8_t)(~LCD_ENABLE);
    HAL_I2C_Master_Transmit(&hi2c1, LCD_I2C_ADDR, &data, 1, 100);
}

static void lcd_i2c_send_byte(uint8_t byte, uint8_t rs) {
    lcd_i2c_write_nibble(byte & 0xF0, rs);
    lcd_i2c_write_nibble((uint8_t)(byte << 4), rs);
}

void LCD_Init(void) {
    HAL_Delay(50);

    lcd_i2c_write_nibble(0x30, LCD_RS_CMD);
    HAL_Delay(5);
    lcd_i2c_write_nibble(0x30, LCD_RS_CMD);
    HAL_Delay(1);
    lcd_i2c_write_nibble(0x30, LCD_RS_CMD);
    HAL_Delay(1);
    lcd_i2c_write_nibble(0x20, LCD_RS_CMD);
    HAL_Delay(1);

    lcd_i2c_send_byte(0x28, LCD_RS_CMD); // 4 bits, 2 linhas, fonte 5x8
    lcd_i2c_send_byte(0x0C, LCD_RS_CMD); // Display ligado, cursor desligado
    lcd_i2c_send_byte(0x01, LCD_RS_CMD); // Limpa tela
    HAL_Delay(2);
    lcd_i2c_send_byte(0x06, LCD_RS_CMD); // Incrementa cursor
}

void LCD_Clear(void) {
    lcd_i2c_send_byte(0x01, LCD_RS_CMD);
    HAL_Delay(2);
}

void LCD_Home(void) {
    lcd_i2c_send_byte(0x02, LCD_RS_CMD);
    HAL_Delay(2);
}

void LCD_SetCursor(uint8_t lin, uint8_t col) {
    uint8_t base = (lin == 0) ? 0x00 : 0x40;
    if (col > 15) {
        col = 15;
    }
    lcd_i2c_send_byte((uint8_t)(0x80 | (base + col)), LCD_RS_CMD);
}

// Liga (1) ou apaga (0) a luz de fundo - usado no estado DESLIGADO
void LCD_Backlight(uint8_t ligar) {
    lcd_luz = ligar ? LCD_BACKLIGHT : 0;
    HAL_I2C_Master_Transmit(&hi2c1, LCD_I2C_ADDR, &lcd_luz, 1, 100);
}

void LCD_Print(const char *str) {
    while (*str) {
        lcd_i2c_send_byte((uint8_t)(*str), LCD_RS_DATA);
        str++;
    }
}
