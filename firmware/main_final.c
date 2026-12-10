#define F_CPU 8000000UL
#include <avr/io.h>
#include <util/delay.h>
#include <stdint.h>

#define LCD_BL 0x08

static uint8_t lcd_addr = 0x27;   // يتحدد تلقائيًا عند التشغيل

void i2c_init(void) {
    TWSR = 0x00;
    TWBR = 32; // 100kHz @ 8MHz
    TWCR = (1 << TWEN);
}

void i2c_start(void) {
    TWCR = (1 << TWINT) | (1 << TWSTA) | (1 << TWEN);
    while (!(TWCR & (1 << TWINT)));
}

void i2c_stop(void) {
    TWCR = (1 << TWINT) | (1 << TWSTO) | (1 << TWEN);
    while (TWCR & (1 << TWSTO));
}

void i2c_write(uint8_t data) {
    TWDR = data;
    TWCR = (1 << TWINT) | (1 << TWEN);
    while (!(TWCR & (1 << TWINT)));
}

// يرجع 1 لو الجهاز على العنوان ده رد (ACK)
uint8_t i2c_probe(uint8_t addr) {
    uint8_t ok;
    i2c_start();
    i2c_write(addr << 1);
    ok = ((TWSR & 0xF8) == 0x18);   // SLA+W transmitted, ACK received
    i2c_stop();
    return ok;
}

uint8_t lcd_detect(void) {
    uint8_t a;
    for (a = 0x20; a <= 0x3F; a++) {
        if (i2c_probe(a)) { lcd_addr = a; return 1; }
    }
    return 0;
}

void lcd_i2c_send_nibble(uint8_t nibble, uint8_t rs) {
    uint8_t data = (nibble & 0xF0) | LCD_BL | (rs ? 0x01 : 0x00);
    i2c_start();
    i2c_write(lcd_addr << 1);
    i2c_write(data | 0x04);
    _delay_us(1);
    i2c_write(data & ~0x04);
    i2c_stop();
    _delay_us(50);
}

void lcd_send(uint8_t val, uint8_t is_data) {
    lcd_i2c_send_nibble(val & 0xF0, is_data);
    lcd_i2c_send_nibble((val << 4) & 0xF0, is_data);
    _delay_ms(2);
}

void lcd_init(void) {
    _delay_ms(50);
    lcd_i2c_send_nibble(0x30, 0); _delay_ms(5);
    lcd_i2c_send_nibble(0x30, 0); _delay_ms(1);
    lcd_i2c_send_nibble(0x30, 0); _delay_ms(1);
    lcd_i2c_send_nibble(0x20, 0); _delay_ms(1);

    lcd_send(0x28, 0);
    lcd_send(0x0C, 0);
    lcd_send(0x06, 0);
    lcd_send(0x01, 0);
    _delay_ms(2);
}

void uart_init(void) {
    UBRRH = 0;
    UBRRL = 207; // 2400 bps @ 8MHz
    UCSRB = (1 << RXEN);
    UCSRC = (1 << URSEL) | (1 << UCSZ1) | (1 << UCSZ0);
}

char uart_receive(void) {
    while (!(UCSRA & (1 << RXC)));
    return UDR;
}

int main(void) {
    i2c_init();
    _delay_ms(100);      // وقت لاستقرار الشاشة بعد التشغيل
    DDRB |= (1 << PB0);              // LED تشخيص (اختياري) على PB0 + مقاومة 330 اوم
    if (!lcd_detect()) {
        // مفيش جهاز I2C رد: الـ LED على PB0 بتومض بسرعة للأبد
        while (1) { PORTB ^= (1 << PB0); _delay_ms(100); }
    }
    PORTB |= (1 << PB0);             // LED ثابتة = الشاشة اتلقت
    lcd_init();
    uart_init();

    uint8_t col = 0;
    while (1) {
        char c = uart_receive();
        if (c == '*') {
            lcd_send(0x01, 0);
            col = 0;
        } else if (c >= 32 && c <= 126) {
            if (col == 16) lcd_send(0xC0, 0);
            if (col == 32) {
                lcd_send(0x01, 0);
                col = 0;
            }
            lcd_send(c, 1);
            col++;
        }
    }
}
