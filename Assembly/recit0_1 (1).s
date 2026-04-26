PROCESSOR    18F8722

#include <xc.inc>
CONFIG OSC = HSPLL, FCMEN = OFF, IESO = OFF, PWRT = OFF, BOREN = OFF, WDT = OFF, MCLRE = ON, LPT1OSC = OFF, LVP = OFF, XINST = OFF, DEBUG = OFF

GLOBAL resetVec ;not necessary / for debugging
GLOBAL var1
GLOBAL var2
GLOBAL result
    
;define space for the variables in RAM
PSECT udata_acs
var1:
    DS 1 ;allocate 1 byte for var1
var2:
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
    clrf result ; result = 0

    movlw 4     ; WREG = 4 hexadecimal -> 04h, binary -> 0100B
    movwf var1  ; var1 = 4; 

    movlw 5     ; WREG = 5
    movwf var2  ; var1 = 5; 

    call fSum   ; call the function fSum and PC will push the next instruction address to the Stack
    movwf result; result = WREG
    comf result ; result = the complement of the result value 
  
    goto main   ; Jump to the label main 

fSum:
    clrf temp_result 	; temp_result = 0
    movf var1,W		; WREG = var1 = 4
    addwf var2,0 	; WREG = WREG + var2
    movwf temp_result,1   ; temp_result = WREG 
    return		; The function terminates

end resetVec
	
	
	
	


