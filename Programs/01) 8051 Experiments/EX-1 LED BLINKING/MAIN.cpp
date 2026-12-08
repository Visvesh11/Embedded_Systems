#include <reg51.h>

// Define the delay function
void delay(unsigned int time) {
    unsigned int i, j;
    for (i = 0; i < time; i++)
        for (j = 0; j < 1275; j++); // Adjust this value for the desired delay
}

int main() {
    // Declare port P1 as output
    P1 = 0x00;

    while (1) {  // Infinite loop for continuous execution
        // Turn on the LED by setting P1.0 to high
        P1 |= 0x01;

        // Delay for some time
        delay(1000);  // Adjust the delay time as needed

        // Turn off the LED by setting P1.0 to low
        P1 &= ~0x01;

        // Delay again
        delay(1000);
    }

    return 0;
}
