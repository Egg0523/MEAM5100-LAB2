/* Name: 2.2.3
 * Author: Qihan Shan 
*/
#include "MEAM_general.h"  // includes the resources included in the MEAM_general.h file


int main(void) {

    // Set PB5 as output (drives external LED)
    DDRB |= (1 << PB5);
    // Set PD0 as input (reads switch), using external pull-down, no internal pull-up
    DDRD &= ~(1 << PD0);
    PORTD &= ~(1 << PD0);  // Ensure internal pull-up is disabled (Option A)

    while (1) {
        // Read PD0: high level (5V) when pressed, low level (0V) when released
        uint8_t pressed = (PIND & (1 << PD0)) != 0;

        if (pressed) {
            // Pressed: turn on LED (PB5 outputs high level)
            PORTB |= (1 << PB5);
        } else {
            // Released: turn off LED (PB5 outputs low level)
            PORTB &= ~(1 << PB5);
        }

        
    }
    
    return 0;
}