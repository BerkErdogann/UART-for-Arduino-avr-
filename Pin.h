#pragma once

#include <stdint.h>

enum class PinValue
{
    High,
    Low
};

enum class PinMode
{
    Input,
    Output
};

inline void changeMode(volatile uint8_t& ddr, int pin, PinMode mode)
{
    switch (mode)
    {
    case PinMode::Output:
        ddr |= (1 << pin); 
        break;
    case PinMode::Input:
        ddr &= ~(1 << pin);
        break;
    default:
        break;
    }
}


inline void changeValue(volatile uint8_t& port, int pin, PinValue value)
{
    switch (value)
    {
    case PinValue::High:
        port |= (1 << pin);
        break;
    case PinValue::Low:
        port &= ~(1 << pin);
        break;
    default:
        break;
    }
}


inline bool readValue(volatile uint8_t& port, int pin)
{
    return (port & (1 << pin));
}