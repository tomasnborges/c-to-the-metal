/*
 * main.h
 *
 *  Created on: 11 Dec 2025
 *      Author: tomas
 */

#ifndef MAIN_H_
#define MAIN_H_

#define RCC_AHB2_ENABLE_ADDR  			( (RCC_AHB2_ENABLE_REGISTER_t*) 0x5800004C )
#define GPIO_PORTB_MODE_ADDR 			( (GPIO_PORT_MODE_t*) 0x48000400 )
#define GPIO_PORTA_MODE_ADDR 			( (GPIO_PORT_MODE_t*) 0x48000000 )
#define GPIO_PORTB_OUTPUT_DATA_ADDR 	( (GPIO_PORT_OUTPUT_DATA_REGISTER_t*) 0x48000414 )
#define GPIO_PORTA_INPUT_DATA_ADDR 		( (GPIO_PORT_INPUT_DATA_REGISTER_t*) 0x48000010 )

#define CLOCK_ENABLE 					(1)

#define MODE_CONF_OUTPUT 			 	(1)
#define MODE_CONF_INPUT					(0)

#define PIN_STATE_HIGH 					(1)
#define PIN_STATE_LOW 					(0)



typedef struct
{
    uint32_t gpioa_en  : 1;
    uint32_t gpiob_en  : 1;
    uint32_t gpioc_en  : 1;
    uint32_t gpiod_en  : 1;
    uint32_t gpioe_en  : 1;
    uint32_t reserved0 : 2;
    uint32_t gpioh_en  : 2;
    uint32_t reserved1 : 5;
    uint32_t adc_en    : 1;
    uint32_t reserved2 : 2;
    uint32_t aes1_en   : 1;

} RCC_AHB2_ENABLE_REGISTER_t;

typedef struct
{
    uint32_t pin_0  : 2;
    uint32_t pin_1  : 2;
    uint32_t pin_2  : 2;
    uint32_t pin_3  : 2;
    uint32_t pin_4  : 2;
    uint32_t pin_5  : 2;
    uint32_t pin_6  : 2;
    uint32_t pin_7  : 2;
    uint32_t pin_8  : 2;
    uint32_t pin_9  : 2;
    uint32_t pin_10 : 2;
    uint32_t pin_11 : 2;
    uint32_t pin_12 : 2;
    uint32_t pin_13 : 2;
    uint32_t pin_14 : 2;
    uint32_t pin_15 : 2;

} GPIO_PORT_MODE_t;


typedef struct
{
    uint32_t OD0  	: 1;
    uint32_t OD1  	: 1;
    uint32_t OD2  	: 1;
    uint32_t OD3  	: 1;
    uint32_t OD4 	: 1;
    uint32_t OD5	: 1;
    uint32_t OD6 	: 1;
    uint32_t OD7 	: 1;
    uint32_t OD8 	: 1;
    uint32_t OD9 	: 1;
    uint32_t OD10 	: 1;
    uint32_t OD11 	: 1;
    uint32_t OD12 	: 1;
    uint32_t OD13 	: 1;
    uint32_t OD14 	: 1;
    uint32_t OD15 	: 1;

} GPIO_PORT_OUTPUT_DATA_REGISTER_t;

typedef struct
{
    uint32_t ID0  	: 1;
    uint32_t ID1  	: 1;
    uint32_t ID2  	: 1;
    uint32_t ID3  	: 1;
    uint32_t ID4 	: 1;
    uint32_t ID5	: 1;
    uint32_t ID6 	: 1;
    uint32_t ID7 	: 1;
    uint32_t ID8 	: 1;
    uint32_t ID9 	: 1;
    uint32_t ID10 	: 1;
    uint32_t ID11 	: 1;
    uint32_t ID12 	: 1;
    uint32_t ID13 	: 1;
    uint32_t ID14 	: 1;
    uint32_t ID15 	: 1;

} GPIO_PORT_INPUT_DATA_REGISTER_t;




#endif /* MAIN_H_ */
