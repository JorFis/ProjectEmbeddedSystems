#include "mbed.h"

/**
 * @class A I2C library for the HTS221 chip.
 */
class HTS221_I2C : public I2C
{
private:
public:
    /**
     * The constructor connects the pins to the I2C lines.
     *
     * @param sda The pin that is connected to the serial data line.
     * @param scl The pin that is connected to the serial clock line.
     */
    HTS221_I2C(PinName sda, PinName scl);

    /**
     * Reads from a single register of a device via the I2C bus.
     *
     * @param address The address of the device.
     * @param reg The register that is being read.
     *
     * @return The data from the register.
     */
    char readRegister(char address, char reg);

    /**
     * Writes to a single register of a device via the I2C bus.
     *
     * @param address The address of the slave device.
     * @param reg The register that is being written. 
     * @param data The data that is being written to the register.
     *
     * @return The function returns -1 if the writing process has failed. 
     */
    int writeRegister(char address, char reg, char data);
};