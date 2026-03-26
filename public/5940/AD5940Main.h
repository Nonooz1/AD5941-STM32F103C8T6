#ifndef BODY_IMPEDANCE_H
#define BODY_IMPEDANCE_H

#include <stdint.h>

#define APPBUFF_SIZE 512
/* It's your choice here how to do with the data. Here is just an example to print them to UART */
int32_t BIAShowResult(uint32_t *pData, uint32_t DataCount);

/* Initialize AD5940 basic blocks like clock */
static int32_t AD5940PlatformCfg(void);

/* !!Change the application parameters here if you want to change it to none-default value */
void AD5940BIAStructInit(void);

void AD5940_Main(void);

#endif /* BODY_IMPEDANCE_H */
