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
GLOBAL var3
GLOBAL result
GLOBAL counter1
GLOBAL counter2
GLOBAL counter3
GLOBAL butcheck
GlOBAL toggle
GLOBAL newbutcheck
GLOBAL newtoggle

; Define space for the variables in RAM
PSECT udata_acs
var1:
    DS 1 ; Allocate 1 byte for var1
var2:
    DS 1 
counter1:
    DS 1
counter2:
    DS 1
counter3:
    DS 1
butcheck:
    DS 1
toggle:
    DS 1
newbutcheck:
    DS 1
newtoggle:
    DS 1
var3:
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
    clrf var2   ; var2 = 0	
    clrf var3
    clrf counter1
    clrf counter2
    clrf counter3
    clrf butcheck
    clrf newbutcheck
    clrf result ; result = 0
    
    clrf TRISB
    clrf TRISC
    clrf TRISD
    setf TRISE ; PORTE is input
  
    
    setf PORTB
    setf LATC ; light up all pins in PORTC
    setf LATD
    movlw 1
    movwf toggle 
    movlw 1
    movwf newtoggle
    call busy_wait
    
    clrf PORTB
    clrf LATC ; light up all pins in PORTC
    clrf LATD
main_loop:
    ; Round robin
    call check_buttons
    call new_check_buttons
    call update_display
    goto main_loop
    
    
    
    

    busy_wait:
    ; for (var2 = 0; var 
    ; for (var1 = 255; var1 != 0; --var1)
    movlw 5
    movwf var3
    second_outer_loop:
       outer_loop_start:
	    setf var1 ; var1 = 255
	    loop_start:
		decf var1
		bnz loop_start
	    incfsz var2
	    bra outer_loop_start
	decf var3
	bnz second_outer_loop
    return
    
new_check_buttons:
    btfsc newbutcheck, 0 ; if butcheck is 0, skip
    bra this_case2
    bra that_case2
    this_case2:
	btfss PORTE, 0
	bra this_case_add2
	return
    this_case_add2:
	btg newbutcheck, 0
	btg newtoggle, 0
	return
    that_case2:
	btfsc PORTE, 0
	btg newbutcheck, 0
	return

check_buttons:
    btfsc butcheck, 0 ; if butcheck is 0, skip
    bra this_case
    bra that_case
    this_case:
	btfss PORTE, 1
	bra this_case_add
	return
    this_case_add:
	btg butcheck, 0
	btg toggle, 0
	return
    that_case:
	btfsc PORTE, 1
	btg butcheck, 0
	return
    
update_display:
    movlw 3
    movwf counter3
    second_outer_loop1:
       outer_loop_start1:
	    movlw 220
	    movwf counter1
	    loop_start1:
		decf counter1
		bnz loop_start1
	    call check_buttons
	    call new_check_buttons
	    incfsz counter2
	    bra outer_loop_start1
	    
	decf counter3
	bnz second_outer_loop1
display:
    btg LATD, 0
    btfsc newtoggle, 0
    bra newtoggle_1
    bra newtoggle_0
newtoggle_1:
    clrf LATC
    bra case_b
newtoggle_0:
    comf LATC, 0
    btfsc WREG, 0 ;skip if zero
    bra newgood_case
    bra newtoggle_1
newgood_case:
    rrcf LATC
    bra case_b
    
case_b:
    btfsc toggle, 0
    bra toggle_1
    bra toggle_0
toggle_1:
    clrf LATB
    return
toggle_0:
    comf LATB, 0
    btfsc WREG, 7 ;skip if zero
    bra good_case
    bra toggle_1
good_case:
    movlw 0
    movf LATB, 0
    addwf LATB
    incf LATB
    return
    
    
    
    


end resetVec