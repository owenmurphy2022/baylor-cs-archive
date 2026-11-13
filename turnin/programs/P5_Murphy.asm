; Author:                   Owen Murphy
; Assignment Title:         P5, "Corn Hole Perimeter"
; Assignment Description:   P5_Murphy.asm - this program prompts the user for
;                           the length and the width of their custom Corn Hole
;                           Board, calculates the perimeter, and displays the 
;                           result to the user
; Due Date:                 06-11-2020
; Date Created:             06-10-2020
; Date Last Modified:       06-11-2020
;


.586
.MODEL FLAT

INCLUDE io.h

.STACK 4096

.DATA
prompt1 BYTE "Enter width of Corn Hole Board:", 0
prompt2 BYTE "Enter length of Corn Hole Board:", 0
string  BYTE  40 DUP (?)
result  BYTE  "The perimeter of Corn Hole Board is:", 0
perim   BYTE  11 DUP (?), 0


.CODE
_MainProc PROC

    input     prompt1, string, 40   ; prompt user for width
    atod      string                ; convert user input to numeric (eax)
    mov       ebx, eax              ; store width in scratch (ebx)

    input     prompt2, string, 40   ; propmt user for length
    atod      string                ; convert user input to numeric (eax)

    add       eax, ebx              ; add with to the length, as the sum
    add       eax, eax              ; double the sum, as perim

    dtoa      perim, eax            ; convert perim to ASCII, store in "perim"
    output    result, perim         ; display result to stdout

    sub       eax, eax              ; init return code to zero
    ret                             ; return to calling code

_MainProc ENDP
END