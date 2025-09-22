/* Name: Switch Mashing Speed Measurement using Input Capture
 * Author: Qihan Shan 
 */

#include "MEAM_general.h"  //includes the resources included in the MEAM_general.h file
#include "m_usb.h" //includes the resources included in the m_usb.h file

// Pin mode definitions
#define INPUT         1
#define INPUT_PULLUP  2
#define OUTPUT        3


#define pinMode(register, bit, mode) \
    do { \
        if (mode == OUTPUT) { \
            /* Set as output: DDR bit = 1, PORT bit = 0 (start low) */ \
            DDR##register |= (1 << (bit)); \
            PORT##register &= ~(1 << (bit)); \
        } \
        else if (mode == INPUT_PULLUP) { \
            /* Set as input with pullup: DDR bit = 0, PORT bit = 1 */ \
            DDR##register &= ~(1 << (bit)); \
            PORT##register |= (1 << (bit)); \
        } \
        else if (mode == INPUT) { \
            /* Set as input without pullup: DDR bit = 0, PORT bit = 0 */ \
            DDR##register &= ~(1 << (bit)); \
            PORT##register &= ~(1 << (bit)); \
        } \
    } while(0)
