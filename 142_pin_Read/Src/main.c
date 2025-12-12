// IT IS NOT WORKING BECAUSE IT IT OPTIMIZED !!!!!
#include <stdint.h>

#if !defined(__SOFT_FP__) && defined(__ARM_FP)
  #warning "FPU is not initialized, but the project is compiling for an FPU. Please initialize the FPU before use."
#endif

int main(void)
{
	uintptr_t* pClkCtrlreg = 	(uintptr_t*) 0x5800004C;
	uintptr_t* pPortBModeReg = 	(uintptr_t*) 0x48000400;
	uintptr_t* pPortBOutReg = 	(uintptr_t*) 0x48000414;

	uintptr_t* pPortAModeReg = 	(uintptr_t*) 0x48000000;
	uintptr_t* pPortAInReg = 	(uintptr_t*) 0x48000010;

	// enable the clock for GPIOB and GPIOA peripherals (PIN0) IN THE AHB2ENR
	// GPIOB
	*pClkCtrlreg |=	(1 << 1);
	// GPIOA
	*pClkCtrlreg |=	1;

	// Configurar PB0 COMO OUTPUT
	*pPortBModeReg &= ~(3);
	*pPortBModeReg |= 1;

	// Configurar PA5 (D13 -> ENTRADA ARDUINO) COMO INPUT
	*pPortAModeReg &= ~(3 << 10);



	while(1){

		// Ler o estado do pin
		uint8_t pinStatus = (uint8_t) (*pPortAInReg & (1 << 5));

		if (pinStatus){
			// Configurar o pino 0 do registo de output para HIGH (LIGAR O LED)
			//*pPortBOutReg |= 0x0001;
			*pPortBOutReg |= 1;
		}
		else {
			//turn off the led
			*pPortBOutReg &= ~(1);
		}




	}
}
