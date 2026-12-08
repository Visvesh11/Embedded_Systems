#include "stm32f4xx.h" // Include the CMSIS STM32F4xx device header file

#define CAN1_TX_PIN 9 // Pin 9 on Port B
#define CAN1_RX_PIN 8 // Pin 8 on Port B

void CAN_Config(void) {
    // Enable CAN1 clock
    RCC->APB1ENR |= RCC_APB1ENR_CAN1EN;

    // Configure CAN1 pins (PB8: CAN_RX, PB9: CAN_TX)
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOBEN; // Enable GPIOB clock
    GPIOB->MODER |= GPIO_MODER_MODE8_1 | GPIO_MODER_MODE9_1; // Alternate function mode
    GPIOB->AFR[1] |= (9 << ((8 - 8) * 4)) | (9 << ((9 - 8) * 4)); // AF9 (CAN) for PB8 and PB9

    // Exit sleep mode and enter initialization mode
    CAN1->MCR |= CAN_MCR_INRQ;

    // Wait until initialization mode is acknowledged
    while (!(CAN1->MSR & CAN_MSR_INAK));

    // Configure CAN timing parameters
    CAN1->BTR = (1 << 24) | // CAN 1 MBaud
                (5 << 20) | // Time segment 1 = 6
                (1 << 16) | // Time segment 2 = 2
                (3 << 0);   // Prescaler = 4

    // Enter normal mode
    CAN1->MCR &= ~CAN_MCR_INRQ;

    // Wait until the initialization mode is left
    while (CAN1->MSR & CAN_MSR_INAK);
}

void CAN_Send(uint32_t id, uint8_t data[], uint8_t len) {
    // Wait until the transmit mailbox 0 is empty
    while (!(CAN1->TSR & CAN_TSR_TME0));

    // Set up the transmit message
    CAN1->sTxMailBox[0].TIR |= (id << 21);
    CAN1->sTxMailBox[0].TDTR = len;
    for (uint8_t i = 0; i < len; i++) {
        CAN1->sTxMailBox[0].TDLR |= data[i] << (i * 8);
    }

    // Request transmission
    CAN1->sTxMailBox[0].TIR |= CAN_TI0R_TXRQ;
}

void CAN_Receive(uint32_t *id, uint8_t data[], uint8_t *len) {
    // Check if message is available
    if (CAN1->RF0R & CAN_RF0R_FMP0) {
        *id = (CAN1->sFIFOMailBox[0].RIR >> 21) & 0x1FF;
        *len = CAN1->sFIFOMailBox[0].RDTR & 0x0F;
        for (uint8_t i = 0; i < *len; i++) {
            data[i] = (CAN1->sFIFOMailBox[0].RDLR >> (i * 8)) & 0xFF;
        }
        // Release FIFO
        CAN1->RF0R |= CAN_RF0R_RFOM0;
    }
}

int main(void) {
    uint32_t id;
    uint8_t data[8];
    uint8_t len;

    // Initialize CAN
    CAN_Config();

    while (1) {
        // Send a message
        for (uint8_t i = 0; i < 8; i++) {
            data[i] = i;
        }
        CAN_Send(0x123, data, 8);

        // Receive a message
        CAN_Receive(&id, data, &len);
        // Process received message (for now, just toggle an LED based on received data)
        if (len > 0) {
            // Assuming an LED is connected to pin 13 of GPIOB
            GPIOB->ODR ^= (1 << 13); // Toggle the LED
        }
    }
}
