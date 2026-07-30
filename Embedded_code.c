#include <avr/io.h>
#include <util/delay.h>
#include <stdint.h>

#define HX711_DOUT_PIN   PD2
#define HX711_SCK_PIN    PD3

#define HX711_TIMEOUT_VALUE -1

#define DOUT_READ   (PIND & (1 << HX711_DOUT_PIN))
#define SCK_HIGH    (PORTD |= (1 << HX711_SCK_PIN))
#define SCK_LOW     (PORTD &= ~(1 << HX711_SCK_PIN))

long offset = 0;
float scale = 1000.0;   

uint16_t wait_ready() {
    uint16_t timeout = 0;

    while (DOUT_READ) {
        _delay_ms(1);
        timeout++;
        if (timeout > 1000) {
            return 0; 
        }
    }
    return 1; 
}

long readHX711() {
    long count = 0;

    if (!wait_ready()) {
        return HX711_TIMEOUT_VALUE;
    }

    cli(); 

    for (int i = 0; i < 24; i++) {
        SCK_HIGH();
        _delay_us(1);

        count <<= 1;

        if (DOUT_READ) {
            count++;
        }

        SCK_LOW();
        _delay_us(1);
    }

    SCK_HIGH();
    _delay_us(1);
    SCK_LOW();

    sei();  
    
    if (count & 0x800000L) {
        count |= 0xFF000000L;
    }
    return count;
}


long readAverage(uint8_t times) {
    long sum = 0;
    uint8_t valid = 0;

    for (uint8_t i = 0; i < times; i++) {
        long val = readHX711();

        if (val != HX711_TIMEOUT_VALUE) {
            sum += val;
            valid++;
        }
    }

    if (valid == 0) return HX711_TIMEOUT_VALUE;

    return sum / valid;
}

void tare() {
    offset = readAverage(10);
}

float getWeight() {
    long raw = readAverage(10);

    if (raw == HX711_TIMEOUT_VALUE) return 0;

    float weight = (raw - offset) / scale;

    if (weight < 0) weight = 0;

    return weight;
}


void gpio_init() {
    DDRD &= ~(1 << HX711_DOUT_PIN);
    DDRD |= (1 << HX711_SCK_PIN);

    SCK_LOW();
}


int main(void) {
    gpio_init();

    _delay_ms(400);
    readHX711();

    tare();   

    while (1) {
        float weight = getWeight();
        _delay_ms(500);
    }

    return 0;
}