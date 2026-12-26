#include "w25qxx.h"

void w25qxx_send_byte(unsigned char dat)
{
    unsigned char i;

    for (i = 0; i < 8; i++) {
        W25Q_MOSI = (dat & 0x80) ? 1 : 0;
        dat <<= 1;
        W25Q_SCK = 1;
        W25Q_SCK = 0;
    }
}

unsigned char w25qxx_read_byte(void)
{
    unsigned char i;
    unsigned char dat = 0;

    W25Q_MOSI = 1;

    for (i = 0; i < 8; i++) {
        W25Q_SCK = 1;
        dat <<= 1;
        if (W25Q_MISO) dat |= 0x01;
        W25Q_SCK = 0;
    }

    return dat;
}

void w25qxx_read(unsigned long addr, unsigned char *buf, unsigned int len)
{
    unsigned int i;

    W25Q_CS = 1;
    W25Q_SCK = 0;
    W25Q_MISO = 1;

    W25Q_CS = 0;

    w25qxx_send_byte(0x03); // Read Data
    w25qxx_send_byte((unsigned char)(addr >> 16));
    w25qxx_send_byte((unsigned char)(addr >> 8));
    w25qxx_send_byte((unsigned char)addr);

    for (i = 0; i < len; i++) {
        buf[i] = w25qxx_read_byte();
    }

    W25Q_CS = 1;
}