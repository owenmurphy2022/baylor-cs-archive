; Author:                     Owen Murphy
; Assignment Title:           ECP1, "Add and Subtract"
; Assignment Description:     ECP1_Murphy.asm - This program promppts the
;                             user for 2 values, calculates the sum and
;                             diffrence, and displays the results to the user
; Due Date:                   06-09-2020
; Date Created:               06-09-2020
; Date Last Modified:         06-09-2020
;

.586
.MODEL FLAT

INCLUDE io.h

.STACK 4096

.DATA
prompt1   BYTE    "Enter first numer: ", 0
prompt2   BYTE    "Enter second number: ", 0
string    BYTE    40 DUP (?)
result    BYTE    "The sum and differnce are...", 0
result1   BYTE    "Sum:          "
sum       BYTE    11 DUP (?) 
result2   BYTE    0ah, 0dh, "Difference: "
diff      BYTE    11 DUP (?), 0

.CODE
_MainProc PROC
    input   prompt1, string, 40     ; prompt user for 1st value
    atod    string                  ; convert user input to numeric (eax)
    mov     ebx, eax                ; store 1st value in scratch 1
    
    input   prompt2, string, 40     ; prompt user for 2nd value
    atod    string                  ; convert user input to numeric (eax)
    mov     edx, eax                ; store 2nd value in scratch 2

    add     edx, ebx                ; add 1st value to 2nd value, as sum
    dtoa    sum, edx                ; convert sum to ASCII, store in "sum"

    mov     edx, ebx                ; store 1st value in scratch 2 
    sub     edx, eax                ; subtract 2nd value from 1st value
    dtoa    diff, edx               ; convert difference to ASCII,
                                    ; store in "diff"

    output  result, result1         ; display sum and diff to stdout

    sub     eax, eax                ; init return code to zero
    ret                             ; return to calling code

_MainProc ENDP
END
