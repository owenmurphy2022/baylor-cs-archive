/*
fileName: P12_Murphy.cpp
Author: Owen Murphy
Assignment Title: P12, "Relocate One Value"
Assignment Description: This program will prompt the user for 10 16-bit values
  as well as an integer n representing the location of the value in array to be
  move on top. It will then move the swap the first element with the nth
  element and displays the array to the user.
Due Date: 06-25-2020
Date Created: 06-25-2020
Date Last Modified: 06-25-2020
*/

/*
Data Abstraction:
  MAX stores the capcity of the array, i.e., 10 16-bit values
  listArray store the 10 16-bit values
  n store the nth index of the array wher 1 <= n <= 10
Input:
  Prompt user for 10 16-bit values
  prompt user for value n within 1 and 10 inclusive
Process:
  Call AL func. This will calculate offset, and swap first value with the
    value at offset.
Output:
  display the array before the swap occurred and after the swap
Assumptions:
  It is assumed the user enters valid input
  It is assumed the user inputs no more than a 16-bit value length integer
  It is assumed the user wants only the first and nth value in array swapped
*/

#include <iostream>   // cin, cout
const int MAX = 10;   // capcity of array of 16-bit values

void __declspec(naked) asmRelocateOneValue(short[], short)
{
  __asm
  {
  START:
      push  ebp           // presever conents of base ptr
      mov   ebp, esp      // establish stack frame
      push  ebx           // store register
      push  eax           // store register
      push  ecx           // store register
      pushfd              // store flags

      mov   ebx,[ebp+8]   // init ptr to first value in array
      movzx ecx,[ebp+12]  // retrieve value of n from stack

      imul  cx, 2         // init offset, as offset
      dec   cx            // process of calculating offset
      dec   cx            // official offset initialized

      mov   ax, [ebx]     // mov first value to scratch
      xchg  ax,[ebx+ecx]  // put first value in nth pos, w/ n val in scratch
      mov   [ebx], ax     // put nth val in first pos

  DONE :
      popfd               // restore flags
      pop   ecx           // restore register
      pop   eax           // restore register
      pop   ebx           // restore register
      mov   esp, ebp      // restore the stack frame to original 
      pop   ebp           // restore contnents of base ptr

      ret                 // return to calling code
  }
}

int main() {

  // Data Abstraction
  short listArray[MAX];     // Array holds values of user inpput
  short n;                  // inidcates the index of value to be moved

  // User Input
  std::cout << "This program takes 10 16-bit values, and int n, swapping"
    << "nth value of array with the top value ( i.e. the base )\n";
  std::cout << "Enter 10 16-bit values\n";

  /* Prompt user for 10 16-bit value */
  for (int i = 0; i < MAX; i++) {
    std::cout << "\nEnter value " << i + 1 << ": ";
    std::cin >> listArray[i];
  }

  /* this post-test loop validates that user input value 1 <= n <= 10
     if not within range, it continues to ask until valid range */
  do {
    std::cout << "Enter value from 1-10\n";
    std::cin >> n;

    /* If the value is not in range we output error message */
    if (n > 10 || n < 1) {
      std::cout << "Error value not within range\n";
    }
  } while (n > 10 || n < 1);

  // Data Processing & Output

  std::cout << "\nThe contents of the array before swap are:\n";

  /* Display the array before the swap occurred */
  for (int i = 0; i < MAX; i++) {
    std::cout << listArray[i] << " ";
  }
  std::cout << std::endl;
  asmRelocateOneValue(listArray, n);    // Call AL func

  std::cout << "\nContnents of array after are:\n";

  /* Display the results of the swap */
  for (int i = 0; i < MAX; i++) {
    std::cout << listArray[i] << " ";
  }
  std::cout << std::endl;

  return 0;
}