; Author:                   Owen Murphy
; Assignment Title:         P6, "Surface Area"
; Assignment Description:   P6_Murphy.asm - This program prompts the user for
;                           the length, width, and the height of a rectangular
;                           prism, calculates the the surface area 
;                           2 ( h ( l + w ) + l * w ) and displays the result
;                           to the user
; Due Date:                 06-12-2020
; Date Created:             06-12-2020
; Date Last Modified:       06-12-2020
;

.586
.MODEL FLAT

INCLUDE io.h

.DATA
prompt1   BYTE  "Enter the length:", 0
prompt2   BYTE  "Enter the width:", 0
prompt3   BYTE  "Enter the height:", 0
string    BYTE  40 DUP (?)
result    BYTE  "The surface area of prism is:", 0
sum       BYTE  11 DUP (?), 0

.CODE
_MainProc PROC

    input   prompt1, string, 40     ; prompt user for length
    atod    string                  ; convert user input to numeric (eax)
    mov     ebx, eax                ; store length in scratch (ebx)

    input   prompt2, string, 40     ; prompt user for width
    atod    string                  ; convert user input to numeric (eax)
    mov     ecx, eax                ; store width in scratch (ecx)

    add     ecx, ebx                ; add length to width, as sum (l + w)
    imul    ebx, eax                ; mult length by the width, as product(lw)

    input   prompt3, string, 40     ; prompt user for height
    atod    string                  ; convert user input to numeric (eax)

    mul     ecx                     ; mult height by sum, as sum h(l + w)
    add     eax, ebx                ; add product to sum, as result
    add     eax, eax                ; double the result

    dtoa    sum, eax                ; convert sum to ASCII, store in "sum"
    output  result, sum             ; display result to stdout

    sub     eax, eax                ; init return code to zero
    ret                             ; return to calling code

_MainProc ENDP
END