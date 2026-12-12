; Author:                   Owen Murphy
; Assignment Title:         P7, "Harmonic Mean"
; Assignment Description:   P7_Murphy.asm - This prorgram prompts the user for
;                           x and y values, calculates the harmonic mean
;                           ( 2 * x * y ) / ( x + y ) and displays the result
;                           to the user
; Due Date:                 06-12-2020
; Date Created:             06-12-2020
; Date Last Modified:       06-12-2020
;

.586
.MODEL FLAT

INCLUDE io.h

.STACK 4096

.DATA
prompt1   BYTE  "Enter x value:", 0
prompt2   BYTE  "Enter y value:", 0
string    BYTE  40 DUP (?)
result    BYTE  "The Harmonic Mean is:", 0
quot      BYTE  11 DUP (?), '.'
remain    BYTE  11 DUP (?), 0

.CODE
_MainProc PROC

    input   prompt1, string, 40     ; prompt user for x value
    atod    string                  ; convert user input to numeric (eax)
    mov     ebx, eax                ; store x to scratch (ebx)

    input   prompt2, string, 40     ; prompt user for y value
    atod    string                  ; convert user input to numeric (eax)
    mov     ecx, eax                ; store y to scratch (ecx)

    imul    ebx                     ; mult y by x, as dividend
    add     eax, eax                ; double dividend
    add     ecx, ebx                ; add x to y, as divisor

    cdq                             ; prepare the dividend
    idiv    ecx                     ; Quot -> eax, Remain -> edx
    dtoa    quot, eax               ; save quotient

    imul    eax, edx, 100           ; modify the remainder
    cdq                             ; prepare dividend
    idiv    ecx                     ; calc dec equiv. of remainder
    dtoa    remain, eax             ; save remainder

    output  result, quot            ; display result to stdout

    sub     eax, eax                ; init return code to zero
    ret                             ; return to calling code

_MainProc ENDP
END