/*
File: ECP2_Murphy.cpp
Author: Owen Murphy
Assignment Title: ECP2, "Palindrome"
Assignment Description: ECP2_Murphy.cpp - This program prompts user for string
  and evaluates whether the string is a palindrome. Displays the finding to 
  the screen
Due Date: 06-20-2020
Date Created: 06-20-2020
Date Last Modified: 06-20-2020
*/

/*
Data Abstraction:
  Global variables as instrcuted by program specifications
  MAX stores max input length
  buffer store the string with null terminated
  sSize store the len of input string
  isPalindorm is set if string is a palindrom, o.w. cleared
Input:
  Prompt the user for the input string up to 99 characters.
  read in the string by calling cin.get()
Process:
  Call .strlen to find the length of string
  call asm function to evaluate whether string is palindrome
    It sets 2 ptr's one at end and 1 at beg of string. Then comparies
    left cahr with right char, and continues. Only sets palindrom to false
    if the 2 current characters are not equal. Returns from asm function
Output:
  Prompt the using user
  Print to stdout the result if palindrome or not
Assumptions:
  It is assumed the user enters svalid input
  It is assumed that the string contains all lowercase chars.
*/


#include <iostream>   // cout, cin, .get()

const int MAX = 100;      // max value of input
char buffer[MAX];         // stores input string
short sSize;              // store leng of input string
bool isPalindrome = 1;    // indicates whether palindrome or not

void __declspec(naked) asmPal()
{
  __asm
  {
        mov     ax, sSize       // store len of array in scratch, as len
        mov     ecx, eax        // 2nd scratch for length, as endArray
        dec     cx              // decrement endArray, now at len - 1
        cwd                     // prepare len to be divided by 2
        mov     bx, 2           // prepare the divisor 2
        div     bx              // divide length by 2
        lea     edx, buffer     // est ptr1 to array, points to begArray
        mov     ebx, edx        // est ptr2 to array, it will point to endArray
        add     ebx, ecx        // ptr2 now points to endArray
        mov     cx, ax          // init CD ctr to quot, this is # of cmp
    
    START:
        mov     al, [ebx]       // move beg char to scratch
        cmp     al, [edx]       // begChar == endChar ?
        je      NEXT_STEP 
        mov     isPalindrome, 0 // set to false
        mov     ecx, 1          // set CD ctr to 1 to exit loop
    NEXT_STEP:
        inc     edx             // move to subsequent char
        dec     ebx             // move to preceding char
        loop    START           // CD ctr != 0 ?, If so, jump to top to cmp
                                //  next chars, else, continue w/ next line 

        sub     eax, eax        // init return code to 0
        ret                     // return to calling code
  }
}


int main()
{
  std::cout << "This program will determine whether the string passed in is "
    << "a palindrome\n";

  std::cout << "Please enter a string: ";
  std::cin.get(buffer, 99);

  /* Calculate the string length */
  sSize = strlen(buffer);

  /* Call asm function to evaluate string */
  asmPal();


  /* Output whether the string is a palindrom or not */
  if (isPalindrome) {
    std::cout << "The string is a palindrome\n";
  }
  else {
    std::cout << "The string is NOT a palindrome\n";
  }

  return 0;
}