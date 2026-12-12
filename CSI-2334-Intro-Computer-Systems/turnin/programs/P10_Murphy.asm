; Author:                     Owen Murphy
; Assignment Title:           P10, "Min and Max"
; Assignment Description:     P10_Murphy.asm - this program prompts user for 
;                             10 values, stores them in array. It then
;                             traverses the array finding min and max and
;                             displays results to stdout
; Due Date:                   06-20-2020
; Date Created:               06-18-2020
; Date Last Modified:         06-19-2020
;

.586
.MODEL FLAT

INCLUDE io.h

.STACK 4096

.DATA
p1      BYTE    "Enter value:", 0
result  BYTE    "Min and Max values", 0
string  BYTE    40 DUP (?)
data    DWORD   10 DUP (?)
msg     BYTE    "The min is: "
min     BYTE    11 DUP (?), 0dh, 0ah
msg1    BYTE    "The max is: "
max     BYTE    11 DUP (?), 0

.CODE
_MainProc PROC

    mov     ecx, 10         ; init CD ctr to 10
    lea     ebx, data       ; est ptr to beg of array
TOP: 
    input   p1, string, 40  ; prompt user for value
    atod    string          ; convert user input to numeric (eax)
    mov     [ebx], eax      ; store the value in the array
    add     ebx, 4          ; move to next position in array
    loop    TOP             ; CD ctr != 0 ? If so, jump back up and prompt user
                            ;   again, else continue to next line of execution

    mov     ecx, 9          ; init CD ctr to 9 bc first val is min and max val
    lea     ebx, data       ; est ptr to beg of array
    mov     eax, [ebx]      ; init min to first value in array (eax)
    mov     edx, [ebx]      ; init max to first value in array  (edx)

BEG_LOOP:
    add     ebx, 4          ; mov to next dword length number in array
    cmp     [ebx], eax      ; val >= min ?
    jge     MAX_CMP         ; if so, skip to max cmp
    mov     eax, [ebx]      ; else, set min to val in array

MAX_CMP:
    cmp     [ebx], edx      ; val <= max ?
    jle     CHECK           ; if so, skip to check CD ctr
    mov     edx, [ebx]      ; else, set max to val in array

CHECK:
    loop    BEG_LOOP

    dtoa    min, eax        ; convert min to ASCII, store in memory
    dtoa    max, edx        ; convert max to ASCII, store in memory
    output  result, msg     ; display min and max to stdout

    sub     eax, eax        ; init return code to 0
    ret                     ; return to calling code

_MainProc ENDP
END