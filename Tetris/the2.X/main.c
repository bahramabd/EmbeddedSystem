// ============================ //
// Do not edit this part!!!!    //
// ============================ //
// 0x300001 - CONFIG1H
#pragma config OSC = HSPLL      // Oscillator Selection bits (HS oscillator,
                                // PLL enabled (Clock Frequency = 4 x FOSC1))
#pragma config FCMEN = OFF      // Fail-Safe Clock Monitor Enable bit
                                // (Fail-Safe Clock Monitor disabled)
#pragma config IESO = OFF       // Internal/External Oscillator Switchover bit
                                // (Oscillator Switchover mode disabled)
// 0x300002 - CONFIG2L
#pragma config PWRT = OFF       // Power-up Timer Enable bit (PWRT disabled)
#pragma config BOREN = OFF      // Brown-out Reset Enable bits (Brown-out
                                // Reset disabled in hardware and software)
// 0x300003 - CONFIG1H
#pragma config WDT = OFF        // Watchdog Timer Enable bit
                                // (WDT disabled (control is placed on the SWDTEN bit))
// 0x300004 - CONFIG3L
// 0x300005 - CONFIG3H
#pragma config LPT1OSC = OFF    // Low-Power Timer1 Oscillator Enable bit
                                // (Timer1 configured for higher power operation)
#pragma config MCLRE = ON       // MCLR Pin Enable bit (MCLR pin enabled;
                                // RE3 input pin disabled)
// 0x300006 - CONFIG4L
#pragma config LVP = OFF        // Single-Supply ICSP Enable bit (Single-Supply
                                // ICSP disabled)
#pragma config XINST = OFF      // Extended Instruction Set Enable bit
                                // (Instruction set extension and Indexed
                                // Addressing mode disabled (Legacy mode))

#pragma config DEBUG = OFF      // Disable In-Circuit Debugger

#define KHZ 1000UL
#define MHZ (KHZ * KHZ)
#define _XTAL_FREQ (40UL * MHZ)

// ============================ //
//             End              //
// ============================ //

#include <xc.h>
#include <stdint.h>

#define T_PRELOAD_LOW 0xFF
#define T_PRELOAD_HIGH 0x66
#define MOVE_RIGHT PORTGbits.RG0
#define MOVE_UP PORTGbits.RG4
#define MOVE_DOWN PORTGbits.RG3
#define MOVE_LEFT PORTGbits.RG2

uint8_t Submissions[4][8];

struct Dot{
    uint8_t portPosition;
    uint8_t bitPosition ;
};
struct L{
    uint8_t portPosition;
    uint8_t bitPosition;
    uint8_t rotatePosition;
};
struct Square{
    uint8_t portPosition;
    uint8_t bitPosition;
};

struct Dot dot;
struct L l;
struct Square square;

int ledCount = 0;
int count = 0;
int figure = 0;
int portPrev = 0;
int light = 1;
int digit=0;


void printMatrix() {
    int x, y, dum=0, multi=1;
    int output[4];
    for (x = 0; x<4; x++){
        for(y=0; y<8; y++){
            dum+=(Submissions[x][y]) * multi;
            multi*=2;
        }
        multi=1;
        output[x]=dum;
        dum=0;
    }
    LATC=output[0];
    LATD=output[1];
    LATE=output[2];
    LATF=output[3];
}

int digit_to_segment(int digit) {
    static int segment_map[] = {
        0x3F, 0x06, 0x5B, 0x4F, // 0-3
        0x66, 0x6D, 0x7D, 0x07, // 4-7
        0x7F, 0x6F  // 8-9
    };
    return segment_map[digit];
}



void setDisplay () {
    int tens = ledCount / 10;
    int ones = ledCount % 10;

    switch (digit) {
        case 0:
            PORTH = 0x08; 
            PORTJ = digit_to_segment(ones);
            break;
        case 1:
            PORTH = 0x04; 
            PORTJ = digit_to_segment(tens);
            break;
        case 2:
            PORTH = 0x02; 
            PORTJ = digit_to_segment(0);  
            break;
        case 3:
            PORTH = 0x01; 
            PORTJ = digit_to_segment(0);
            break;
    }

    digit = (digit + 1) % 4; 
}



void delay(int x){
    for(int i=0; i<x; i++){
        setDisplay();
        __delay_ms(1);
    }
}
void set(int portnum, int bitnum){

    switch(portnum){
        case 0:
            LATC= LATC | (1<<bitnum);
            break;
        case 1:
            LATD= LATD | (1<<bitnum);
            break;
        case 2:
            LATE= LATE | (1<<bitnum);
            break;
        case 3:
            LATF= LATF | (1<<bitnum);
    }
}

void clear(int portnum, int bitnum){
    switch(portnum){
        case 0:
            LATC= LATC & ~(1<<bitnum);
            break;
        case 1:
            LATD= LATD & ~(1<<bitnum);
            break;
        case 2:
            LATE= LATE & ~(1<<bitnum);
            break;
        case 3:
            LATF= LATF & ~(1<<bitnum);
    }
}



void moveRight() {
    if (figure == 0) { 
        switch(dot.portPosition) {
            case 0: // PORTC
                // Turn off the current LED
                if (Submissions[0][dot.bitPosition]){
                    LATC |= (1 << dot.bitPosition);
                }
                else LATC &= ~(1 << dot.bitPosition); 
                dot.portPosition = 1; // Move to PORTD
                LATD |= (1 << dot.bitPosition); 
                break;
            case 1: // PORTD
                
                if (Submissions[1][dot.bitPosition]){
                    LATD |= (1 << dot.bitPosition);
                }
                else LATD &= ~(1 << dot.bitPosition);
                dot.portPosition = 2; // Move to PORTE
                LATE |= (1 << dot.bitPosition);
                break;
            case 2: // PORTE
                
                if (Submissions[2][dot.bitPosition]){
                    LATE |= (1 << dot.bitPosition);
                }
                else LATE &= ~(1 << dot.bitPosition);
                dot.portPosition = 3; // Move to PORTF
                LATF |= (1 << dot.bitPosition);
                break;
            case 3: // PORTF
              
                break;
        }
    }
    if (figure == 1) { 
        switch(square.portPosition) {
            case 0: // PORTC
               
                
                if (Submissions[0][square.bitPosition] && Submissions[0][square.bitPosition+1]){
                    LATC |= ((1 << square.bitPosition)+(2 << square.bitPosition));
                }
                else if (Submissions[0][square.bitPosition]) LATC |= (1 << square.bitPosition);
                else if (Submissions[0][square.bitPosition+1]) LATC |= (2 << square.bitPosition);
                else  LATC &= ~((1 << square.bitPosition)+(2 << square.bitPosition));
                if (Submissions[1][square.bitPosition]&& Submissions[1][square.bitPosition+1]){
                    LATD |= ((1 << square.bitPosition)+(2 << square.bitPosition));
                }
                else LATD &= ~((1 << square.bitPosition)+(2 << square.bitPosition));
                square.portPosition = 1;
                LATD |= ((1 << square.bitPosition)+(2 << square.bitPosition));
                LATE |= ((1 << square.bitPosition)+(2 << square.bitPosition));
                break;
            case 1: // PORTD
                if (Submissions[1][square.bitPosition] && Submissions[1][square.bitPosition+1]){
                    LATD |= ((1 << square.bitPosition)+(2 << square.bitPosition));
                }
                else if (Submissions[1][square.bitPosition]) LATD |= (1 << square.bitPosition);
                else if (Submissions[1][square.bitPosition+1]) LATD |= (2 << square.bitPosition);
                else  LATD &= ~((1 << square.bitPosition)+(2 << square.bitPosition));
                if (Submissions[1][square.bitPosition]&& Submissions[1][square.bitPosition+1]){
                    LATE |= ((1 << square.bitPosition)+(2 << square.bitPosition));
                }
                else LATE &= ~((1 << square.bitPosition)+(2 << square.bitPosition));
                square.portPosition = 2;
                LATE |= ((1 << square.bitPosition)+(2 << square.bitPosition));
                LATF |= ((1 << square.bitPosition)+(2 << square.bitPosition));
                break;
            case 2: // PORTE
                break;
        }
    }
    if (figure==2){
        switch (l.rotatePosition){
            case 0: 
               if (l.portPosition == 3) break;
               l.portPosition++;
               if(Submissions[l.portPosition-2][l.bitPosition]){set(l.portPosition-2, l.bitPosition);}
               else{clear(l.portPosition-2, l.bitPosition);}
               if(Submissions[l.portPosition-1][l.bitPosition+1]){set(l.portPosition-1, l.bitPosition+1);}
               else{ clear(l.portPosition-1, l.bitPosition+1); }
               
               set(l.portPosition, l.bitPosition);
               set(l.portPosition, l.bitPosition+1);
               break;
            case 1:
                if (l.portPosition == 3) break;
                l.portPosition++;
               if(Submissions[l.portPosition-2][l.bitPosition]){set(l.portPosition-2, l.bitPosition);}
               else{clear(l.portPosition-2, l.bitPosition);}
               if(Submissions[l.portPosition-1][l.bitPosition-1]){set(l.portPosition-1, l.bitPosition-1);}
               else{ clear(l.portPosition-1, l.bitPosition-1); }
               
               set(l.portPosition, l.bitPosition-1);
               set(l.portPosition, l.bitPosition);
               break;
            case 2:
               if (l.portPosition == 2) break;
               l.portPosition++;
               if(Submissions[l.portPosition-1][l.bitPosition-1]){set(l.portPosition-1, l.bitPosition-1);}
               else{clear(l.portPosition-1, l.bitPosition-1);}
               if(Submissions[l.portPosition-2][l.bitPosition]){set(l.portPosition-2, l.bitPosition);}
               else{ clear(l.portPosition-2, l.bitPosition); }
               
               set(l.portPosition, l.bitPosition-1);
               set(l.portPosition+1, l.bitPosition);
               break;   
            case 3:
               if (l.portPosition == 2) break;
               l.portPosition++;
               if(Submissions[l.portPosition-1][l.bitPosition+1]){set(l.portPosition-1, l.bitPosition+1);}
               else{clear(l.portPosition-1, l.bitPosition+1);}
               if(Submissions[l.portPosition-1][l.bitPosition]){set(l.portPosition-1, l.bitPosition);}
               else{ clear(l.portPosition-1, l.bitPosition); }
              
               set(l.portPosition, l.bitPosition+1);
               set(l.portPosition+1, l.bitPosition);
               break;       
            
        }
        
    }
}

void moveLeft() {
    if (figure == 0) { 
        switch(dot.portPosition) {
            case 0: // PORTC
                
                break;
            case 1: // PORTD
                 // Turn off the current LED
                if (Submissions[1][dot.bitPosition]){
                    LATD |= (1 << dot.bitPosition);
                }
                else LATD &= ~(1 << dot.bitPosition);
                dot.portPosition = 0; 
                LATC |= (1 << dot.bitPosition); 
                break;
            case 2: // PORTE
                
                if (Submissions[2][dot.bitPosition]){
                    LATE |= (1 << dot.bitPosition);
                }
                else LATE &= ~(1 << dot.bitPosition);
                dot.portPosition = 1; // Move to PORTD
                LATD |= (1 << dot.bitPosition);
                break;
            case 3: // PORTF
                
                if (Submissions[3][dot.bitPosition]){
                    LATF |= (1 << dot.bitPosition);
                }
                else LATF &= ~(1 << dot.bitPosition);
                dot.portPosition = 2; // Move to PORTE
                LATE |= (1 << dot.bitPosition);
                break;
        }
    }
    if (figure == 1) { 
        switch(square.portPosition) {
            case 0: 
                
                break;
            case 1: 
                
               
                if (Submissions[2][square.bitPosition]&&Submissions[2][square.bitPosition+1]){
                    LATE |= ((1 << square.bitPosition)+(2 << square.bitPosition));
                }
                else if (Submissions[2][square.bitPosition])LATE |= (1 << square.bitPosition);
                else if (Submissions[2][square.bitPosition+1])LATE |= ((2 << square.bitPosition));
                else LATE &= ~((1 << square.bitPosition)+(2 << square.bitPosition));
                if (Submissions[1][square.bitPosition]&&Submissions[1][square.bitPosition+1]){
                    LATD |= ((1 << square.bitPosition)+(2 << square.bitPosition));
                }
                else LATD &= ~((1 << square.bitPosition)+(2 << square.bitPosition));
                square.portPosition = 0;
                LATC |= ((1 << square.bitPosition)+(2 << square.bitPosition));
                LATD |= ((1 << square.bitPosition)+(2 << square.bitPosition));
                break;
            case 2: // PORTE
                if (Submissions[3][square.bitPosition]&&Submissions[3][square.bitPosition+1]){
                    LATF |= ((1 << square.bitPosition)+(2 << square.bitPosition));
                }
                else if (Submissions[3][square.bitPosition])LATF |= (1 << square.bitPosition);
                else if (Submissions[3][square.bitPosition+1])LATF |= ((2 << square.bitPosition));
                else LATF &= ~((1 << square.bitPosition)+(2 << square.bitPosition));
                if (Submissions[2][square.bitPosition]&&Submissions[2][square.bitPosition+1]){
                    LATE |= ((1 << square.bitPosition)+(2 << square.bitPosition));
                }
                else LATE &= ~((1 << square.bitPosition)+(2 << square.bitPosition));
                square.portPosition = 1;
                LATD |= ((1 << square.bitPosition)+(2 << square.bitPosition));
                LATE |= ((1 << square.bitPosition)+(2 << square.bitPosition));
                break;
        }
    }
    if (figure==2){
        switch (l.rotatePosition){
            case 0: 
               if (l.portPosition == 1) break;
               l.portPosition--;
               if(Submissions[l.portPosition+1][l.bitPosition]){set(l.portPosition+1, l.bitPosition);}
               else{clear(l.portPosition+1, l.bitPosition);}
               if(Submissions[l.portPosition+1][l.bitPosition-1]){set(l.portPosition+1, l.bitPosition-1);}
               else{ clear(l.portPosition+1, l.bitPosition-1); }
               
               set(l.portPosition, l.bitPosition+1);
               set(l.portPosition-1, l.bitPosition);
               break;
            case 1:
                if (l.portPosition == 1) break;
                l.portPosition--;
               if(Submissions[l.portPosition+1][l.bitPosition]){set(l.portPosition+1, l.bitPosition);}
               else{clear(l.portPosition+1, l.bitPosition);}
               if(Submissions[l.portPosition+1][l.bitPosition-1]){set(l.portPosition+1, l.bitPosition-1);}
               else{ clear(l.portPosition+1, l.bitPosition-1); }
               
               set(l.portPosition-1, l.bitPosition);
               set(l.portPosition, l.bitPosition-1);
               break;
            case 2:
               if (l.portPosition == 0) break;
               l.portPosition--;
               if(Submissions[l.portPosition+1][l.bitPosition-1]){set(l.portPosition+1, l.bitPosition-1);}
               else{clear(l.portPosition+1, l.bitPosition-1);}
               if(Submissions[l.portPosition+2][l.bitPosition]){set(l.portPosition+2, l.bitPosition);}
               else{ clear(l.portPosition+2, l.bitPosition); }
               
               set(l.portPosition, l.bitPosition-1);
               set(l.portPosition, l.bitPosition);
               break;   
            case 3:
               if (l.portPosition == 0) break;
               l.portPosition--;
               if(Submissions[l.portPosition+2][l.bitPosition]){set(l.portPosition+2, l.bitPosition);}
               else{clear(l.portPosition+2, l.bitPosition);}
               if(Submissions[l.portPosition+1][l.bitPosition+1]){set(l.portPosition+1, l.bitPosition+1);}
               else{ clear(l.portPosition+1, l.bitPosition+1); }
              
               set(l.portPosition, l.bitPosition+1);
               set(l.portPosition, l.bitPosition);
               break;       
            
        }
        
    }
}

void moveUp() {
    if (figure == 0) {
        switch(dot.portPosition) {
            case 0:
                if (dot.bitPosition == 0) break; 
                 // Clear the current position
                if (Submissions[0][dot.bitPosition]){
                    LATC |= (1<<dot.bitPosition);
                }
                else LATC &= ~(1 << dot.bitPosition); 
                dot.bitPosition -= 1;
                LATC |= (1 << dot.bitPosition); 
                break;
            case 1:
                if (dot.bitPosition == 0) break;
                
                if (Submissions[1][dot.bitPosition]){
                    LATD |= (1<<dot.bitPosition);
                }
                else LATD &= ~(1 << dot.bitPosition);
                dot.bitPosition -= 1;
                LATD |= (1 << dot.bitPosition);
                break;
            case 2:
                if (dot.bitPosition == 0) break;
                
                if (Submissions[2][dot.bitPosition]){
                    LATE |= (1<<dot.bitPosition);
                }
                else LATE &= ~(1 << dot.bitPosition); 
                dot.bitPosition -= 1;
                LATE |= (1 << dot.bitPosition);
                break;
            case 3:
                if (dot.bitPosition == 0) break;
                
                if (Submissions[3][dot.bitPosition]){
                    LATF |= (1<<dot.bitPosition);
                }
                else LATF &= ~(1 << dot.bitPosition);
                dot.bitPosition -= 1;
                LATF |= (1 << dot.bitPosition);
                break;
        }
    }
    if (figure == 1) {
        switch(square.portPosition) {
            case 0:
                if (square.bitPosition == 0) break;
                
                
                if (Submissions[0][square.bitPosition+1]){
                    LATC |= (2<<square.bitPosition);
                    
                }
                else LATC &= ~((1 << square.bitPosition)+(2 << square.bitPosition));
                if (Submissions[1][square.bitPosition+1]){
                    LATD |= (2<<square.bitPosition);
                    
                }
                else LATD &= ~((1 << square.bitPosition)+(2 << square.bitPosition));
                square.bitPosition -= 1;
                
                LATC |= ((1 << square.bitPosition)+(2 << square.bitPosition));
                LATD |= ((1 << square.bitPosition)+(2 << square.bitPosition));
                break;
            case 1:
                if (square.bitPosition == 0) break;
                
                
                if (Submissions[1][square.bitPosition+1]){
                    LATD |= (2<<square.bitPosition);
                    
                }
                else LATD &= ~((1 << square.bitPosition)+(2 << square.bitPosition));
                if (Submissions[2][square.bitPosition+1]){
                    LATE |= (2<<square.bitPosition);
                    
                }
                else LATE &= ~((1 << square.bitPosition)+(2 << square.bitPosition));
                square.bitPosition -= 1;
                
                LATD |= ((1 << square.bitPosition)+(2 << square.bitPosition));
                LATE |= ((1 << square.bitPosition)+(2 << square.bitPosition));
                break;
            case 2:
                if (square.bitPosition == 0) break;
                
                
                if (Submissions[2][square.bitPosition+1]){
                    LATE |= (2<<square.bitPosition);
                    
                }
                else LATE &= ~((1 << square.bitPosition)+(2 << square.bitPosition));
                if (Submissions[3][square.bitPosition+1]){
                    LATF |= (2<<square.bitPosition);
                    
                }
                else LATF &= ~((1 << square.bitPosition)+(2 << square.bitPosition));
                square.bitPosition -= 1;
                
                LATE |= ((1 << square.bitPosition)+(2 << square.bitPosition));
                LATF |= ((1 << square.bitPosition)+(2 << square.bitPosition));
                break;
        }
        
    }
    if (figure==2){
        switch (l.rotatePosition){
            case 0: 
               if (l.bitPosition == 0) break;
               if(Submissions[l.portPosition-1][l.bitPosition]){set(l.portPosition-1, l.bitPosition);}
               else{clear(l.portPosition-1, l.bitPosition);}
               if(Submissions[l.portPosition][l.bitPosition+1]){set(l.portPosition, l.bitPosition+1);}
               else{ clear(l.portPosition, l.bitPosition+1); }
               l.bitPosition--;
               set(l.portPosition, l.bitPosition);
               set(l.portPosition-1, l.bitPosition);
               break;
            case 1:
                if (l.bitPosition == 1) break;
                l.bitPosition--;
               if(Submissions[l.portPosition][l.bitPosition+1]){set(l.portPosition, l.bitPosition+1);}
               else{clear(l.portPosition, l.bitPosition+1);}
               if(Submissions[l.portPosition-1][l.bitPosition+1]){set(l.portPosition-1, l.bitPosition+1);}
               else{ clear(l.portPosition-1, l.bitPosition+1); }
               
               set(l.portPosition-1, l.bitPosition);
               set(l.portPosition, l.bitPosition-1);
               break;
            case 2:
               if (l.bitPosition == 1) break;
               l.bitPosition--;
               if(Submissions[l.portPosition][l.bitPosition+1]){set(l.portPosition, l.bitPosition+1);}
               else{clear(l.portPosition, l.bitPosition+1);}
               if(Submissions[l.portPosition+1][l.bitPosition+1]){set(l.portPosition+1, l.bitPosition+1);}
               else{ clear(l.portPosition+1, l.bitPosition+1); }
               
               set(l.portPosition+1, l.bitPosition);
               set(l.portPosition, l.bitPosition-1);
               break;   
            case 3:
               if (l.bitPosition == 0) break;
               l.bitPosition--;
               if(Submissions[l.portPosition][l.bitPosition+2]){set(l.portPosition, l.bitPosition+2);}
               else{clear(l.portPosition, l.bitPosition+2);}
               if(Submissions[l.portPosition+1][l.bitPosition+1]){set(l.portPosition+1, l.bitPosition+1);}
               else{ clear(l.portPosition+1, l.bitPosition+1); }
              
               set(l.portPosition+1, l.bitPosition);
               set(l.portPosition, l.bitPosition);
               break;       
            
        }
        
    }
}

void moveDown() {
    if (figure == 0) {
        switch(dot.portPosition) {
            case 0:
                if (dot.bitPosition == 7) break;
                if (Submissions[0][dot.bitPosition]){
                    LATC |= (1<<dot.bitPosition);
                }
                else LATC &= ~(1 << dot.bitPosition);
                
                dot.bitPosition += 1;
                LATC |= (1 << dot.bitPosition);
                break;
            case 1:
                if (dot.bitPosition == 7) break;
                if (Submissions[1][dot.bitPosition]){
                    LATD |= (1<<dot.bitPosition);
                }
                else LATD &= ~(1 << dot.bitPosition);
                
                dot.bitPosition += 1;
                LATD |= (1 << dot.bitPosition);
                break;
            case 2:
                if (dot.bitPosition == 7) break;
                if (Submissions[2][dot.bitPosition]){
                    LATE |= (1<<dot.bitPosition);
                }
                else LATE &= ~(1 << dot.bitPosition);
                
                dot.bitPosition += 1;
                LATE |= (1 << dot.bitPosition);
                break;
            case 3:
                if (dot.bitPosition == 7) break;
                LATF &= ~(1 << dot.bitPosition);
                if (Submissions[3][dot.bitPosition]){
                    LATF |= (1<<dot.bitPosition);
                }
                else  LATF &= ~(1 << dot.bitPosition);
                dot.bitPosition += 1;
                LATF |= (1 << dot.bitPosition);
                break;
        }
    }
    if (figure == 1) {
        switch(square.portPosition) {
            case 0:
                if (square.bitPosition == 6) break;
                if (Submissions[0][square.bitPosition]){
                    LATC |= (1<<square.bitPosition);
                }
                else LATC &= ~((1 << square.bitPosition)+(2 << square.bitPosition));
                if (Submissions[1][square.bitPosition]){
                    LATD |= (1<<square.bitPosition);
                }
                else 
                LATD &= ~((1 << square.bitPosition)+(2 << square.bitPosition));
                
                square.bitPosition += 1;
               
                LATC |= ((1 << square.bitPosition)+(2 << square.bitPosition));
                LATD |= ((1 << square.bitPosition)+(2 << square.bitPosition));
                
                break;
            case 1:
                if (square.bitPosition == 6) break;
                
                if (Submissions[1][square.bitPosition]){
                    LATD |= (1<<square.bitPosition);
                    
                }
                else LATD &= ~((1 << square.bitPosition)+(2 << square.bitPosition));
                if (Submissions[2][square.bitPosition]){
                    LATE |= (1<<square.bitPosition);
                }
                else LATE &= ~((1 << square.bitPosition)+(2 << square.bitPosition));
                square.bitPosition += 1;
                LATD |= ((1 << square.bitPosition)+(2 << square.bitPosition));
                LATE |= ((1 << square.bitPosition)+(2 << square.bitPosition));
                break;
            case 2:
                if (square.bitPosition == 6) break;
                
                if (Submissions[2][square.bitPosition]){
                    LATE |= (1<<square.bitPosition);
                    
                }
                else LATE &= ~((1 << square.bitPosition)+(2 << square.bitPosition));
                if (Submissions[3][square.bitPosition]){
                    LATF |= (1<<square.bitPosition);
                }
                else LATF &= ~((1 << square.bitPosition)+(2 << square.bitPosition));
                square.bitPosition += 1;
                LATE |= ((1 << square.bitPosition)+(2 << square.bitPosition));
                LATF |= ((1 << square.bitPosition)+(2 << square.bitPosition));
                break;
        }
    }
    if (figure==2){
        switch (l.rotatePosition){
            case 0: 
               if (l.bitPosition == 6) break;
               if(Submissions[l.portPosition-1][l.bitPosition]){set(l.portPosition-1, l.bitPosition);}
               else{clear(l.portPosition-1, l.bitPosition);}
               if(Submissions[l.portPosition][l.bitPosition]){set(l.portPosition, l.bitPosition);}
               else{ clear(l.portPosition, l.bitPosition); }
               l.bitPosition++;
               set(l.portPosition-1, l.bitPosition);
               set(l.portPosition, l.bitPosition+1);
               break;
            case 1:
                if (l.bitPosition == 7) break;
               if(Submissions[l.portPosition][l.bitPosition-1]){set(l.portPosition, l.bitPosition-1);}
               else{clear(l.portPosition, l.bitPosition-1);}
               if(Submissions[l.portPosition-1][l.bitPosition]){set(l.portPosition-1, l.bitPosition);}
               else{ clear(l.portPosition-1, l.bitPosition); }
               l.bitPosition++;
               set(l.portPosition-1, l.bitPosition);
               set(l.portPosition, l.bitPosition);
               break;
            case 2:
               if (l.bitPosition == 7) break;
               if(Submissions[l.portPosition][l.bitPosition-1]){set(l.portPosition, l.bitPosition-1);}
               else{clear(l.portPosition, l.bitPosition-1);}
               if(Submissions[l.portPosition+1][l.bitPosition]){set(l.portPosition+1, l.bitPosition);}
               else{ clear(l.portPosition+1, l.bitPosition); }
               l.bitPosition++;
               set(l.portPosition+1, l.bitPosition);
               set(l.portPosition, l.bitPosition);
               break;   
            case 3:
               if (l.bitPosition == 6) break;
               if(Submissions[l.portPosition][l.bitPosition+1]){set(l.portPosition, l.bitPosition+1);}
               else{clear(l.portPosition, l.bitPosition+1);}
               if(Submissions[l.portPosition][l.bitPosition]){set(l.portPosition, l.bitPosition);}
               else{ clear(l.portPosition, l.bitPosition); }
               l.bitPosition++;
               set(l.portPosition+1, l.bitPosition);
               set(l.portPosition, l.bitPosition+1);
               break;       
            
        }
        
    }
}

void blink(){
    if (figure==0){
    switch(dot.portPosition){
        case 0:
            portPrev=PORTC;
            if (light){ LATC &= ~(1 << dot.bitPosition); light=0; break;}
            if (!light){ LATC |= (1 << dot.bitPosition); light=1; break;}
            
        case 1:
            portPrev=PORTD;
            if (light){ LATD &= ~(1 << dot.bitPosition); light=0; break;}
            if (!light){ LATD |= (1 << dot.bitPosition); light=1; break;}
            break;
        case 2:
            portPrev=PORTE;
            if (light){ LATE &= ~(1 << dot.bitPosition); light=0; break;}
            if (!light){ LATE |= (1 << dot.bitPosition); light=1; break;}
            break;
        case 3:
            portPrev=PORTF;
            if (light){ LATF &= ~(1 << dot.bitPosition); light=0; break;}
            if (!light){ LATF |= (1 << dot.bitPosition); light=1; break;}
            break;
    }
    }
    if (figure==1){
       
    switch(square.portPosition){
        case 0:
            portPrev=PORTC;
            if (light){
            LATC = LATC &= ~((1<<square.bitPosition)+(2<<square.bitPosition));
            LATD = LATD &= ~((1<<square.bitPosition)+(2<<square.bitPosition));
            light=0;
            
            break;
            }
            if (!light){
            LATC = LATC |= ((1<<square.bitPosition)+(2<<square.bitPosition));
            LATD = LATD |= ((1<<square.bitPosition)+(2<<square.bitPosition));
            light=1;
            break;
            }
        case 1:
            portPrev=PORTC;
            if (light){
            LATD = LATD &= ~((1<<square.bitPosition)+(2<<square.bitPosition));
            LATE = LATE &= ~((1<<square.bitPosition)+(2<<square.bitPosition));
            light=0;
            break;
            }
            if (!light){
            LATD = LATD |= ((1<<square.bitPosition)+(2<<square.bitPosition));
            LATE = LATE |= ((1<<square.bitPosition)+(2<<square.bitPosition));
            light=1;
            break;
            }
        case 2:
            portPrev=PORTC;
            if (light){
            LATE = LATE &= ~((1<<square.bitPosition)+(2<<square.bitPosition));
            LATF = LATF &= ~((1<<square.bitPosition)+(2<<square.bitPosition));
            light=0;
            break;
            }
            if (!light){
            LATE = LATE |= ((1<<square.bitPosition)+(2<<square.bitPosition));
            LATF = LATF |= ((1<<square.bitPosition)+(2<<square.bitPosition));
            light=1;
            break;
            }
    }
    }
    if (figure==2){
      if (l.rotatePosition==0){   
        if(light){
            set(l.portPosition, l.bitPosition);
            set(l.portPosition-1, l.bitPosition);
            set(l.portPosition, l.bitPosition+1);
            light=0;
        }
        else{
            clear(l.portPosition, l.bitPosition);
            clear(l.portPosition-1, l.bitPosition);
            clear(l.portPosition, l.bitPosition+1);
            light=1;
            }
        
        }
        if (l.rotatePosition==1){  
        if(light){
            set(l.portPosition, l.bitPosition);
            set(l.portPosition-1, l.bitPosition);
            set(l.portPosition, l.bitPosition-1);
            light=0;
        }
        else{
            clear(l.portPosition, l.bitPosition);
            clear(l.portPosition-1, l.bitPosition);
            clear(l.portPosition, l.bitPosition-1);
            light=1;
            }
        
        }
      if (l.rotatePosition==2){  
        if(light){
            set(l.portPosition, l.bitPosition);
            set(l.portPosition+1, l.bitPosition);
            set(l.portPosition, l.bitPosition-1);
            light=0;
        }
        else{
            clear(l.portPosition, l.bitPosition);
            clear(l.portPosition+1, l.bitPosition);
            clear(l.portPosition, l.bitPosition-1);
            light=1;
            }
        
        }
      if (l.rotatePosition==3){  
        if(light){
            set(l.portPosition, l.bitPosition);
            set(l.portPosition+1, l.bitPosition);
            set(l.portPosition, l.bitPosition+1);
            light=0;
        }
        else{
            clear(l.portPosition, l.bitPosition);
            clear(l.portPosition+1, l.bitPosition);
            clear(l.portPosition, l.bitPosition+1);
            light=1;
            }
        
        }
     }
}
void Init()
{
    int i,j;
    
    for(i=0; i<4; i++)
        for(j=0; j<8; j++)
            Submissions[i][j]=0;

    ledCount = 0;
    count = 0;
    figure = 0;
    portPrev = 0;
    light = 1;
    digit=0;
    LATB = 0x00; PORTB = 0x00; TRISB = 0xF0;
    LATA = 0x00; PORTA = 0x00; TRISA = 0x00;
    // B
    LATF = 0x00; PORTF = 0x00; TRISF = 0x00;
    // C
    LATC = 0x00; PORTC = 0x00; TRISC = 0x00;
    // D
    LATD = 0x00; PORTD = 0x00; TRISD = 0x00;
    LATE = 0x00; PORTE = 0x00; TRISE = 0x00;
   
    LATJ = 0x00; PORTJ = 0x00; TRISJ = 0x00;
    
    LATG = 0x00; PORTG = 0x00; TRISG = 0x1D;
    
    dot.bitPosition=0; dot.portPosition=0;
    l.bitPosition=0; l.portPosition=1; l.rotatePosition=0;
    square.bitPosition=0; square.portPosition=0;
    
    
    for(i=0; i<4; i++)
        for(j=0; j<8; j++)
            Submissions[i][j]=0;
    
    LATH = 0x00; PORTH = 0x00; TRISH = 0x00;
    LATJ = 0x00; PORTJ = 0x00; TRISJ = 0x00;
    
  
}
void rotate(){
    if (figure==2){
                if(l.rotatePosition == 0){
                    
                        if (Submissions[l.portPosition-1][l.bitPosition]) set(l.portPosition-1, l.bitPosition); 
                        else clear(l.portPosition-1, l.bitPosition);
                        set(l.portPosition-1, l.bitPosition+1);;
                    
                    l.rotatePosition= 1;
                    l.bitPosition++;
                }

                else if(l.rotatePosition == 1){
                    
                        if (Submissions[l.portPosition][l.bitPosition-1]) set(l.portPosition, l.bitPosition-1);
                        else clear(l.portPosition, l.bitPosition-1);
                        set(l.portPosition-1, l.bitPosition-1);;
                    
                    l.rotatePosition= 2;
                    l.portPosition--;
                }
                else if(l.rotatePosition == 2){
                    
                        if (Submissions[l.portPosition+1][l.bitPosition]) set(l.portPosition+1, l.bitPosition);
                        else clear(l.portPosition+1, l.bitPosition);
                        set(l.portPosition+1, l.bitPosition-1);;
                    
                    l.rotatePosition= 3;
                    l.bitPosition--;
                }
                else if(l.rotatePosition == 3){
                    
                        if (Submissions[l.portPosition][l.bitPosition+1]) set(l.portPosition, l.bitPosition+1);
                        else clear(l.portPosition, l.bitPosition+1);
                        set(l.portPosition+1, l.bitPosition+1);;
                    
                    l.rotatePosition= 0;
                    l.portPosition++;
                }
            }

}
void submit() {
    switch (figure) {
        case 0:
            if (Submissions[dot.portPosition][dot.bitPosition] != 1){
                Submissions[dot.portPosition][dot.bitPosition] = 1;
                dot.bitPosition=0; dot.portPosition=0;
                ledCount++;
                figure = 1;
                light=1;
                count=0;
                //LATC=0x03; LATD=0x03;
            }
            break;
        case 1:
            if (Submissions[square.portPosition][square.bitPosition] != 1 &
                Submissions[square.portPosition + 1][square.bitPosition] != 1 &
                Submissions[square.portPosition][square.bitPosition + 1] != 1 &
                Submissions[square.portPosition + 1][square.bitPosition + 1] != 1){
                
                Submissions[square.portPosition][square.bitPosition] = 1; 
                Submissions[square.portPosition + 1][square.bitPosition] = 1;
                Submissions[square.portPosition][square.bitPosition + 1] = 1;
                Submissions[square.portPosition + 1][square.bitPosition + 1] = 1;
                square.bitPosition=0; square.portPosition=0;
                ledCount = ledCount + 4;
                figure = 2;
                //LATC=0x01;
                light=1;
                count=0;
            }
            break;
        case 2:
        switch (l.rotatePosition) {
        case 0:
            if (Submissions[l.portPosition][l.bitPosition] != 1 &
                Submissions[l.portPosition - 1][l.bitPosition] != 1 &
                Submissions[l.portPosition][l.bitPosition + 1] != 1) {

                Submissions[l.portPosition][l.bitPosition] = 1;
                Submissions[l.portPosition - 1][l.bitPosition] = 1;
                Submissions[l.portPosition][l.bitPosition + 1] = 1;
                l.bitPosition = 0;
                l.portPosition = 1;
                l.rotatePosition = 0;
                ledCount = ledCount + 3;
                figure = 0;
                count=0;
            }
            break;
        case 1:
            if (Submissions[l.portPosition][l.bitPosition] != 1 &
                Submissions[l.portPosition][l.bitPosition - 1] != 1 &
                Submissions[l.portPosition - 1][l.bitPosition] != 1) {

                Submissions[l.portPosition][l.bitPosition] = 1;
                Submissions[l.portPosition][l.bitPosition -1] = 1;
                Submissions[l.portPosition - 1][l.bitPosition] = 1;
                l.bitPosition = 0;
                l.portPosition = 1;
                l.rotatePosition = 0;
                ledCount = ledCount + 3;
                figure = 0;
                count=0;
            }
            break;
        case 2:
            if (Submissions[l.portPosition][l.bitPosition] != 1 &
                Submissions[l.portPosition][l.bitPosition - 1] != 1 &
                Submissions[l.portPosition +1][l.bitPosition] != 1) {

                Submissions[l.portPosition][l.bitPosition] = 1;
                Submissions[l.portPosition + 1][l.bitPosition] = 1;
                Submissions[l.portPosition][l.bitPosition - 1] = 1;
                l.bitPosition = 0;
                l.portPosition = 1;
                l.rotatePosition = 0;
                ledCount = ledCount + 3;
                figure = 0;
                count=0;
            }
            break;
        case 3:
            if (Submissions[l.portPosition][l.bitPosition] != 1 &
                Submissions[l.portPosition +1][l.bitPosition] != 1 &
                Submissions[l.portPosition][l.bitPosition + 1] != 1) {

                Submissions[l.portPosition][l.bitPosition] = 1;
                Submissions[l.portPosition][l.bitPosition + 1] = 1;
                Submissions[l.portPosition + 1][l.bitPosition] = 1;
                l.bitPosition = 0;
                l.portPosition = 1;
                l.rotatePosition = 0;
                ledCount = ledCount + 3;
                figure = 0;
                count=0;
            }
            break;
        }
        break;
    }
    if(ledCount==32){
        Init();
        LATC=0x01; //?
    }
}

void processInputs() {
    if (MOVE_RIGHT) {
        delay(50);
        moveRight();
        LATA0=~LATA0;
    }
    if (MOVE_UP) {
        delay(50);
        moveUp();
        LATA1=~LATA1;
    }
    if (MOVE_DOWN) {
        delay(50);
        moveDown();
        LATA2=~LATA2;
    }
    if (MOVE_LEFT) {
        delay(50);
        moveLeft();
        LATA3=~LATA3;
    }
}



void InitializeTimerAndInterrupts()
{
    // Enable pre-scalar
    // Full pre-scale
    // we also need to do in-code scaling
    delay(1000);
   
    T0CON = 0x00;
    T0CONbits.TMR0ON = 1;
    T0CONbits.T0PS2 = 1;
    T0CONbits.T0PS1 = 0;
    T0CONbits.T0PS0 = 1;
    // Pre-load the value
    TMR0H = T_PRELOAD_HIGH;
    TMR0L = T_PRELOAD_LOW;

    //RCONbits.IPEN = 0;
    INTCON = 0x00;
    INTCONbits.TMR0IE = 1;
    INTCONbits.RBIE = 1;
    INTCONbits.GIE = 1;
}

// ============================ //
//   INTERRUPT SERVICE ROUTINE  //
// ============================ //
__interrupt(high_priority)
void HandleInterrupt()
{
    // Timer overflowed (250 ms)
    if(INTCONbits.TMR0IF)
    {
        INTCONbits.TMR0IF = 0;
        blink();
        
        
        TMR0H = T_PRELOAD_HIGH;
        TMR0L = T_PRELOAD_LOW;
        count++;
        if (count==8){
            moveDown();
            
          
            count=0;}
       
        // Pre-load the value
       
    }
    if(INTCONbits.RBIF)
    {
        delay(48);
        // Read the value to satisfy the interrupt
        if (PORTBbits.RB7){
            rotate();
        }
        if (PORTBbits.RB6){
            delay(48);
            submit();
            printMatrix();
           
        }

        // Then clear the bit
        INTCONbits.RBIF = 0;
    }
}


__interrupt(low_priority)
void HandleInterrupt2()
{

}
// ============================ //
//            MAIN              //
// ============================ //
void main()
{
    
   
        
    Init();
    LATC=0x01;
    InitializeTimerAndInterrupts();
   
    // Main Loop
    while(1)
    {
        processInputs();
        setDisplay();
    }
}
