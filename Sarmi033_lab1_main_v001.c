/*
 * File:   Sarmi033_lab1_main_v001.c
 * Author: felix
 *
 * Created on January 27, 2023, 3:00 PM
 */


#include "xc.h"
// CW1: FLASH CONFIGURATION WORD 1 (see PIC24 Family Reference Manual 24.1)
#pragma config ICS = PGx1          // Comm Channel Select (Emulator EMUC1/EMUD1 pins are shared with PGC1/PGD1)
#pragma config FWDTEN = OFF        // Watchdog Timer Enable (Watchdog Timer is disabled)
#pragma config GWRP = OFF          // General Code Segment Write Protect (Writes to program memory are allowed)
#pragma config GCP = OFF           // General Code Segment Code Protect (Code protection is disabled)
#pragma config JTAGEN = OFF        // JTAG Port Enable (JTAG port is disabled)


// CW2: FLASH CONFIGURATION WORD 2 (see PIC24 Family Reference Manual 24.1)
#pragma config I2C1SEL = PRI       // I2C1 Pin Location Select (Use default SCL1/SDA1 pins)
#pragma config IOL1WAY = OFF       // IOLOCK Protection (IOLOCK may be changed via unlocking seq)
#pragma config OSCIOFNC = ON       // Primary Oscillator I/O Function (CLKO/RC15 functions as I/O pin)
#pragma config FCKSM = CSECME      // Clock Switching and Monitor (Clock switching is enabled, 
                                       // Fail-Safe Clock Monitor is enabled)
#pragma config FNOSC = FRCPLL      // Oscillator Select (Fast RC Oscillator with PLL module (FRCPLL))

void setup (void){
    CLKDIVbits.RCDIV = 0;  //Set RCDIV=1:1 (default 2:1) 32MHz or FCY/2=16M
    AD1PCFG = 0x9fff;            //sets all pins to digital I/O
    TRISA = 0b0000000000011111;  //set port A to inputs, 
    TRISB = 0b0000000000000011;  //and port B to outputs
    LATA = 0xffff;               //Set all of port A to HIGH
    LATB = 0xffff;               //and all of port B to HIGH

}
void delay(void) {
    long int curCount = 0;
    
    while(curCount < 32767)
    {
       curCount++; 
    }
    return 0;
}

int main(void) {
    setup();
    //LATB = 0x0FFF;//Let?s not worry about changing our initialization, but we need
                   //turn all of the LED?s on so we can selectively turn them off.
    LATB = 0x7FFF; //This will turn on the most significant LED

    
    int i = 0x0000;
    int j = 0x0000;
    while(1){
        //LATB = LATB & 0x5FFF;
        //LATB = LATB | 0x3000;
        
        for ( i = 0; i < 3; i++){
            delay(); //This pauses execution so the shifts are visible 
            LATB = LATB >> 1; //This shifts the LATB register
            LATB |= 0x8000; 
        }
        LATB = 0xEFFF;   
        for ( j = 0; j < 3; j++){
            delay();
            //LATB = 0xEFFF;
            LATB = LATB << 1;
            LATB |= 0x1000;
            
        }
           
           
                   

    }
    return 0;
}
