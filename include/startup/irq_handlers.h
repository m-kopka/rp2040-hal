#ifndef _IRQ_HANDLERS_H_
#define _IRQ_HANDLERS_H_

/*
 *  RP2040 IRQ Handler prototypes
 *  Martin Kopka 2022
*/

//---- ARM Cortex M0+ exceptions ----------------------------------------------------------------------------------------------------------------------------------

void NMI_Handler(void);            // Non maskable interrupt
void HardFault_Handler(void);      // Error occurred during exception processing
void SVC_Handler(void);            // System Service call via the SVC instruction
void PendSV_Handler(void);         // Pendable request for system service
void SysTick_Handler(void);        // System tick timer

//---- RP2040 interrupts -----------------------------------------------------------------------------------------------------------------------------------------

void TIMER0_Handler(void);         // Timer alarm 0
void TIMER1_Handler(void);         // Timer alarm 1
void TIMER2_Handler(void);         // Timer alarm 2
void TIMER3_Handler(void);         // Timer alarm 3
void PWM_WRAP_Handler(void);       // PWM interrupt
void USBCTRL_Handler(void);        // USB interrupt
void XIP_Handler(void);            // XIP interrupt
void PIO0_0_Handler(void);         // PIO0 interrupt 0
void PIO0_1_Handler(void);         // PIO0 interrupt 1
void PIO1_0_Handler(void);         // PIO1 interrupt 0
void PIO1_1_Handler(void);         // PIO1 interrupt 1
void DMA0_Handler(void);           // DMA0 interrupt
void DMA1_Handler(void);           // DMA1 interrupt
void IO_BANK0_Handler(void);       // IO_BANK0 interrupt
void IO_QSPI_Handler(void);        // IO_QSPI interrupt
void SIO_PROC0_Handler(void);      // SIO_PROC0 interrupt
void SIO_PROC1_Handler(void);      // SIO_PROC1 interrupt
void CLOCKS_Handler(void);         // CLOCK interrupt
void SPI0_Handler(void);           // SPI0 interrupt
void SPI1_Handler(void);           // SPI1 interrupt
void UART0_Handler(void);          // UART0 interrupt
void UART1_Handler(void);          // UART1 interrupt
void ADC_FIFO_Handler(void);       // ADC_FIFO interrupt
void I2C0_Handler(void);           // I2C0 interrupt
void I2C1_Handler(void);           // I2C1 interrupt
void RTC_Handler(void);            // RTC interrupt

void SW0_Handler(void);            // IRQ line not connected to a peripheral but can be triggered by software
void SW1_Handler(void);            // IRQ line not connected to a peripheral but can be triggered by software
void SW2_Handler(void);            // IRQ line not connected to a peripheral but can be triggered by software
void SW3_Handler(void);            // IRQ line not connected to a peripheral but can be triggered by software
void SW4_Handler(void);            // IRQ line not connected to a peripheral but can be triggered by software
void SW5_Handler(void);            // IRQ line not connected to a peripheral but can be triggered by software

//----------------------------------------------------------------------------------------------------------------------------------------------------------------

#endif /* _IRQ_HANDLERS_H_ */
