/* Name: 2.1.2
 * Author: Qihan Shan 
 * Description: Read switch state and control LED with timestamp printing
 * Hardware: Switch connected to PD2, LED connected to PB5
 */

#include "MEAM_general.h"  // includes the resources included in the MEAM_general.h file
#include "m_usb.h" // includes the resources included in the m_usb.h file

int main(void)
{
    _clockdivide(0); // set the clock speed to 16Mhz
    
    // Initialize USB serial communication
    m_usb_init();
    
    // Configure PD2 as input for switch (with internal pull-up)
    DDRD &= ~(1 << PD2);  // Set PD2 as input
    PORTD |= (1 << PD2);  // Enable internal pull-up resistor on PD2
    
    // Configure PB5 as output for LED
    DDRB |= (1 << PB5);   // Set PB5 as output
    PORTB &= ~(1 << PB5); // Start with LED off
    
    // Initialize Timer3 with prescaler 1024 (CS32:0 = 101)
    TCCR3B = (1 << CS32) | (0 << CS31) | (1 << CS30);
    TCNT3 = 0; // Start Timer3 from 0
    
    // Print start message
    m_usb_tx_string("Switch State Monitor");
    m_usb_tx_newline();
    m_usb_tx_string("Press switch to see state changes with timestamps");
    m_usb_tx_newline();
    
    // Main loop - continuously read switch and print state changes
    while(1) {
        // Read switch state: pressed = 0V (GND), not pressed = 5V (pull-up)
        if (!(PIND & (1 << PD2))) {
            // Switch pressed: turn LED on and print
            PORTB |= (1 << PB5);
            m_usb_tx_string("Switch PRESSED at time: ");
            m_usb_tx_uint(TCNT3);
            m_usb_tx_newline();
        } else {
            // Switch not pressed: turn LED off and print
            PORTB &= ~(1 << PB5);
            m_usb_tx_string("Switch RELEASED at time: ");
            m_usb_tx_uint(TCNT3);
            m_usb_tx_newline();
        }
        
        // Small delay to prevent excessive printing
        _delay_ms(10);
    }
    
    return 0;   // never reached
}

 