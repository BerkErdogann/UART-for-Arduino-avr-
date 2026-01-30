#include "Pin.h"
#include <avr/io.h>

constexpr void initUart()
{
    constexpr auto cpuF { 16000000UL };
    constexpr unsigned int baud { 9600 };
    
    constexpr uint16_t ubrr { cpuF / (baud * 16) - 1};

    UBRR0H = (uint8_t)(ubrr >> 8);
    UBRR0L = (uint8_t)(ubrr & 0xFF);

    UCSR0B = (1 << TXEN0);
    UCSR0C = (1 << UCSZ01) | (1 < UCSZ00);
}


void sentUart(uint8_t data)
{
    
    while ( !(UCSR0A & (1 << UDRE0)) )
        continue;
    
    UDR0 = data;
}

int main()
{
    
    
    initUart();

    uint8_t counter = 0;

    while (1) {
        sentUart(counter);  
        counter++;                
        for (volatile uint32_t i = 0; i < 160000; i++);
    }

    return 0;
}
