/*
Filename: ECP4_Murphy.cpp
 Author: Owen Murphy
 Assignment Title: ECP4, "Recursion"
 Assignment Description: given a positive integer n, it this programs call the
    AL func to calc the fib(n) and returns the value.
 Due Date: 07-06-2020
 Date Created: 07-02-2020
 Date Last Modified: 07-06-2020

 The reason we do not want design a fib sequence program with two calls is 
 simple. The alg is design such that it makes two calls to n-1 and n-2.
 When we make a tree of how this calling structure looks, we can see that
 the alg is computing  fib(i), 1 <= i <= n - 1 more than one time. Thus
 duplicating computation that have already been computed. An example
 of what the tree structure looks like for fib(5) is:
                            fib(5)
                           /      \
                     fib(4)        fib(3)
                    /      \      /      \
               fib(3)    fib(2) fib(2)   fib(1)
              /     \
          fib(2)   fib(1)
 
 As we can see, the fib(2) is calculated 3x !* Very unecessary as we have
 already computed it the first time. This amounts to a runtime of 
 O(2^n). Which is NOT desireable in any algorithm performance. In addition,
 as intuition serves to lead, one would think that calculating fib of a large 
 n would be long. Their intution would be correct. Computation for fib of a 
 large n takes a very long time in if most likely will not compute the value
 in time for sometime to keep their patience waiting for it to finish.
 Thus, we do not want to design a fib sequence program with two calls.
 */

 /*
  Data Abstraction:
     n stores the value to calc fib(n)
     fibN stores fib(n) calc from AL func
  Input:
     prompt user for pos int n, if n non-positive, continue prompt until n is a
         pos integer
  Process:
     Call Al func to calculate fib(n). AL func recursively calls itself to calc
         the fib(n) dynamically. Calc fib(n) from n = 1 to n = n ( i.e. bottom
         up ). Stores each subsequent calculate fib number on the stack and uses
         stores val to calc next fib. Repeats until fib(n) is calculated.
  Output:
     display the fib(n) to the user
  Assumptions:
     It is assumed the user inputs valid input
     It is assuemd the user only wants to calc fib(n) and nothing else.
  */

#include <iostream> // cin, cout


int __declspec(naked) asmFib(int, short, short)
{
  __asm
  {
      push    ebp                 // save base ptr
      mov     ebp, esp            // est stack frame
      push    ecx                 // save reg

      mov     ecx, [ebp+8]        // store n in scratch
      cmp     ecx, 2              // n <= 2 ?
      jbe     END_FIB             // if so, we are done, else cont w/ calling

      push    DWORD PTR[ebp+12]    // save most recent fib(n)
      push    DWORD PTR[ebp+12]    // duplicate, this will be next fib computed
      mov     eax, [ebp+16]       // store val befor curVal in scratch
      add     [esp], eax          // add val to curVal as nextFib
      dec     ecx                 // compute n - 1
      push    ecx                 // param n - 1 on stack
      call    asmFib              // recursive call
      mov     [ebp+12], eax       // store value back on stack
      add     esp, 12             // deallocate L.V.

  END_FIB:
      mov     eax, [ebp+12]       // store fib(n) in scratch
      pop     ecx                 // restore reg
      pop     ebp                 // restore base ptr
      ret                         // return to calling code
  }
}

int main() {

  // Data Abstraction
  int n;                          // stores value of n for compute fib(n)
  int fibN;                       // stores the fib(n)

  // User Input

  /* prompt user for n value */
  std::cout << "This program prompts the user for a positive integer n and"
    << " calcuates the fib(n) calling AL. This AL is a dynamic"
    << " recursive solution to calc fib(n). Dynamic allows the"
    << " runtime of what normally is the recurrence equation of"
    << " O(2^n) to be now O(n) where the space complexity is from"
    << " O(1) to O(n).\n\n";
  do {
    std::cout << "Enter positive integer n: ";
    std::cin >> n;

    /* if n is not positive, display error messgae */
    if (n < 1) {
      std::cout << "\nError, inr not within range\n";
    }
  } while (n < 1);

  // Data Processing & Output
  fibN = asmFib(n, 1, 1);

  /* display results */
  std::cout << "The fib(" << n << ") = " << fibN << std::endl;

  return 0;
}