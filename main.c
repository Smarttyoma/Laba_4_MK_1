#include "stm32f10x.h"

// Определение пинов
#define SSD1306_CS_PIN     GPIO_Pin_4   // PA4
#define SSD1306_DC_PIN     GPIO_Pin_1   // PA1  
#define SSD1306_RESET_PIN  GPIO_Pin_2   // PA2

// Команды дисплея
#define SSD1306_DISPLAYOFF 0xAE
#define SSD1306_DISPLAYON 0xAF
#define SSD1306_SETDISPLAYCLOCKDIV 0xD5
#define SSD1306_SETMULTIPLEX 0xA8
#define SSD1306_SETDISPLAYOFFSET 0xD3
#define SSD1306_SETSTARTLINE 0x40
#define SSD1306_CHARGEPUMP 0x8D
#define SSD1306_MEMORYMODE 0x20
#define SSD1306_SEGREMAP 0xA0
#define SSD1306_COMSCANDEC 0xC8
#define SSD1306_SETCOMPINS 0xDA
#define SSD1306_SETCONTRAST 0x81
#define SSD1306_SETPRECHARGE 0xD9
#define SSD1306_SETVCOMDETECT 0xDB
#define SSD1306_DEACTIVATE_SCROLL 0x2E
#define SSD1306_COLUMNADDR 0x21
#define SSD1306_PAGEADDR 0x22

// Задержка
void delay_ms(uint32_t ms) {
    for(uint32_t i = 0; i < ms * 1000; i++) {
        __asm__("nop");
    }
}

// Инициализация SPI1
void SPI1_Init(void) {
    // Включение тактирования
    RCC->APB2ENR |= RCC_APB2ENR_SPI1EN | RCC_APB2ENR_IOPAEN;
    
    // Настройка пинов SPI1
    GPIOA->CRL &= ~(GPIO_CRL_CNF5 | GPIO_CRL_MODE5);
    GPIOA->CRL |= GPIO_CRL_CNF5_1 | GPIO_CRL_MODE5; // PA5=SCK
    
    GPIOA->CRL &= ~(GPIO_CRL_CNF7 | GPIO_CRL_MODE7);
    GPIOA->CRL |= GPIO_CRL_CNF7_1 | GPIO_CRL_MODE7; // PA7=MOSI
    
    // Управляющие пины
    GPIOA->CRL &= ~(GPIO_CRL_CNF1 | GPIO_CRL_MODE1);
    GPIOA->CRL |= GPIO_CRL_MODE1; // PA1=DC
    
    GPIOA->CRL &= ~(GPIO_CRL_CNF2 | GPIO_CRL_MODE2);
    GPIOA->CRL |= GPIO_CRL_MODE2; // PA2=RESET
    
    GPIOA->CRL &= ~(GPIO_CRL_CNF4 | GPIO_CRL_MODE4);
    GPIOA->CRL |= GPIO_CRL_MODE4; // PA4=CS
    
    // Конфигурация SPI1
    SPI1->CR1 = SPI_CR1_CPOL | SPI_CR1_CPHA | SPI_CR1_MSTR |
                SPI_CR1_BR_2 | SPI_CR1_BR_1 | SPI_CR1_BR_0 |
                SPI_CR1_SSM | SPI_CR1_SSI;
    
    SPI1->CR1 |= SPI_CR1_SPE;
}

// Отправка байта по SPI
void SPI1_Write(uint8_t data) {
    while(!(SPI1->SR & SPI_SR_TXE));
    SPI1->DR = data;
}

// Отправка команды дисплею
void display_cmd(uint8_t cmd) {
    GPIOA->ODR &= ~SSD1306_CS_PIN;  // CS=0
    GPIOA->ODR &= ~SSD1306_DC_PIN;  // DC=0
    delay_ms(1);
    SPI1_Write(cmd);
    GPIOA->ODR |= SSD1306_CS_PIN;   // CS=1
}

// Отправка данных дисплею
void display_data(uint8_t data) {
    GPIOA->ODR &= ~SSD1306_CS_PIN;  // CS=0
    GPIOA->ODR |= SSD1306_DC_PIN;   // DC=1
    delay_ms(1);
    SPI1_Write(data);
    GPIOA->ODR |= SSD1306_CS_PIN;   // CS=1
}

// Инициализация дисплея
void SSD1306_Init(void) {
    // Сброс
    GPIOA->ODR &= ~SSD1306_RESET_PIN;
    delay_ms(10);
    GPIOA->ODR |= SSD1306_RESET_PIN;
    delay_ms(10);
    
    // Инициализация
    display_cmd(SSD1306_DISPLAYOFF);
    display_cmd(SSD1306_SETDISPLAYCLOCKDIV);
    display_cmd(0x80);
    display_cmd(SSD1306_SETMULTIPLEX);
    display_cmd(0x3F);
    display_cmd(SSD1306_SETDISPLAYOFFSET);
    display_cmd(0x00);
    display_cmd(SSD1306_SETSTARTLINE | 0x00);
    display_cmd(SSD1306_CHARGEPUMP);
    display_cmd(0x14);
    display_cmd(SSD1306_MEMORYMODE);
    display_cmd(0x00);
    display_cmd(SSD1306_SEGREMAP | 0x01);
    display_cmd(SSD1306_COMSCANDEC);
    display_cmd(SSD1306_SETCOMPINS);
    display_cmd(0x12);
    display_cmd(SSD1306_SETCONTRAST);
    display_cmd(0xCF);
    display_cmd(SSD1306_SETPRECHARGE);
    display_cmd(0xF1);
    display_cmd(SSD1306_SETVCOMDETECT);
    display_cmd(0x40);
    display_cmd(SSD1306_DEACTIVATE_SCROLL);
    display_cmd(SSD1306_DISPLAYON);
}

// Очистка дисплея
void SSD1306_Clear(void) {
    display_cmd(SSD1306_COLUMNADDR);
    display_cmd(0);
    display_cmd(127);
    display_cmd(SSD1306_PAGEADDR);
    display_cmd(0);
    display_cmd(7);
    
    for(uint16_t i = 0; i < 1024; i++) {
        display_data(0x00);
    }
}

// Шахматная доска
void Display_Chessboard(void) {
    display_cmd(SSD1306_COLUMNADDR);
    display_cmd(0);
    display_cmd(127);
    display_cmd(SSD1306_PAGEADDR);
    display_cmd(0);
    display_cmd(7);
    
    for(uint8_t page = 0; page < 8; page++) {
        for(uint8_t col = 0; col < 128; col++) {
            if((page % 2 == 0 && col % 2 == 0) || (page % 2 == 1 && col % 2 == 1)) {
                display_data(0xAA);
            } else {
                display_data(0x55);
            }
        }
    }
}

// Главная функция
int main(void) {
    SPI1_Init();
    
    GPIOA->ODR |= SSD1306_CS_PIN | SSD1306_RESET_PIN;
    GPIOA->ODR &= ~SSD1306_DC_PIN;
    
    delay_ms(100);
    SSD1306_Init();
    delay_ms(100);
    
    while(1) {
        Display_Chessboard();
        delay_ms(3000);
        SSD1306_Clear();
        delay_ms(1000);
    }
}

// Пустые обработчики прерываний
void NMI_Handler(void) {}
void HardFault_Handler(void) { while(1); }
void SVC_Handler(void) {}
void PendSV_Handler(void) {}
void SysTick_Handler(void) {}