; Author:                   Owen Murphy
; Assignment Title:         P4, "Evaulate and Expression"
; Assignment Description:   P4_Murphy.asm - This progam prompts the user for
;                           x, y, and z value and evaluates the expression
;                           7(x + y) - z. It displays the result to the user
; Due Date:                 06-11-2020
; Date Created:             06-11-2020
; Date Last Modified:       06-11-2020
;

.586
.MODEL FLAT

INCLUDE io.h

.STACK 4096

.DATA
prompt1   BYTE  "Enter x value:", 0
prompt2   BYTE  "Enter y value:", 0
prompt3   BYTE  "Enter z value:", 0
string    BYTE  40 DUP (?)
result    BYTE  "The evaluated expression is:", 0
answer    BYTE  11 DUP (?), 0

.CODE
_MainProc PROC
   
    input   prompt1, string, 40     ; prompt user for x value 
    atod    string                  ; convert user input to numeric (eax)
    mov     ebx, eax                ; store x in scratch (ebx)

    input   prompt2, string, 40     ; prompt user for y value
    atod    string                  ; convert user input to numeric (eax)
    add     ebx, eax                ; add y to x

    mov     eax, ebx                ; store sum in scratch (ebx)
    add     ebx, ebx                ; double sum 2(x+y)
    add     ebx, ebx                ; quadruple sum 4(x+y)
    add     ebx, ebx                ; 8 X sum 8(x+y)
    sub     ebx, eax                ; subtract (x+y) from 8(x+y)
                                    ; resulting in 7(x+y)

    input   prompt3, string, 40     ; prompt user for y value
    atod    string                  ; convert user input to numeric (eax)
    sub     ebx, eax                ; sub z from result 7(x+y)-z

    dtoa    answer, ebx             ; convert result to ASCII, store @answer
    output  result, answer          ; display result to stdout

    sub eax, eax                    ; init return code to zero
    ret                             ; return to calling code

_MainProc ENDP
END