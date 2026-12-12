/*
FileName: P11_Murphy.cpp
Author: Owen Murphy
Assignment Title: P11, "Sort Three"
Assignment Description: The program prompts hte user for three input values, 
  makes a call and AL function that sorts the values in ascending order 
  then displays the values to user in ascending order
Due Date: 06-23-2020
Date Created: 06-23-2020
Date Last Modified: 06-23-2020
*/

/*
Data Abstraction:
  integers a, b, c will hold the initial input 3 values from the user, 
    then after AL function is called the values will be a < b < c.
User Input:
  Prompt the user for three integer values and read them into 3 variables 
    named a,b,c, respectively
Processing:
  Call AL function that sorts the 3 values by comaring each value to each 
    other and then restore the values on the stack frame
Output:
  Output the 3 values in ascending order to the user
Assumptions:
  It is assumed that the user enters valid integer values
  It is assumed that the user only wants the values in ascending order
*/

#include <iostream>   // cout, cin

void __declspec(naked) asmSortThree(int&, int&, int&)
{
  __asm
  {
    push    ebp           // preserve the base ptr contents
    mov     ebp, esp      // create base ptr as fixed reference point of stack

    mov     ebx, [ebp+8]  // est ptr to a
    mov     ecx, [ebp+12] // est ptr to b
    mov     edx, [ebp+16] // est ptr to c

    mov     eax, [ebx]    // mov value of a into scratch
    cmp     eax, [ecx]    // a < b ? 
    jl      CMP_A_C       // if so, skip and cmp a & c
    xchg    eax, [ecx]    // else, swap a and b

  CMP_A_C:
    cmp     eax, [edx]    // a < c ?
    jl      CMP_B_C       // if so, skip and cmp b & c
    xchg    eax, [edx]    // esle, swap a and c

  CMP_B_C:
    mov     [ebx], eax    // a is lowest so store back in stack
    mov     eax, [ecx]    // mov value of b into scratch
    cmp     eax, [edx]    // b < c ?
    jl      DONE_RET      // If so, skip next instruction
    xchg    eax, [edx]    // else, swap b & c
  
  DONE_RET:
    mov     [ecx], eax    // b is in middle, mov to scratch

    mov     esp, ebp      // init stack ptr back to fixed reference
    pop     ebp           // restore base ptr 
    
    ret                   // return back to calling code
  }
}

int main()
{

  // Data Abstrction
  int a, b, c;            // 3 32-bit values to be sorted in ascending order

  // User Input

  /* Prompting user for the 3 values */
  std::cout << "Enter 3 integer values: ";
  std::cin >> a >> b >> c;
  std::cout << std::endl;


  // Data Processing

  std::cout << "Values before sorting are: " << a << ' ' << b << ' ' << c;

  /* Calling AL function to sort the numbers */
  asmSortThree(a, b, c);


  // Output

  /* Display the results to the user */
  std::cout << "\n\nThre three values in ascending order are: ";
  std::cout << a << " <= " << b << " <= " << c << std::endl;

  return 0;
}