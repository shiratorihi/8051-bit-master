#ifndef __W25QXX_H__
#define __W25QXX_H__

#include <STC89C5xRC.H>

#define W25Q_CS   P03
#define W25Q_SCK  P04
#define W25Q_MOSI P05
#define W25Q_MISO P06

void w25qxx_read(unsigned long addr, unsigned char *buf, unsigned int len);

#endif