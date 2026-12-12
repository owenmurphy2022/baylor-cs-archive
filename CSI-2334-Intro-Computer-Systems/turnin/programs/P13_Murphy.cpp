/*
Filename: P13_Murphy.cpp
Author: Owen Murphy
Assignment Title: P13, "Switch Case"
Assignment Description: This program prompts user for a string then it calls
  asm function to convert all alpha characters, lower to upper, and upper to
  lower. Then it displays the results the to user
Due Date: 06-25-2020
Date Created: 06-25-2020
Date Last Modified: 06-25-2020
*/

/*
Data Abstraction:
  greeting hold the string the user inputs
Input:
  Prompt user for the string
Process:
  Call AL function. AL traverses array of characters
    converting lower case to upper case and upper case to lower case
  Returns back to calling main ( i.e. main() )
Output:
  Print the string after processed by AL
Assumptions:
  It is assumed the user inputs valid input
  It is assumed the user only wants the switch of all the alpha char
*/

#include <iostream>     // cout, cin, .getline(), operator<<

void __declspec(naked) asmConvertAlphaChar(char[])
{
  __asm
  {
  START:
      push    ebp           // preserve contents of base ptr 
      mov     ebp, esp      // estblish stack frame, now have a fixed referce
      push    ebx           // save register
      push    eax           // save register
      pushfd                // save flags

      mov     ebx, [ebp + 8]  // init pttr to c-string

  TOP:
      mov     al, [ebx]     // move cur char to scratch
      cmp     al, '\0'      // char == '\0' ?
      je      DONE          // if so, we are done
      cmp     al, 'a'       // else, proceeed char < 'a' ?, comp w/ 'z'
      jb      NEXT_CMP      // else, skip to compare with upper case
      cmp     al, 'z'       // char > 'a' ?
      ja      NEXT_CMP      // yes, skip to compare w/ upper case, else next
      and     BYTE PTR[ebx], 0DFh // convert char to upper
      jmp     ITER_AGN      // jmp to move to next point in array

  NEXT_CMP:
      cmp   al, 'A'         // char < 'A' ?
      jb    ITER_AGN        // if so, skip to move to next in array
      cmp   al, 'Z'         // else, char > 'Z' ?
      ja    ITER_AGN        // if so, skip, else cont w/ next line
      or    BYTE PTR[ebx], 20h // convert char to lower

  ITER_AGN:
      inc   ebx             // move to next point in array
      jmp   TOP             // conintue checking
  DONE:
      popfd                 // restore flags
      pop   eax             // restor register
      pop   ebx             // restor regsiter
      mov   esp, ebp        // push stack ptr back 
      pop   ebp             // restore base ptr contents

      ret                   // return to calling code
  }
}

int main() {

  // Data Abstraction
  char greeting[80];      // store the input c-string 

  // User Input
  /* Prompting user for the c-string */
  std::cout << "This program will convert upper to lower and lower to uper case\n";
  std::cout << "Enter string < 80 characters\n";
  std::cin.getline(greeting, 80);

  // Data Processing & Output
  asmConvertAlphaChar(greeting);      // call AL function

  /* Print the result string to the user  */
  std::cout << "The string AFTER is:\n";
  std::cout << greeting << std::endl;

  return 0;
}