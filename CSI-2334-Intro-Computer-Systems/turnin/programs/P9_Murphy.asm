;


.586
.MODEL FLAT

INCLUDE io.h

.STACK 4096

.DATA
p1      BYTE  "Enter positive integer:", 0
p2      BYTE  "Sum of Squares is:", 0
string  BYTE  40 DUP (?)
sum     DWORD 0
oSum    BYTE  11 DUP (?)

.CODE
_MainProc PROC

TOP:
    input   p1, string, 40          ; prompt user for psitive int
    atod    string                  ; convert user input to numeric, as n
    cmp     eax, 0                  ; n <= 0 ?
    jle     TOP                     ; if so, jump to top and ask again, else
                                    ;   continue to process input

    sub     ebx, ebx                ; init sum to 0
    mov     edx, eax                ; store n in scratch (edx)
    sub     ecx, ecx                ; init counter to 1 w/ 3 total bytes of obj
    inc     ecx                     ; code instead of 5 bytes with mov

BEG_LOOP:
    mov     eax, ecx                ; mov counter to scratch to mult by itself
    imul    eax, eax                ; square number and store in scratch (eax)
    add     ebx, eax                ; add squared number to sum
    dtoa    oSum, ebx               ; convert sum to ASCII and store in "oSum"
    output  p2, oSum                ; display sum to stdout
    inc     ecx                     ; goto next integer
    cmp     ecx, edx                ; counter <= n?
    jle     BEG_LOOP                ; If so jump back up and process next int
                                    ;   o.w. return to calling code

    sub     eax, eax                ; init return code to zero
    ret                             ; return to calling code

_MainProc ENDP
END