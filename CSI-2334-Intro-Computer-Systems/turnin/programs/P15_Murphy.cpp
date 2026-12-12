/*
Filename: P15_Murphy.cpp
Author: Owen Murphy
Assignment Title: P15, "Temp Conversion"
Assignment Description: Programs takes in user input in degrees fahrenheit
  and calls AL function to calculate the degrees celcius. AL function
  returns the convert temp and displays to user
Due Date: 06-30-2020
Date Created: 06-29-2020
Date Last Modifieid: 06-30-2020
*/

/*
Data Abstraction:
  fahrToCelc store degF from user input, AL will store converted to tempC
Input:
  prompt user for degrees fahrenheit
Process:
  Call AL function. Func takes fahrenheit temp and converts to celcius
    using the formula (F-32)*(5/9) = C and stores in a reference prameter
    to be accessed by main
Output:
  Display the results to the user
Assumptions:
  It is assuemd the user inputs a valid fahrenheit temp
  It is assumed the user wants the temp in Celcius
*/

#include <iostream>

void __declspec(naked) asmTempConversion(float&)
{
  __asm
  {
  START:
      push  ebp               // save previous base ptr
      mov   ebp, esp          // est stack frame
      push  ebx               // save register
      pushfd                  // save flags
      finit                   // clear FPU for process of floats

      mov   ebx, [ebp+8]      // init ptr to tempF
      fld   DWORD PTR[ebx]    // load tempF onto ST
      push  32                // add 32 onto local variable space
      fisub DWORD PTR[esp]    // sub 32 from tempF
      push  5                 // store 5 on L.V. space on stack
      push  9                 // store 9 on L.V. space on stack
      fild  DWORD PTR[esp+4]  // load 5 onto ST 
      fidiv DWORD PTR[esp]    // operate (5/9)
      fmul                    // multiply (F-32)*(5/9)
      fstp  DWORD PTR[ebx]    // init tempC to newly converted temp

      add   esp, 12           // deallocate L.V. space
      popfd                   // restore flags
      pop   ebx               // restore register
      pop   ebp               // restore prev base ptr

      ret                     // return to calling code
  }
}

int main() {

  // Data Abstraction
  float fahrToCelc;       // store tmep in F input by user

  // User Input

  /* prompt user for temperature */
  std::cout << "Enter temp in F to be converted to Celcius: ";
  std::cin >> fahrToCelc;
    
  // Data Processing & Output

  /* call AL function to convert temp to Celcius */
  asmTempConversion(fahrToCelc);

  /* Display results */
  std::cout << "The temperature from fahrenheit to Celcius is:\n";
  std::cout << fahrToCelc << " degrees Celcius\n";

  return 0;
}