
# Embedded C – Bare-Metal STM32

This repository collects my learning path in **C programming for embedded systems**, starting from very basic C concepts and moving gradually towards more advanced, low-level topics on an **STM32 NUCLEO-WB55RG** board.

Each numbered folder is a self-contained project (e.g. `119_led_on`, `170_struct_pin_read`, `192_struct_macros_pin_read`), and the difficulty/complexity generally increases with the project number.

The focus is on **bare-metal programming** – working directly with registers and the ARM Cortex-M4 core – without relying on the STM32 HAL drivers.

---

## Repository contents

Some of the concepts covered across the projects are:

- Basic C: types, control flow, functions, arrays, pointers
- Bitwise operations and masking
- `struct` and `union` usage
- `typedef` for cleaner embedded code
- `volatile` and why it matters for memory-mapped I/O
- Direct register access to RCC and GPIO peripherals
- Simple GPIO input/output examples (LEDs, buttons, jumper wires)
- Progressive abstraction of hardware registers using:
  - **Structs**
  - **Bitfields**
  - **Macros and header files** to keep the code organised

Most projects are very small and focused on demonstrating **one specific idea** at a time.

---

## Final project: `192_struct_macros_pin_read`

The most advanced project in this series is:

```text
192_struct_macros_pin_read
````

This project puts together several embedded C techniques to build a small but clean **register abstraction layer** for GPIO and RCC, and then uses it to read a pin and drive an LED.

### Technical highlights

In `main.c` and the corresponding header(s):

* **Bare-metal register access**

  * No STM32 HAL is used.
  * All peripheral registers (RCC and GPIO) are accessed via their **memory-mapped addresses**.

* **Structs + bitfields as a register abstraction layer**

  * RCC AHB2 enable register is represented as a `struct` with bitfields, e.g. `RCC_AHB2_ENABLE_REGISTER_t`.
  * GPIO mode, input and output registers are also represented as `struct`s such as:

    * `GPIO_PORT_MODE_t`
    * `GPIO_PORT_OUTPUT_DATA_REGISTER_t`
    * `GPIO_PORT_INPUT_DATA_REGISTER_t`
  * This lets the code do things like:

    ```c
    pClkCtrlreg->gpiob_en = CLOCK_ENABLE;
    pPortBModeReg->pin_0  = MODE_CONF_OUTPUT;
    pPortAModeReg->pin_5  = MODE_CONF_INPUT;
    pPortBOutReg->OD0     = PIN_STATE_HIGH;
    ```

    instead of manually shifting and masking bits.

* **Macros for addresses and configuration values**

  * Base addresses for the registers are provided as macros in the header, e.g.:

    ```c
    #define RCC_AHB2_ENABLE_ADDR        ((RCC_AHB2_ENABLE_REGISTER_t *)0x5800004C)
    #define GPIO_PORTB_MODE_ADDR        ((GPIO_PORT_MODE_t *)0x48000400)
    #define GPIO_PORTA_MODE_ADDR        ((GPIO_PORT_MODE_t *)0x48000000)
    #define GPIO_PORTB_OUTPUT_DATA_ADDR ((GPIO_PORT_OUTPUT_DATA_REGISTER_t *)0x48000414)
    #define GPIO_PORTA_INPUT_DATA_ADDR  ((GPIO_PORT_INPUT_DATA_REGISTER_t  *)0x48000010)
    ```
  * Configuration values such as `CLOCK_ENABLE`, `MODE_CONF_OUTPUT`, `MODE_CONF_INPUT`, `PIN_STATE_HIGH` and `PIN_STATE_LOW` are also defined as macros for readability and reuse.

* **Use of `volatile` for hardware registers**

  * All pointers to peripheral registers are declared as `volatile` so that the compiler does not optimise away reads/writes:

    ```c
    RCC_AHB2_ENABLE_REGISTER_t volatile *const pClkCtrlreg   = RCC_AHB2_ENABLE_ADDR;
    GPIO_PORT_MODE_t           volatile *const pPortBModeReg = GPIO_PORTB_MODE_ADDR;
    GPIO_PORT_MODE_t           volatile *const pPortAModeReg = GPIO_PORTA_MODE_ADDR;
    GPIO_PORT_OUTPUT_DATA_REGISTER_t volatile *const pPortBOutReg = GPIO_PORTB_OUTPUT_DATA_ADDR;
    GPIO_PORT_INPUT_DATA_REGISTER_t  const volatile *const pPortAInReg = GPIO_PORTA_INPUT_DATA_ADDR;
    ```

### What the firmware does

1. **Enable clocks**
   The AHB2 peripheral clock is enabled for GPIOA and GPIOB via the RCC AHB2 enable register.

2. **Configure pins**

   * **PB0** is configured as a **digital output** and drives an LED (on-board or external).
   * **PA5** (Arduino D13 on the NUCLEO-WB55RG) is configured as a **digital input**.

3. **Runtime behaviour**

   * In the main loop, the code continuously reads the input bit for PA5:

     ```c
     uint8_t pinStatus = (uint8_t)(pPortAInReg->ID5);
     ```
   * If `pinStatus` is high (PA5 connected to VCC with a jumper wire), PB0 is set high and the LED turns **ON**.
   * If `pinStatus` is low (PA5 connected to GND), PB0 is cleared and the LED turns **OFF**.

This combines all the previous exercises (bitwise operations, structs, bitfields, macros, `volatile`, and register-level peripheral control) into a single, organised example.

---

## Hardware setup

* **Board**: ST NUCLEO-WB55RG
* **Toolchain / IDE**: STM32CubeIDE (GCC for ARM, Cortex-M4 target)

For the final project:

1. Connect **PA5** (Arduino D13 pin) to either **3V3** or **GND** using a jumper wire.
2. Connect **PB0** to an LED (on-board LED if routed, or an external LED with a resistor).
3. Flash `192_struct_macros_pin_read` to the board.
4. When PA5 is at **VCC**, the LED on PB0 should turn **ON**; when PA5 is at **GND**, the LED should be **OFF**.

---

## Building and running

1. Open STM32CubeIDE.
2. Import this repository as an **existing workspace/project** (or import individual projects).
3. Select the project you want to run (for example `192_struct_macros_pin_read`).
4. Build the project (`Project → Build`).
5. Start a debug session (`Debug As → STM32 Cortex-M C/C++ Application`) and program the NUCLEO-WB55RG.

Each numbered folder can be built and run independently.

---

## Project photos

Here are some photos of the board and setup used for these projects:


### NUCLEO-WB55RG board

![NUCLEO-WB55RG front view](images/nucleo_front.png)

### Jumper wiring & LED test

![Jumper from PA5 to VCC/GND](images/jumper_setup.jpeg)
![LED driven from PB0](images/led_pb0.jpeg)


---

## License

The STM32 startup code and some autogenerated files are copyright © STMicroelectronics and follow the license terms included in the original STM32CubeIDE project.

All additional source code in this repository is provided **as-is** for learning purposes.
