/*
 * main.c
 *
 *  Created on: 11 Dec 2025
 *      Author: tomas
 */
//uintptr_t

#include <stdio.h>
#include <stdint.h>

int main(void) {
    uint8_t c = 100;
    printf("The address of c is %p\n", &c);
    fflush(stdout);
    uint8_t* pc = &c;

    uint8_t _1_byte_of_c = *pc;
    printf("read value is %d\n", _1_byte_of_c);

    *pc = 65;
    printf("read value is %d\n", c	);

    return 0;

}
