PROCESSOR 18F8722

#include <xc.inc>

; CONFIGURATION (DO NOT EDIT)
; CONFIG1H
CONFIG OSC = HSPLL      ; Oscillator Selection bits (HS oscillator, PLL enabled (Clock Frequency = 4 x FOSC1))
CONFIG FCMEN = OFF      ; Fail-Safe Clock Monitor Enable bit (Fail-Safe Clock Monitor disabled)
CONFIG IESO = OFF       ; Internal/External Oscillator Switchover bit (Oscillator Switchover mode disabled)
; CONFIG2L
CONFIG PWRT = OFF       ; Power-up Timer Enable bit (PWRT disabled)
CONFIG BOREN = OFF      ; Brown-out Reset Enable bits (Brown-out Reset disabled in hardware and software)
; CONFIG2H
CONFIG WDT = OFF        ; Watchdog Timer Enable bit (WDT disabled (control is placed on the SWDTEN bit))
; CONFIG3H
CONFIG LPT1OSC = OFF    ; Low-Power Timer1 Oscillator Enable bit (Timer1 configured for higher power operation)
CONFIG MCLRE = ON       ; MCLR Pin Enable bit (MCLR pin enabled; RE3 input pin disabled)
; CONFIG4L
CONFIG LVP = OFF        ; Single-Supply ICSP Enable bit (Single-Supply ICSP disabled)
CONFIG XINST = OFF      ; Extended Instruction Set Enable bit (Instruction set extension and Indexed Addressing mode disabled (Legacy mode))
CONFIG DEBUG = OFF      ; Disable In-Circuit Debugger


GLOBAL var1
GLOBAL var2
GLOBAL result
GLOBAL counter

; Define space for the variables in RAM
PSECT udata_acs
var1:
    DS 1 ; Allocate 1 byte for var1
var2:
    DS 1 
counter:
    DS 1 
temp_result:
    DS 1   
result: 
    DS 1


PSECT resetVec,class=CODE,reloc=2
resetVec:
    goto       main

PSECT CODE
main:
    clrf var1	; var1 = 0		
    clrf result ; result = 0
    
    movlw 128
    movwf counter
    
    ; PORTB
    ; LATB
    ; TRISB determines whether the port is input/output
    ; set output ports
    clrf TRISB
    clrf TRISC
    clrf TRISD
    setf TRISE ; PORTE is input
    
    movlw 00001111B
    movwf TRISA
    
    setf PORTB
    setf LATC ; light up all pins in PORTC
    setf LATD
    
    call busy_wait
    
    clrf PORTB
    clrf LATC ; light up all pins in PORTC
    clrf LATD
main_loop:
    ; Round robin
    call check_buttons
    call update_display
    goto main_loop

busy_wait:
    ; for (var2 = 0; var 
    ; for (var1 = 255; var1 != 0; --var1)
    movlw 128
    movwf var2 ; var2 = 128
    outer_loop_start:
	setf var1 ; var1 = 255
	loop_start:
	    decf var1
	    bnz loop_start
	incfsz var2
	bra outer_loop_start
    return

re0_pressed:
    return
check_buttons:
    btfsc PORTE, 0; check RE0, skip if 0
    rcall re0_pressed
    return
    
    
update_display:
    incfsz counter
    return
    counter_overflowed:
	comf PORTB
	movlw 128
	movwf counter
	return
    
    
end resetVec