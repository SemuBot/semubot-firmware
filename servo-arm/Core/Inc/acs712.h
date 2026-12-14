#ifndef ACS712_H_
#define ACS712_H_

#include <stdint.h>

void acs712_init(void);
void acs712_getValues(uint16_t* buf);
void acs712_getCurrents(float* buf);

#endif /* ACS712_H_ */
