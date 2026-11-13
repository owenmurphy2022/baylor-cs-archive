; Author:                   Owen Murphy
; Assignment Title:         P2, "Add Three Values" - This assmbly program
;                           prompts the user for 3 values, calculates the
;                           sum of the 3 values and displays the result
; Due Date:                 06/08/2020
; Date Created:             06/07/2020
; Date Last Modified:       06/07/2020
;

.586
.MODEL FLAT

INCLUDE io.h

.STACK 4096

.DATA
prompt1 BYTE      "Enter first number: ", 0
prompt2 BYTE      "Enter second number: ", 0
prompt3 BYTE      "Enter third number: ", 0
string  BYTE      40 DUP (?)
result  BYTE      "The sum is : ", 0
sum     BYTE      11 DUP (?), 0

.CODE
_MainProc PROC
    input   prompt1, string, 40     ; prompt user for 1st value
    atod    string                  ; convert user input to numeric (eax)
    mov     ebx, eax                ; store 1st value to scratch (ebx)

    input   prompt2, string, 40     ; prompt user for 2nd value
    atod    string                  ; convert user input to numeric (eax)
    add     eax, ebx                ; add 1st value to 2nd value, as sum
    mov     ebx, eax                ; store sum of 1st and 2nd value 
                                    ; to scratch (ebx)

    input   prompt3, string, 40     ; prompt user for 3rd value
    atod    string                  ; convert user input to numeric (eax)
    add     eax, ebx                ; add 1st and 2nd value to 3rd value
                                    ; as sum

    dtoa    sum, eax                ; convert sum to ASCII, store in "sum"
    output  result, sum             ; display results to stdout

    sub     eax, eax                ; init return code to zero
    ret                             ; return to calling code

_MainProc ENDP
END