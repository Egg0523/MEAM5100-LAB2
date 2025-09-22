/* Name: 2.1.1
 * Author: Qihan Shan 
 * Description: Read switch state and control external LED
 * Hardware: Switch connected to PD2, LED connected to PB5
 */

#include "MEAM_general.h"  // includes the resources included in the MEAM_general.h file

int main(void)
{
    _clockdivide(0); // set the clock speed to 16Mhz
    
    // Configure PD2 as input for switch (with internal pull-up)
    DDRD &= ~(1 << PD2);  // Set PD2 as input
    PORTD |= (1 << PD2);  // Enable internal pull-up resistor on PD2
    
    // Configure PB5 as output for LED
    DDRB |= (1 << PB5);   // Set PB5 as output
    PORTB &= ~(1 << PB5); // Start with LED off
    
    // Main loop - continuously read switch and control LED
    while(1) {
        // Read switch state: pressed = 0V (GND), not pressed = 5V (pull-up)
        if (!(PIND & (1 << PD2))) {
            // Switch pressed: turn LED on
            PORTB |= (1 << PB5);
        } else {
            // Switch not pressed: turn LED off
            PORTB &= ~(1 << PB5);
        }
    }
    
    return 0;   // never reached
}
 