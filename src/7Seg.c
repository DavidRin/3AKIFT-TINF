
#include "7Seg.h"
#include "main.h"
#include <stdint.h>

const uint8_t SEGMENT_MAP[]={0x03,0x9F,0x25,0x0D,0x99,0x49,0x41,0x1F,0x01,0x09};
const uint8_t SEGMENT_SELECT[]={0x10,0x20,0x40,0x80};


/* Private function prototypes -----------------------------------------------*/

/* USER CODE BEGIN PFP */
void WriteToSegment(uint8_t segment, uint8_t value);
void WriteADCtoSegment(uint16_t value);
/* USER CODE END PFP */


void WriteToSegment(uint8_t segment, uint8_t value){
	uint8_t bitmask = 0x01;
	uint8_t i = 0;

	HAL_GPIO_WritePin(SEG_LAT_GPIO_Port, SEG_LAT_Pin, GPIO_PIN_RESET);

	for(i=0; i<8; i++){
		if(value & bitmask){
			HAL_GPIO_WritePin(SEG_SDI_GPIO_Port, SEG_SDI_Pin, GPIO_PIN_SET);
		} else {
			HAL_GPIO_WritePin(SEG_SDI_GPIO_Port, SEG_SDI_Pin, GPIO_PIN_RESET);
		}
		bitmask = (bitmask << 1) & 0xFE;
		HAL_GPIO_WritePin(SEG_SFT_GPIO_Port, SEG_SFT_Pin, GPIO_PIN_SET);
		HAL_GPIO_WritePin(SEG_SFT_GPIO_Port, SEG_SFT_Pin, GPIO_PIN_RESET);
	}

	bitmask = 0x01;
	for(i=0; i<8; i++){
			if(segment & bitmask){
				HAL_GPIO_WritePin(SEG_SDI_GPIO_Port, SEG_SDI_Pin, GPIO_PIN_SET);
			} else {
				HAL_GPIO_WritePin(SEG_SDI_GPIO_Port, SEG_SDI_Pin, GPIO_PIN_RESET);
			}
			bitmask = (bitmask << 1) & 0xFE;
			HAL_GPIO_WritePin(SEG_SFT_GPIO_Port, SEG_SFT_Pin, GPIO_PIN_SET);
			HAL_GPIO_WritePin(SEG_SFT_GPIO_Port, SEG_SFT_Pin, GPIO_PIN_RESET);
		}

	HAL_GPIO_WritePin(SEG_LAT_GPIO_Port, SEG_LAT_Pin, GPIO_PIN_SET);
}


void WriteADCtoSegment(uint16_t value){		// Für Flo & Peter !
	WriteToSegment(SEGMENT_SELECT[3], SEGMENT_MAP[(value/1000)%10]); //1000er digit:
	WriteToSegment(SEGMENT_SELECT[2], SEGMENT_MAP[(value/100)%10]); //100er
	WriteToSegment(SEGMENT_SELECT[1], SEGMENT_MAP[(value/10)%10]); //10er
	WriteToSegment(SEGMENT_SELECT[0], SEGMENT_MAP[value%10]);	//1er
}








