#ifndef __AT24C08_H__
#define __AT24C08_H__

#include <STC89C5xRC.H>

/* A2 to GND is 0, to VCC is 1 */
#define AT24C08_A2 0

void at24c08_read(unsigned int addr, unsigned char *buf, unsigned char len);
void at24c08_write(unsigned int addr, unsigned char *buf, unsigned char len);

#endif