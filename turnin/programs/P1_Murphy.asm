; Author                    Owen Murphy
; Assignment Title:         First In-Class Code Dev
; Assignment Description:   P1_Murphy.asm - first piece of code developed 
;                           to walk through instructions, directives, and 
;                           macros, and to play with the debugger
;                           The program requests to values from the user
;                           and outputs the sum to the user
; Due Date:                 06-08-2020
; Date Created:             06-06-2020
; Date Last Modified:       06-07-2020
;

.586
.MODEL FLAT

INCLUDE io.h

.STACK 4096

.DATA
prompt1 BYTE    "Enter first number: ", 0
prompt2 BYTE    "Enter second number: ", 0
string  BYTE    40 DUP (?)
result  BYTE    "The sum is: ", 0
sum     BYTE    11 DUP (?), 0

.CODE
_MainProc PROC
    input   prompt1, string, 40     ; prompt user for 1st value
    atod    string                  ; convert user input to numveric (eax)
    mov     ebx, eax                ; store 1st value to scractch (ebx)

    input   prompt2, string, 40     ; prompt user for 2nd value
    atod    string                  ; convert user input to numberic value (eax)
    add     eax, ebx                ; add 1st value to 2nd value, as sum

    dtoa    sum, eax                ; convert sum to ASCII, store in "sum"
    output  result, sum             ; display results to stdout

    sub     eax, eax                ; init return code to zero
    ret                             ; return to calling code

_MainProc ENDP
END