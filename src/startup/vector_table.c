
/*
 *  RP2040 Vector table
 *  Martin Kopka 2022
*/

//---- HEADERS ---------------------------------------------------------------------------------------------------------------------------------------------------

#include <stdint.h>
#include "rp2040.h"
#include "startup/irq_handlers.h"

//---- LINKER SCRIPT SYMBOLS -------------------------------------------------------------------------------------------------------------------------------------

extern uint32_t _stack_top;  // end address of SRAM

//---- WEAK INTERRUPT HANDLER DEFINITIONS ------------------------------------------------------------------------------------------------------------------------

#define ISR_WEAK __attribute__ ((weak, alias("Default_Handler")))

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

void          Reset_Handler(void);          // Reset vector
void ISR_WEAK NMI_Handler(void);            // Non maskable interrupt
void ISR_WEAK HardFault_Handler(void);      // Error occurred during exception processing
void ISR_WEAK SVC_Handler(void);            // System Service call via the SVC instruction
void ISR_WEAK PendSV_Handler(void);         // Pendable request for system service
void ISR_WEAK SysTick_Handler(void);        // System tick timer

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

void ISR_WEAK TIMER0_Handler(void);         // Timer alarm 0
void ISR_WEAK TIMER1_Handler(void);         // Timer alarm 1
void ISR_WEAK TIMER2_Handler(void);         // Timer alarm 2
void ISR_WEAK TIMER3_Handler(void);         // Timer alarm 3
void ISR_WEAK PWM_WRAP_Handler(void);       // PWM interrupt
void ISR_WEAK USBCTRL_Handler(void);        // USB interrupt
void ISR_WEAK XIP_Handler(void);            // XIP interrupt
void ISR_WEAK PIO0_0_Handler(void);         // PIO0 interrupt 0
void ISR_WEAK PIO0_1_Handler(void);         // PIO0 interrupt 1
void ISR_WEAK PIO1_0_Handler(void);         // PIO1 interrupt 0
void ISR_WEAK PIO1_1_Handler(void);         // PIO1 interrupt 1
void ISR_WEAK DMA0_Handler(void);           // DMA0 interrupt
void ISR_WEAK DMA1_Handler(void);           // DMA1 interrupt
void ISR_WEAK IO_BANK0_Handler(void);       // IO_BANK0 interrupt
void ISR_WEAK IO_QSPI_Handler(void);        // IO_QSPI interrupt
void ISR_WEAK SIO_PROC0_Handler(void);      // SIO_PROC0 interrupt
void ISR_WEAK SIO_PROC1_Handler(void);      // SIO_PROC1 interrupt
void ISR_WEAK CLOCKS_Handler(void);         // CLOCK interrupt
void ISR_WEAK SPI0_Handler(void);           // SPI0 interrupt
void ISR_WEAK SPI1_Handler(void);           // SPI1 interrupt
void ISR_WEAK UART0_Handler(void);          // UART0 interrupt
void ISR_WEAK UART1_Handler(void);          // UART1 interrupt
void ISR_WEAK ADC_FIFO_Handler(void);       // ADC_FIFO interrupt
void ISR_WEAK I2C0_Handler(void);           // I2C0 interrupt
void ISR_WEAK I2C1_Handler(void);           // I2C1 interrupt
void ISR_WEAK RTC_Handler(void);            // RTC interrupt

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

void ISR_WEAK SW0_Handler(void);            // IRQ line not connected to a peripheral but can be triggered by software
void ISR_WEAK SW1_Handler(void);            // IRQ line not connected to a peripheral but can be triggered by software
void ISR_WEAK SW2_Handler(void);            // IRQ line not connected to a peripheral but can be triggered by software
void ISR_WEAK SW3_Handler(void);            // IRQ line not connected to a peripheral but can be triggered by software
void ISR_WEAK SW4_Handler(void);            // IRQ line not connected to a peripheral but can be triggered by software
void ISR_WEAK SW5_Handler(void);            // IRQ line not connected to a peripheral but can be triggered by software

//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

void Default_Handler(void);     // default handler called if the application did not define its own handler for a given IRQ

//---- VECTOR TABLE ----------------------------------------------------------------------------------------------------------------------------------------------

typedef void (*vector_table_entry_t)(void);

const vector_table_entry_t vector_table[] __attribute__((section(".vector_table"))) = {

    (vector_table_entry_t)&_stack_top,  // stack init value
    Reset_Handler,                      // Reset vector
    NMI_Handler,                        // Non maskable interrupt
    HardFault_Handler,                  // Error occured during exception processing
    0,                                  // (reserved)
    0,                                  // (reserved)
    0,                                  // (reserved)
    0,                                  // (reserved)
    0,                                  // (reserved)
    0,                                  // (reserved)
    0,                                  // (reserved)
    SVC_Handler,                        // System Service call via the SVC instruction
    0,                                  // (reserved)
    0,                                  // (reserved)
    PendSV_Handler,                     // Pendable request for system service
    SysTick_Handler,                    // System tick timer
    TIMER0_Handler,                     // Timer alarm 0
    TIMER1_Handler,                     // Timer alarm 1
    TIMER2_Handler,                     // Timer alarm 2
    TIMER3_Handler,                     // Timer alarm 3
    PWM_WRAP_Handler,                   // PWM interrupt
    USBCTRL_Handler,                    // USB interrupt
    XIP_Handler,                        // XIP interrupt
    PIO0_0_Handler,                     // PIO0 interrupt 0
    PIO0_1_Handler,                     // PIO0 interrupt 1
    PIO1_0_Handler,                     // PIO1 interrupt 0
    PIO1_1_Handler,                     // PIO1 interrupt 1
    DMA0_Handler,                       // DMA0 interrupt
    DMA1_Handler,                       // DMA1 interrupt
    IO_BANK0_Handler,                   // IO_BANK0 interrupt
    IO_QSPI_Handler,                    // IO_QSPI interrupt
    SIO_PROC0_Handler,                  // SIO_PROC0 interrupt
    SIO_PROC1_Handler,                  // SIO_PROC1 interrupt
    CLOCKS_Handler,                     // CLOCK interrupt
    SPI0_Handler,                       // SPI0 interrupt
    SPI1_Handler,                       // SPI1 interrupt
    UART0_Handler,                      // UART0 interrupt
    UART1_Handler,                      // UART1 interrupt
    ADC_FIFO_Handler,                   // ADC_FIFO interrupt
    I2C0_Handler,                       // I2C0 interrupt
    I2C1_Handler,                       // I2C1 interrupt
    RTC_Handler,                        // RTC interrupt
    SW0_Handler,                        // IRQ line not connected to a peripheral but can be triggered by software
    SW1_Handler,                        // IRQ line not connected to a peripheral but can be triggered by software
    SW2_Handler,                        // IRQ line not connected to a peripheral but can be triggered by software
    SW3_Handler,                        // IRQ line not connected to a peripheral but can be triggered by software
    SW4_Handler,                        // IRQ line not connected to a peripheral but can be triggered by software
    SW5_Handler,                        // IRQ line not connected to a peripheral but can be triggered by software
};

//---- IRQ HANDLERS ----------------------------------------------------------------------------------------------------------------------------------------------

// default handler called if the application did not define its own handler for a given IRQ
void Default_Handler(void) {

    NVIC_SystemReset();
}

//----------------------------------------------------------------------------------------------------------------------------------------------------------------
