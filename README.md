# 2D-Axis-Machine

### A C-based 2D Axis Machine Controller designed for the STM32 NUCLEO-F401RE board.

The board takes inputs from potentiometers via ADCs to control two bipolar stepper motors connected through an SPI motor shield. 
Interrupt service routines (ISRs) are used to manage the machine's operation at the physical limits/boundaries as well as debouncing signals for consistent and safe operation.

'src\main.c' includes the relevant ADC and ISR code to control the board.

This project uses code/files for the NUCLEO-F401RE board provided by STM.
