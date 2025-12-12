/*
 * main.c
 *
 *  Created on: 11 Dec 2025
 *      Author: tomas
 */


#include <stdio.h>

int main(void) {
    char c = 100;
    printf("The address of c is %p\n", &c);
    fflush(stdout);
    char* pc = &c;

    char _1_byte_of_c = *pc;
    printf("read value is %d\n", _1_byte_of_c);

    *pc = 65;
    printf("read value is %d\n", c	);

    return 0;

}
