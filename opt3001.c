/*
 * opt3001.c
 *
 *  Created on: Mar 14, 2021
 *      Author: younghyunkim
 */

#include "opt3001.h"
#include "math.h"

/******************************************************************************
 * Initialize the opt3001 ambient light sensor on the MKII.  This function assumes
 * that the I2C interface has already been configured to operate at 100KHz.
 ******************************************************************************/

void opt3001_init(void)
{
    // Initialize OPT3001
    /* ADD CODE */
    uint16_t config = 0xC410; // Reset 0xC810, conversion time bit cleared, conversion mode bit set
    i2c_write_16(OPT3001_SLAVE_ADDRESS, CONFIG_REG, config);
}


/******************************************************************************
 * Returns the current ambient light in lux
 *  ******************************************************************************/
float opt3001_read_lux(void)
{
    // Read the Result register of OPT3001 and convert into Lux, then return.
    /* ADD CODE */

    uint16_t data = i2c_read_16(OPT3001_SLAVE_ADDRESS, RESULT_REG);
    uint8_t exp = data >> 12; // upper 4 bits
    uint16_t fractional = data & 0x0FFF; // lower 12 bits

    return (float)(1 << exp) * (float)(fractional) * 0.01; // lux = 0.01 * 2^exp * fractional

}

