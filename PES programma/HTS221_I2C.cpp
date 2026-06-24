#include "HTS221_I2C.h"

HTS221_I2C::HTS221_I2C(PinName sda, PinName scl) 
    : I2C(sda, scl) 
{
    // does nothing
}

char HTS221_I2C::readRegister(char address, char reg){
    // select the register
    char regaddr[] = { reg };
    write(address, regaddr, 1, true);

    const int length = 1;
    char data[1];
    read(address, data, length);

    return data[0];
}

int HTS221_I2C::writeRegister(char address, char reg, char data)
{
    // writing to those registers may cause damage to the device
    if (reg <= 0x0E || (reg >= 0x11 && reg <= 0x1C) || reg >= 0x23) { 
        return -1; 
    } 

    char cmd[2];
    cmd[0] = reg;
    cmd[1] = data;

    return I2C::write(address, cmd, 2);
}