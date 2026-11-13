/*
 Filename: ECP3_Murphy.cpp
 Author: Owen Murphy
 Assignment Title: ECP3, "Floating Point Average"
 Assignment Description: Program prompts user the n # grades, 1 <= n <= 1000,
    then prompts user for quiz grades. Prompts user for average with or without
    the low grade dropped. The program, based on preference of average, calls
    either of the asm func, calc average and returns that value. Displays the
    avergae to the user.
 Due Date: 07-06-2020
 Date Created: 07-02-2020
 Date Last Modified: 07-06-2020
 */

 /*
  Data Abstraction:
     quizGrades store the quiz grades in an array
     average store the average of all the quiz grades
     len store the number of quize grades, 1 <= len <= 1000
     lowGrade store bool value, set if user wants average w/ low grade dropped
         and cleared for total average
  Input:
     prompt user for n number of grades, 1 <= n <= 1000. Prompt user for n
         grades to store in array
     prompt user for method of average calculation
  Process:
     Call AL func. AL func, find sum of grade as well as minimum grade, If
         lowGrade bool val is set, we drop lowest grade and calc ave, else we
         just calc average will all grades
  Output:
     display the average if lowGrade is cleared, else calc ave when lowGrade is
         set, excludign the lowest grade.
  Assumptions:
     It is assumed the user inputs valid input
     It is assumed the user only wants those two methods of computing average.
  */

#include <iostream> // cin, cout
#include <iomanip>  // setprecision
#include <ios>      // fixed

const short MAX = 1000;             // stores max cap of Q grades

float __declspec(naked) asmAverage(float[], short, bool)
{
  __asm
  {
        push    ebp                 // save base ptr
        mov     ebp, esp            // est stack frame
        push    ebx                 // save reg
        push    ecx                 // save reg
        push    eax                 // save reg
        pushfd                      // save flags
        finit                       // init FPU unit for float point process

        mov     ebx, [ebp+8]        // init ptr to array of Q grades
        mov     ecx, [ebp+12]       // init CD ctr to len
        fldz                        // init sum to 0
        fld     DWORD PTR[ebx]      // init min to first value in array
        cmp     WORD PTR[ebp+12], 1 // only 1 grade ?
        je      CALC_AVE            // if so, no processing needed

  PROCESS_GRADES:
        fcom    DWORD PTR[ebx]      // min <= curVal ?
        fstsw   ax                  // copy condition code bits to AX
        sahf                        // shift condition code bits to flags
        jbe     NOT_BELOW           // if so, then min, is still our min, else
        fstp    ST(0)               // pop the old min off ST
        fld     DWORD PTR[ebx]      // and, set min to curVal, as our min

  NOT_BELOW:
        fxch                        // swap min with the sum, to add onto sum
        fadd    DWORD PTR[ebx]      // add value to sum
        fxch                        // swap min and sum, to cmp w/ next value

        add     ebx, 4              // move to next value in array
        loop    PROCESS_GRADES      // CD CTR != 0 ? if so, jump to process next
                                    //  grade, else continue with next line

        cmp     BYTE PTR[ebp+16], 0b// lowGrade == 0 ?
        je      CALC_AVE            // yes, skip dropping lowest, else drop low
        dec     WORD PTR[ebp+12]    // compute nbrGrades - 1
        fsub    ST(1), ST           // sub minGrade from sum of grades

  CALC_AVE:
        fstp    ST(0)               // get rid of the minValue
        fidiv   DWORD PTR[ebp+12]   // calc average

  DONE:
        popfd                       // restore flags
        pop     eax                 // restore reg
        pop     ecx                 // restore reg
        pop     ebx                 // restore reg
        pop     ebp                 // restore base ptr
        ret                         // return to calling code
  }
}

int main() {

  // Data Abstraction
  float quizGrades[MAX];          // stores values of quizGrades input by user
  float average;                  // store ave calc from either AL func
  short len;                      // stores # of Q grades
  bool  lowGrade;                 // set to calculate ave w/o low grade, clear
                                  //  to calc total ave
  // User Input

  /* display the descirption */
  std::cout << "This program takes in an array of grades and calculates ";
  std::cout << "The total average fi that is the preference of the user ";
  std::cout << "Else it calculates the average with a low grade dropped\n";

  /* prompt user for # of Q grades within range */
  do {
    std::cout << "Enter n # of grades, 1 <= n <= 1000: ";
    std::cin >> len;

    /* if len is not within range, display error messgae */
    if (len < 1 || len > 1000) {
      std::cout << "Error, len not within range\n";
    }

  } while (len < 1 || len > 1000);

  /* prompt user for Q grades */
  for (short i = 0; i < len; i++) {
    std::cout << "\nEnter grade " << i + 1 << ": ";
    std::cin >> quizGrades[i];
  }

  // Data Processing & Output

  /* Provide UI for average grades */
  std::cout << "Enter method calculating average ( integer value ): \n";
  std::cout << "\t0: Calcualte total average\n";
  std::cout << "\t!0: Calculate average with lowest score dropped\n";
  std::cin >> lowGrade;

  /* calculate average grade */
  average = asmAverage(quizGrades, len, lowGrade);

  /* display results */
  if (lowGrade) {
    std::cout << "The average with a low grade dropped is: ";
    std::cout << std::fixed << std::setprecision(4) << average;
    std::cout << std::endl;
  }
  else {
    std::cout << "the total avergae is: ";
    std::cout << std::fixed << std::setprecision(4) << average;
    std::cout << std::endl;
  }

  return 0;
}