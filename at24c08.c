#include "at24c08.h"

#define I2C_SCL P23
#define I2C_SDA P24

//void i2c_delay(void)
//{
//    unsigned char i;

//    for (i = 0; i < 4; i++) {
//    }
//}

void i2c_start(void)
{
    I2C_SDA = 1;
    I2C_SCL = 1;
    //i2c_delay();
    I2C_SDA = 0;
    //i2c_delay();
    I2C_SCL = 0;
}

void i2c_stop(void)
{
    I2C_SCL = 0;
    I2C_SDA = 0;
    //i2c_delay();
    I2C_SCL = 1;
    //i2c_delay();
    I2C_SDA = 1;
    //i2c_delay();
}

// 1:ACK, 0:NACK
bit i2c_write(unsigned char dat)
{
    unsigned char i;
    bit ack;

    for (i = 0; i < 8; i++) {
        I2C_SCL = 0;
        I2C_SDA = (dat & 0x80) ? 1 : 0;
        //i2c_delay();
        I2C_SCL = 1;
        //i2c_delay();
        dat <<= 1;
    }

    I2C_SCL = 0;
    I2C_SDA = 1;
    //i2c_delay();
    I2C_SCL = 1;
    //i2c_delay();
    ack = (I2C_SDA == 0);
    I2C_SCL = 0;

    return ack;
}

unsigned char i2c_read(bit ack)
{
    unsigned char i;
    unsigned char dat = 0;

    for (i = 0; i < 8; i++) {
        I2C_SCL = 0;
        I2C_SDA = 1;
        //i2c_delay();
        I2C_SCL = 1;
        //i2c_delay();
        dat <<= 1;
        if (I2C_SDA) dat |= 0x01;
    }

    I2C_SCL = 0;
    I2C_SDA = ack ? 0 : 1;
    //i2c_delay();
    I2C_SCL = 1;
    //i2c_delay();
    I2C_SCL = 0;
    I2C_SDA = 1;

    return dat;
}

/* Device Addr: 1010 A2 A9 A8 R/W */
unsigned char at24c08_dev(unsigned int addr, unsigned char read)
{
    return (unsigned char)(0xA0
                         | (AT24C08_A2 << 3)
                         | (((addr >> 8) & 0x03) << 1)
                         | (read ? 1 : 0));
}

void at24c08_wait_ready(void)
{
    i2c_start();

    while (!i2c_write(at24c08_dev(0, 0))) {
        i2c_stop();
        i2c_start();
    }

    i2c_stop();
}

void at24c08_read(unsigned int addr, unsigned char *buf, unsigned char len)
{
    unsigned char i;

    i2c_start();
    i2c_write(at24c08_dev(addr, 0));
    i2c_write((unsigned char)addr);

    i2c_start();
    i2c_write(at24c08_dev(addr, 1));

    for (i = 0; i < len; i++) {
        buf[i] = i2c_read(i != (len - 1));
    }

    i2c_stop();
}

void at24c08_write(unsigned int addr, unsigned char *buf, unsigned char len)
{
    unsigned char i;

    i2c_start();
    i2c_write(at24c08_dev(addr, 0));
    i2c_write((unsigned char)addr);

    for (i = 0; i < len; i++) {
        i2c_write(buf[i]);
    }

    i2c_stop();
    at24c08_wait_ready();
}