; Author:               Owen Murphy
; Assignment Title:     P3, "Subtract Two Values" - This assembly project
;                       prompts the user for two values, subtracts the 
;                       second value from the first value and displays
;                       the difference to the user
; Due Date:             06-09-2020
; Date Created:         06-07-2020
; Date Last Modified:   06-09-2020
;

.586
.MODEL FLAT

INCLUDE io.h

.DATA
prompt1     BYTE    "Enter first number: ", 0
prompt2     BYTE    "Enter second number: ", 0
string      BYTE    40 DUP (?)
result      BYTE    "The difference is: ", 0
difference  BYTE    11 DUP (?), 0

.CODE
_MainProc PROC
    input       prompt1, string, 40       ; prompt user for 1st value
    atod        string                    ; convert user input to numeric (eax)
    mov         ebx, eax                  ; store 1st value in scratch (ebx)

    input       prompt2, string, 40       ; prompt user for 2nd value
    atod        string                    ; convert user input to numeric (eax)
    sub         ebx, eax                  ; subtract 2nd value from 1st value, 
                                          ; as difference

    dtoa        difference, ebx           ; convert difference to ASCII, store 
                                          ; in "difference"
    output      result, difference        ; display to stdout

    sub         eax, eax                  ; init return code to zero
    ret                                   ; return to calling code

_MainProc ENDP
END