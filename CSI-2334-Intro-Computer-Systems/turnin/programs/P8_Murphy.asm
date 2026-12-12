; Author:                   Owen Murphy
; Assignment Title:         P8, "Calculate an Average"
; Assignment Description:   P8_Murphy.asm - this program continues to prompts
;                           user for postitive nonzero # of scores until one
;                           is entered. It then prompts user for each score 
;                           and calculates the average. It displays the 
;                           average to the user
; Due Date:                 06-16-2020
; Date Created:             06-15-2020
; Date Last Modified:       06-16-2020

.586
.MODEL FLAT

INCLUDE io.h

.DATA
prompt    BYTE    "Enter positive number of scores", 0
prompt1   BYTE    "Enter score:", 0
prompt2   BYTE    "Error, not a positive and nonzero value", 0
string    BYTE    30 DUP (?)
result    BYTE    "Test average is:", 0
quot      BYTE    6 DUP (?), '.'
remain    BYTE    6 DUP (?), 0

.CODE
_MainProc PROC

TOP:      input     prompt, string, 30        ; prompt user for # scores
          atow      string                    ; convert user input to numeric
          cmp       ax, 0                     ; # scores <= 0 ?
          jnle      BOTTOM                    ; score is positive, skip error
oError:   output    prompt2, prompt           ; display error
          jmp       TOP                       ; prompt the user again

BOTTOM:   sub       bx, bx                    ; init sum to zero
          mov       cx, ax                    ; init ctr to # scores
          mov       dx, ax                    ; store ctr in scratch

pScore:   input     prompt1, string, 30       ; prompt user for scores and read
          atow      string                    ; convert user input to numeric
          add       bx, ax                    ; add score to sum
          dec       cx                        ; decrememt ctr
          jnz       pScore                    ; if ctr != 0, ask again

          mov       ax, bx                    ; sum in ax
          mov       bx, dx                    ; prepare divisor to # scores
          cwd                                 ; convert 16-bit sum to 32-bit
                                              ; dividend
          div       bx                        ; calc ave (Q->ax, R -> dx)
          wtoa      quot, ax                  ; convert quot to ASCII, store
                                              ; in memory

          imul      ax, bx, 10                ; modify remainder
          cwd                                 ; prepare dividend
          div       bx                        ; prepare remainder equivalent
          wtoa      remain, ax                ; store remainder in ASCII, in
                                              ; memory

          output    result, quot              ; display result to stdout
          
          sub       eax, eax                  ; init return code to 0
          ret                                 ; return to calling code

_MainProc ENDP
END