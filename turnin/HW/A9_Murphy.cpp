/*
 Filename: A9_Murphy.cpp
 Author: Owen Murphy
 Assignment Title: A9, "Recursion"
 Assignment Description: Taking a positive integer n, this program calculates
    minimum number of moves it takes to take all disks, and transfer them to
    another spindle following the rules of the game.
 Due Date: 07-03-2020
 Date Created: 07-01-2020
 Date Last Modified: 07-03-2020
 */

 /*
  Data Abstraction:
     a holds value 'A' spindle
     b holds value 'B' spindle
     c holds value 'C' spindle
     n holds the positive integer n input by user
     minMove holds the minimum number of moves from the hanoi of towers puzzle
  Input:
     prompt user for positive integer n, repeat this until n is positive integer
     n > 0
  Process:
     Call AL function. The function recursively calls itself to stack disks
     on the spindles of A,B,C ensuring that the order of sizes of disks decreases
     as you go down the spindle. It keeps track of the number of timees it movs a
     disk and returns that value
  Output:
     display the minimum number of moves calculated from the Hanoi of towers
     AL function
  Assumptions:
     It is assumed the user inputs a valid input, i.e. that it is an integer
     It is assumed the user only wants the minimum number of moves calculated
         of the Tower of Hanoi aglorithm.
  */

#include<iostream>

void __declspec(naked) asmTofH(int&, int, char, char, char)
{
  __asm
  {
      push    ebp                 // save base ptr
      mov     ebp, esp            // est stack frame
      push    ebx                 // save reg

      cmp     DWORD PTR[ebp+12], 1// n != 1 ?
      jne     elseMore            // skip if n > 1
      mov     eax, [ebp+8]        // est ptr to minMoves
      inc     DWORD PTR[eax]      // minMoves++
      jmp     DONE                // skip for n = 1

  elseMore :
      mov     ebx, [ebp+12]       // store n in scratch
      dec     ebx                 // sub 1 from n, as n - 1
      push    DWORD PTR[ebp+20]   // old dest is our new spare
      push    DWORD PTR[ebp+24]   // old spare is new dest
      push    DWORD PTR[ebp+16]   // src is unchanged
      push    ebx                 // n - 1 on stack
      push    DWORD PTR[ebp+8]    // push address of minMoves 
      call    asmTofH             // asmTofH(n-1,src,spare,dest)
      add     esp, 20             // deallocate variables from stack

      push    DWORD PTR[ebp+24]   // spare remains unchanged
      push    DWORD PTR[ebp+20]   // dest is unchanged
      push    DWORD PTR[ebp+16]   // src is unchanged
      push    1                   // push 1, as 1 disk to move
      push    DWORD PTR[ebp+8]    // push address of minMoves 
      call    asmTofH             // asmTofH(1,src,dest,spare)
      add     esp, 20             // deallocate variables from stack

      push    DWORD PTR[ebp+16]   // original src is our spare now
      push    DWORD PTR[ebp+20]   // orginial dest
      push    DWORD PTR[ebp+24]   // src is our original spare now
      push    ebx                 // push n - 1, onto stack
      push    DWORD PTR[ebp+8]    // push address of minMoves 
      call    asmTofH             // asmTofH(n-1,spre,dest,src)
      add     esp, 20             // deallocate variables from stack

  DONE:
      pop     ebx                 // restore reg
      pop     ebp                 // restore base ptr
      ret                         // return to callind point
  }
}

int main() {

  // Data Abstraction
  char a = 'A', b = 'B', c = 'C'; // vairables for spindles A,B, and C
  int n;                          // pos int n from user input
  int minMoves = 0;               // stores minNum moves calc from AL func

  // User Input
  /* validation loop for input */
  do {

    /* prompt user for pos int n */
    std::cout << "Enter positive integer n, n > 0: ";
    std::cin >> n;

    /* diplay error, if number is not postive*/
    if (n < 1) {
      std::cout << "Error, integer was not positive\n";
    }
  } while (n < 1);

  // Data Processing & Output

  /* call AL function to determine # moves to move disks from A to B using C
     as spare spindle */
  asmTofH(minMoves, n, a, b, c);

  std::cout << "Minimum number of moves is: " << minMoves << std::endl;

  return 0;
}