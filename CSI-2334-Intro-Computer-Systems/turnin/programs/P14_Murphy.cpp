/*
FileName: P14_Murphy.cpp
Author: Owen Murphy
Assignment Title: P14, "Modify An Array"
Assignment Description: Program prompts user for n, size of array, n < 1000
  user populates the array. Call to AL function takes odd values, multiplies 
  odd values by 5 and divies even values by 2. Displays results to user
Due Date: 06-27-2020
Date Created: 06-26-2020
Date Last Modified: 06-27-2020
*/

/* 
Data Abstraction:
  MAX is maximum capcity of array values
  n is size of array as indicated by user n < 1000
Input:
  Prompt user for n indicating size of array, n <1000
  prompt user for n 16-bit values
Process:
  Call AL function to process, odd # * 5, even # / 2
  return to calling code
Output:
  Print the array before process and the array after the process
Assumption:
  It is assumed the user input valid values for array
  It is assumed the user inputs valid number so no OF when mult
  It is assumed the user only wants to process array as process description 
    indicates
*/

#include <iostream>

const short MAX = 1000;       // max capicity of array

void __declspec(naked) asmModifyArrayValues(short[], short)
{
  __asm
  {
  START:
      push  ebp           // preserve base ptr 
      mov   ebp, esp      // establish stack frame
      push  eax           // save register
      push  ebx           // save register
      push  ecx           // save register
      push  edx           // save register
      pushfd              // save flags

      mov   ebx,[ebp+8]   // est ptr to array
      movzx ecx,[ebp+12]  // init CD ctr to n size
      mov   dx, 5         // prepare multiplicand as 5, less object code
                          //  as opposed to inside of loop

  EVALUATE:
      mov   ax, [ebx]     // move curVal to scratch
      test  ax, 1b        // bit0 != 1 ?
      jz    DIV_INSTR     // if so, goto divde, else cont w/ mult
      imul  ax, dx        // curVal*5, result > word, user input too big
      jmp   CHECK_DONE    // skip division & mov to next point in array

  DIV_INSTR:
      sar   ax, 1         // curVal / 2, value is even, guaranteed not to
                          //  run into special case w/ div odd neg 2's comp

  CHECK_DONE:
      mov   [ebx], ax     // move curVal back in array
      inc   ebx           // moves to next point part I
      inc   ebx           // mov to next val partII, less obj code than "add"
      loop  EVALUATE      // CD ctr != 0 ? if so, do process again, else done
      

      popfd               // restore flags
      pop   edx           // restore register
      pop   ecx           // restere register
      pop   ebx           // restore register
      pop   eax           // restore register
      mov   esp, ebp      // move stack ptr back to orig point on stack
      pop   ebp           // restore base ptr

      ret                 // return to calling code
  }
}

int main() {
  // Data Abstraction
  short myArray[MAX];       // holds the values of array
  short n;                  // indicates size input by user

  // User Input
  /* Prompt user for input size of array */
  do {
    std::cout << "Enter value n for size of array 0 < n < 1000: ";
    std::cin >> n;

    if (n >= 1000 || n < 1) {
      std::cout << "\nError, value not within range\n";
    }
  } while (n >= 1000 || n < 1);

  /* Prompt user for values input in array */
  std::cout << "\nNOTE: Enter #  << largest magnitude 16 - bit value, else "
    << "overflow might occur during multiplication\n";
  for (short i = 0; i < n; i++) {
    std::cout << "Value " << i + 1 << ": ";
    std::cin >> myArray[i];
  }

  // Data Processing & Output
  /* Print values of array before */
  std::cout << "\n\nArray BEFORE:\n";
  for (short i = 0; i < n; i++) {
    std::cout << "Array[" << i + 1 << "]: " << myArray[i] << std::endl;
  }

  /* call AL function to process array */
  asmModifyArrayValues(myArray, n);

  /* print the result of the array after processed by AL function */
  std::cout << "\nArray AFTER:\n";
  for (short i = 0; i < n; i++) {
    std::cout << "Array[" << i + 1 << "]: " << myArray[i] << std::endl;
  }

  /* exit with zero indicating successful run */
  return 0;
}