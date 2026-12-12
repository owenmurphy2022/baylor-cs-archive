/*
 Filename: P17_Murphy.cpp
 Author: Owen Murphy
 Assignment Title: P17, "Cube Root"
 Assignment Description: with a number x, from the user input, the program
    calls an AL function that approximates the cube root of the number x and
    stores the result in a root to dipaly to the user
 Due Date: 07-04-2020
 Date Created: 07-01-2020
 Date Last Modified: 07-04-2020
 */

 /*
  Data Abstraction:
     x stores the value of input to be cube rooted
     smallValue if value for comparison according to design
     root store the result of cube root
  Input:
     prompt ser for value x to be evaluated
  Process:
     Call AL func to evaluate cube root of x. AL func implements the design
         according to specs of assignment and stores result in root for later
         display
  Output:
     displays the result of the cube root of x
  Assumptions:
     It is assumed the user inputs valid input
     It is assumed the user wants only the cube root of x
  */

#include <iostream> // cin, cout

void __declspec(naked) asmCubeRoot(float, float, float&)
{
  __asm
  {
      push    ebp                 // save base ptr
      mov     ebp, esp            // est stack frame
      push    ebx                 // save reg
      pushfd                      // save flags
      finit                       // init FPU unit for float point process

      fld1                        // init root to 1.0
      push    3                   // set 3 ready be didided in FPU

    REPEAT:
      fld     ST(0)               // oldRoot := root
      fld     ST(0)               // make a scratch for operations
      fadd    ST(1), ST           // 2 * root
      fmul    ST, ST(0)           // root^2
      fdivr   DWORD PTR[ebp+8]    // x / root^2
      fadd                        // ( 2 * r + ( x / r ^ 2 ))
      fidiv   DWORD PTR[esp]      // ( 2 * r + ( x / r ^ 2 )) / 3.0

      fxch                        // xchg oldRoot with root
      fsub    ST, ST(1)           // root - oldRoot
      fabs                        // |root - oldRoot|
      fcomp   DWORD PTR[ebp+12]   // |root - oldRoot| < smallValue ?
      fstsw   ax                  // copy condition code bits to AX
      sahf                        // shift condition code bits to flags
      jnb     REPEAT              // yes, calculate again, else continue

      mov     ebx, [ebp+16]       // est ptr to root
      fstp    DWORD PTR[ebx]      // store root in memory for later display


      add     esp,4               // deallocate L.V.
      popfd                       // restore flags
      pop     ebx                 // restore reg
      pop     ebp                 // restore base ptr

      ret                         // return to calling code
  }
}

int main() {

  // Data Abstraction
  float x;                        // stores valud by input to be cube rooted
  float smallValue = 0.000001;    // user for comparison in AL function
  float root;                     // stores val calc from AL func

  // User Input
  /* prompt user for value */
  std::cout << "Enter a number to be cube rooted: ";
  std::cin >> x;

  // Data Processing & Output

  /* Call AL func to calc cube root of x */
  asmCubeRoot(x, smallValue, root);

  /* Display the cube root of x */
  std::cout << "The cube roote of " << x << " is: " << root << std::endl;

  return 0;
}