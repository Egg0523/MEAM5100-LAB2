/* Name: 2.1.3
 * Author: Qihan Shan 
 * Description: Measure switch press timing using Timer1 input capture
 * Hardware: Switch connected to PD6 (ICP1), LED connected to PB5
 * Debouncing: RC circuit + input capture noise canceler
 */

#include "MEAM_general.h"  // includes the resources included in the MEAM_general.h file
#include "m_usb.h" // includes the resources included in the m_usb.h file

// Global variables for timing measurement
volatile unsigned int last_capture_time = 0;
volatile unsigned int press_count = 0;
volatile unsigned int total_time = 0;
volatile unsigned int min_time = 0xFFFF;  // Track fastest time
volatile unsigned int max_time = 0;       // Track slowest time

int main(void)
{
    _clockdivide(0); // set the clock speed to 16Mhz
    
    // Initialize USB serial communication
    m_usb_init();
    
    // Configure PD6 as input for switch (ICP1 - Input Capture Pin)
    DDRD &= ~(1 << PD6);  // Set PD6 as input
    PORTD &= ~(1 << PD6); // No internal pull-up needed (external circuit provides it)
    
    // Configure PB5 as output for LED
    DDRB |= (1 << PB5);   // Set PB5 as output
    PORTB &= ~(1 << PB5); // Start with LED off
    
    // Initialize Timer1 input capture for precise timing
    // ICNC1 = 1 (Input Capture Noise Canceler enabled - 4 samples for debouncing)
    // ICES1 = 0 (Falling edge triggers capture)
    // CS12:0 = 001 (No prescaler, 16MHz)
    TCCR1B = (1 << ICNC1) | (0 << ICES1) | (1 << CS10);
    TCNT1 = 0; // Start Timer1 from 0
    
    // Enable Timer1 input capture interrupt
    TIMSK1 = (1 << ICIE1);
    TIFR1 = (1 << ICF1); // Clear any pending interrupts
    
    // Enable global interrupts
    sei();
    
    // Print start message
    m_usb_tx_string("Switch Mashing Speed Test");
    m_usb_tx_newline();
    m_usb_tx_string("Press switch rapidly for 5 seconds...");
    m_usb_tx_newline();
    
    // Wait for 5 seconds of measurement
    _delay_ms(5000);
    
    // Disable interrupts and print results
    cli();
    
    // Print results
    m_usb_tx_string("=== MEASUREMENT COMPLETE ===");
    m_usb_tx_newline();
    m_usb_tx_string("Total presses: ");
    m_usb_tx_uint(press_count);
    m_usb_tx_newline();
    
    if (press_count > 1) {
        // Convert timer ticks to milliseconds
        // Timer1 runs at 16MHz, no prescaler
        // 1 tick = 1/16MHz = 62.5ns
        // 1ms = 1,000,000ns / 62.5ns = 16,000 ticks
        
        // Calculate fastest time (min_time)
        unsigned long fastest_ms = (unsigned long)min_time / 16000;
        unsigned long fastest_remainder = (unsigned long)min_time % 16000;
        
        m_usb_tx_string("Fastest time: ");
        m_usb_tx_uint(fastest_ms);
        m_usb_tx_string(".");
        m_usb_tx_uint((fastest_remainder * 1000) / 16000);
        m_usb_tx_string(" ms");
        m_usb_tx_newline();
        
        // Calculate slowest time (max_time)
        unsigned long slowest_ms = (unsigned long)max_time / 16000;
        unsigned long slowest_remainder = (unsigned long)max_time % 16000;
        
        m_usb_tx_string("Slowest time: ");
        m_usb_tx_uint(slowest_ms);
        m_usb_tx_string(".");
        m_usb_tx_uint((slowest_remainder * 1000) / 16000);
        m_usb_tx_string(" ms");
        m_usb_tx_newline();
        
        // Calculate average time between presses
        unsigned long average_time = (unsigned long)total_time / (press_count - 1);
        unsigned long average_ms = average_time / 16000;
        unsigned long average_remainder = average_time % 16000;
        
        m_usb_tx_string("Average time: ");
        m_usb_tx_uint(average_ms);
        m_usb_tx_string(".");
        m_usb_tx_uint((average_remainder * 1000) / 16000);
        m_usb_tx_string(" ms");
        m_usb_tx_newline();
        
        // Calculate presses per second
        unsigned long presses_per_sec = 1000 / average_ms;
        m_usb_tx_string("Presses per second: ");
        m_usb_tx_uint(presses_per_sec);
        m_usb_tx_newline();
    } else {
        m_usb_tx_string("Not enough presses for timing calculation");
        m_usb_tx_newline();
    }
    
    m_usb_tx_string("Program complete - exiting...");
    m_usb_tx_newline();
    
    // Allow time for USB transmission to complete
    _delay_ms(100);
    
    return 0;   // program complete
}

// Input Capture Interrupt Handler for Timer1
// Called when falling edge is detected on ICP1 (PD6)
ISR(TIMER1_CAPT_vect)
{
    unsigned int current_time;
    
    // Get the captured timer value
    current_time = ICR1;
    
    // If this is not the first press
    if (press_count > 0) {
        // Calculate time difference (handle timer overflow)
        unsigned int time_diff;
        if (current_time >= last_capture_time) {
            time_diff = current_time - last_capture_time;
        } else {
            // Timer overflow occurred
            time_diff = (65535 - last_capture_time) + current_time + 1;
        }
        
        // Track min/max times
        if (time_diff < min_time) {
            min_time = time_diff;
        }
        if (time_diff > max_time) {
            max_time = time_diff;
        }
        
        // Add to total time
        total_time += time_diff;
    }
    
    // Update for next calculation
    last_capture_time = current_time;
    press_count++;
    
    // Toggle LED to show activity
    PORTB ^= (1 << PB5);
}

 