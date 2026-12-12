/*
Filename: P16_Murphy.cpp
Author: Owen Murphy
Assignment Title: P16, "Harmonic and Geometric Means"
Assignment Description: Program calcualtes the harmonic and the geometric
  mean of two numbers input by user. displays the results
Due Date: 07-02-2020
Date Created: 06-30-2020
Date Last Modified: 07-02-2020
*/

/*
Data Abstraction:
  x stores float value from input
  y stores float value from input
  hMean stores the harmonic mean calculated from AL function
  gMean stores the geometric mean calculated from AL function
Input:
  propmt user for values x and y, continue prompt until x and y are positive
  inputs
Process:
  Call AL function to calculate gMean and hMean. The AL fucntion computer
  the two mean using the formulas presenting and the FPU  unit and
  its register
Output:
  displays the geo and harmonic mean to the user
Assumptions:
  It is assumed the user inputs valid input
  it is assumed the user only wants to find the gMean and the hMean
*/

#include <iostream>   // cout, cin

/* NOTE: This function does not make user of register nor does it make use of
         flags, thus, we do not need to save flags nor registers */
float __declspec(naked) asmHarmonicMean(float, float)
{
  __asm
  {
  START:
      push  ebp                 // save base ptr
      mov   ebp, esp            // est stack frame
      finit                     // initialize FPU for processing

      fld   DWORD PTR[ebp+8]    // load x onto ST
      fadd  DWORD PTR[ebp+12]   // add y to x, as x+y
      fld   DWORD PTR[ebp+12]   // load y onto ST
      fmul  DWORD PTR[ebp+8]    // mult y by x, as xy
      fadd  ST, ST(0)           // compute 2xy
      fdivr                     // comptue (2xy)/(x+y), as harmonicMean

      pop   ebp                 // restore base ptr
      ret                       // return to calling code
  }
}

/* NOTE: This function does not make user of register nor does it make use of
         flags, thus, we do not need to save flags nor registers */
float __declspec(naked) asmGeometricMean(float, float)
{
  __asm
  {
  START:
      push  ebp                 // save base ptr
      mov   ebp, esp            // est stack frame
      finit                     // initialize FPU for processing

      fld   DWORD PTR[ebp+8]   // load x onto ST
      fmul  DWORD PTR[ebp+12]   // compute, x*y, as xy
      fsqrt                     // take sqrt of ST, as sqrt{xy}

      pop   ebp                 // restore base ptr
      ret                       // return to calling code
  }
}

int main() {
  // Data Abstraction
  float x;                    // stores x value input by user
  float y;                    // stores y value input by user
  float hMean;                // stores harmonic mean calc from AL
  float gMean;                // stores geometric mean calc from AL
  
  // User Input

  /* Need to validate user input for positive inputs x and y because the two 
     means do NOT take non-positive inputs */
  do {
    std::cout << "Enter positive x and y values: ";
    std::cin >> x >> y;
  
    if (x <= 0 || y <= 0) {
      std::cout << "Error, only postivie inputs for x and y\n";
    }
  } while (x <= 0 || y <= 0);

  // Data & Processing & Output
  
  /* call AL function to calculate the harmonic mean */
  hMean = asmHarmonicMean(x, y);

  /* Call AL function to calcluate the geometric mean */
  gMean = asmGeometricMean(x, y);


  /* Display the results */
  std::cout << "For values x = " << x << " and y = " << y;
  std::cout << "\nThe Harrmonic mean is: " << hMean;
  std::cout << "\nThe geometric mean is: " << gMean;

  return 0;
}