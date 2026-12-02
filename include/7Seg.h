#ifndef INC_7SEG_H_
#define INC_7SEG_H_

#include <stdint.h>  // damit uint8_t bekannt ist

/***** function prototypes *****/

void WriteToSegment(uint8_t segment, uint8_t value);
void WriteADCtoSegment(uint16_t value);

#endif  /* INC_7SEG_H_ */


