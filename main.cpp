/*
Filename: ECP4_Murphy.cpp
 Author: Owen Murphy
 Assignment Title: ECP4, "Recursion"
 Assignment Description: given a positive integer n, it this programs call the
    AL func to calc the fib(n) and returns the value.
 Due Date: 07-06-2020
 Date Created: 07-02-2020
 Date Last Modified: 07-06-2020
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


void __declspec(naked) asmFib(int, short, short, int&)
{
    __asm
    {
        push    ebp                 // save base ptr
        mov     ebp, esp            // est stack frame
        push    ebx                 // save reg
        push    ecx                 // save reg
        push    eax                 // save reg
        
        mov     ecx, [ebp+8]        // store n in scratch
        cmp     ecx, 2              // n <= 2 ?
        jbe     END_FIB             // if so, we are done, else cont w/ calling
        
        push    DWORD PTR[ebp+20]   // address is bottom param for func call
        pushd   WORD PTR[ebp+12]    // save most recent fib(n)
        pushd   WORD PTR[ebp+12]    // duplicate, this will be next fib computed
        mov     eax, [ebp+16]       // store val befor curVal in scratch
        add     [esp], eax          // add val to curVal as nextFib
        dec     ecx                 // compute n - 1
        push    ecx                 // param n - 1 on stack
        call    asmFib              // recursive call
        mov     eax,[esp+4]           // store fibN in scratch
        mov     [ebp+12], eax        // store value in back on stack
        add     esp, 16              // deallocate L.V.
        
    END_FIB:
        mov     ebx,[ebp+20]        // est ptr to fibN
        mov     eax,[ebp+12]        // store fib(n) in scratch
        mov     [ebx], eax          // set fibN to fib(n)
        pop     eax                 // restore reg
        pop     ecx                 // restore reg
        pop     ebx                 // restore reg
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
              << " O(1) to O(n)."
    do {
        std::cout << "Enter positive integer n";
        std::cin >> n;
        
        /* if n is not positive, display error messgae */
        if (n < 1) {
            std::cout << "Error, inr not within range\n";
        }
    } while (n < 1);
    
    // Data Processing & Output
    asmFib(n, 1, 1, fibN);
        
    /* display results */
    std::cout << "The fibonacci of n is: " << fibN << std::endl;
    
    return 0;
}


/*
 FileName:Final_Murphy.cpp
 Author: Owen Murphy
 */

#include <iostream>         // cin, cout

const short MAX = 80;       // max len of string

void __declspec(naked) asmMsgEncrypt(char[])
{
    __asm
    {
    START:
        push    ebp             // store base ptr contents
        mov     ebp, esp        // estblish stack frame
        push    ebx             // save reg
        push    eax             // save reg
        push    ecx             // save reg
        pushfd                  // save flags
        
        mov     ebx, [ebp+8]    // est ptr to beg charAarray
        sub     ecx, ecx        // init count1 to 0
        
    BEG_PROCESS:
        mov     al, [ebx]       // mov char to scratch
        cmp     al, '\0'        // char == '\0' ?
        je      DONE_PROC       // yes, we are done, else cont process
    
    CHECK_BITS:
        cmp     al, 0           // charVal == 0 ?
        je      CMP_COUNT1      // yes jmp to cmp count1, process
        shr     al, 1           // shift charVal to right by 1
        jnc     CHECK_BITS      // if not 1 not detected, then process next bit
        inc     ecx             // increment count1
        jmp     CHECK_BITS      // jmp to process next bit
        
    CMP_COUNT1:
        test    ecx, 1b         // bit0 != 1
        jz      MOV_NEXT        // yes, mov to next char
        or      [ebx], 80h      // set bit7
    
    MOV_NEXT:
        inc     ebx             // move to next char in array
        jmp     BEG_PROCESS     // jmp up to process next char
        
    DONE_PROC:
        
        popfd                   // restore flags
        pop     ecx             // restore reg
        pop     eax             // restore reg
        pop     ebx             // restore reg
        pop     ebp             // restore base ptr
        
        ret                     // return to calling code
    }
}

int main() {
    
    // Data Abstraction
    char userString[MAX];
    
    // User Input
    /* prompt user for string */
    std::cout << "Enter message to client: ";
    std::cin.getline(userString, MAX - 1);
    
    // Data Processing & Output
    
    /* Call AL function to encrypt message w/ odd parity */
    asmMsgEncrypt(userString);
    
    /* display results to user */
    std::cout << "The result of operation is: ";
    for (int i = 0; userString[i] != '\0'; i++ ) {
        std::cout << userString[i];
    }
    std::cout << std::endl;
    
    return 0;
}





/*
 Project name: Volume & SA of Torus
 */

/* Calculate the Surface area */
float __declspec(naked) asmTorusSA(float, float)
{
    __asm
    {
    START:
        push    ebp                     // preserve base ptr
        mov     ebp, esp                // est stack frame
        finit                           // init FPU
                
        fldpi                           // load pi onto ST
        fmul    ST,ST(0)                // mult pi^2
        fmul    DWORD PTR[ebp+8]        // r * pi^2
        fmul    DWORD PTR[ebp+12]       // R * r * pi^2
        add     ST,ST(0)                // 2 * vol
        add     ST,ST(0)                // vol = 4 * vol
        
        pop     ebp                     // restore base ptr
        ret                             // return to calling code
    }
}

/* calcualtes the volume of Torus */
float __declspec(naked) asmTorusVolme(float, float)
{
    __asm
    {
    START:
        push    ebp                     // preserve base ptr
        mov     ebp, esp                // est stack frame
        finit                           // init FPU
        
        fldpi                           // load pi onto ST
        fmul    ST,ST(0)                // mult pi^2
        fld     DWORD PTR[ebp+8]        // load r onto ST
        fmul    ST,ST(0)                // r^2
        fmul                            // r^2 * pi^2, VolSoFar
        fmul    DWORD PTR[ebp+12]       // R * VolSoFar, vol
        add     ST,ST(0)                // volume = 2 * vol
        
        pop     ebp                     // restore base ptr
        ret                             // return to calling code
    }
}



#include <iostream>      // cin, cout

using namespace std;     // introducing namespace std

int main () {
    
    // Data Abstraction
    float rIn = 1.0, rOut = 5.5;
    float surfaceArea, volume;
    
    // User Input
    
    // Data Processing & Output
    
    /* computer the surace area */
    surfaceArea = asmTorusSA(rIn, rOut);
    
    /* computer volume */
    volume = asmTorusVolme(rIn, rOut);
    
    cout << "The volume of the torus is: " << volume;
    cout << "\nThe surface area of the torus is: " << surfaceArea << endl;
    
    return 0;
}




/*
 Project name: Average & STDEV of grades
 */

const short MAX = 1000;

/* calculate the average grade */
float __declspec(naked) asmAvereage(float[], short)
{
    __asm
    {
    START:
        push    ebp                     // preserve base ptr
        mov     ebp, esp                // est stack frame
        push    ebx                     // save reg
        push    ecx                     // svae reg
        pushfd                          // save flags
        finit                           // init FPU
        
        fldz                            // init sum to 0
        mov     ebx, [ebp+8]            // est ptr to array
        movzx   ecx, WORD PTR[ebp+12]   // init CD ctr to len
        
    REPEAT:
        fadd    DWORD PTR[ebx]          // add curVal to sum
        add     ebx, 4                  // move to next val in array
        loop    REPEAT                  // CD ctr != 0 ?
        
        fidiv   WORD PTR[ebp+12]        // divide sum by len
        
        popfd                           // restore flags
        pop     ecx                     // restore reg
        pop     ebx                     // restore reg
        pop     ebp                     // restore base ptr
        ret                             // return to calling code
    }
}

/* Calc STDEV */
float __declspec(naked) asmSTDEV(float[], short, float)
{
    __asm
    {
    START:
        push    ebp                     // preserve base ptr
        mov     ebp, esp                // est stack frame
        push    ebx                     // save reg
        push    ecx                     // svae reg
        pushfd                          // save flags
        finit                           // init FPU
        
        mov     ebx, [ebp+8]            // est ptr to array
        fldz                            // init sum to 0
        movzx   ecx, WORD PTR[ebp+16]   // init CD ctr to len
        
    REPEAT:
        fld     DWORD PTR[ebx]          // load curVal onto ST
        fsub    DWORD PTR[epb+12]         // curVal - average
        fmul    ST,ST(0)                // square the value
        fadd                            // add value to sum
        add     ebx, 4                  // move to next val in array
        loop    REPEAT                  // CD ctr != 0 ?
        
        fidiv   WORD PTR[ebp+16]        // divide sum by len
        fsqrt                           // square root of sum, as STDEV
        
        popfd                           // restore flags
        pop     ecx                     // restore reg
        pop     ebx                     // restore reg
        pop     ebp                     // restore base ptr
        ret                             // return to calling code
    }
}


#include <iostream>      // cin, cout

using namespace std;     // introducing namespace std

int main () {
    
    // Data Abstraction
    float array[MAX] = {100, 79.5, 78.4, 85.6,89.4};
    short len = 5;
    float average;
    float sTDEV;
    
    
    // User Input
    
    // Data Processing & Output
    /* calc ave*/
    average = asmAvereage(array, len);
    
    /* calc STDEV*/
    sTDEV = asmSTDEV(array, average, len);
    
    cout << "Average is: " << average;
    cout << "\nSTDEV is: " << sTDEV << endl;
    
    
    return 0;
}




/*
 Project name: Reverse String & replace * w/ '_'
 */

void __declspec(naked) asmReverseString(char[])
{
    __asm
    {
    START:
        push    ebp                     // preserve base ptr
        mov     ebp, esp                // est stack frame
        push    eax                     // save reg
        push    edx                     // save reg
        push    ebx                     // save reg
        pushfd                          // save flags
        
        mov     ebx, [ebp+8]            // est ptr2 to array
        mov     al, [ebx]               // store char in scratch
        cmp     al, '\0'                // char2 == '\0'
        je      DONE                    // if so, done, else find end
    
    FIND_END:
        inc     ebx                     // mov to nex char in array
        cmp     al,'\0'                 // char2 != '\0'
        jne     FIND_END                // jmp up to cont to end of array
        
        mov     edx, [ebp+8]            // est ptr1 to beg array
        
    BEG_PROCESS:
        mov     al, [edx]               // store char1 in scratch
        cmp     al, '*'                 // char1 != '*' ?
        jne     SWAP_CHAR               // yes, jmp to swap, else, set char to
                                        //  '_'
    
    SWAP_CHAR:
        xchg    al, [ebx]               // swap char1 & char2
        cmp     al, '*'                 // char2 != '*' ?
        jne     MOV_BACK                // yes, jmp to mov char2 in array
        mov     al, '_'                 // else, set convert '*'to '_'
    
    MOV_BACK:
        mov     [edx], al               // mov char2 to char1 pos
        inc     edx                     // inc ptr1
        dec     ebx                     // dec ptr2
        cmp     edx, ebx                // ptr1 < ptr2 ?
        jb      BEG_PROCESS             // yes, jumpt to process again,
        
    DONE:
        
        popfd                           // restore flags
        pop     ebx                     // restore reg
        pop     edx                     // restore reg
        pop     eax                     // restore reg
        pop     ebp                     // restore base ptr
        ret                             // return to calling code
    }
}

#include <iostream>      // cin, cout

const short MAX = 80;

using namespace std;     // introducing namespace std

int main () {
    
    // Data Abstraction
    char[MAX] sentence = "This is a b** w***, Don't repeat.";
    
    // User Input
    
    // Data Processing & Output
    
    /* reverse string */
    asmReverseString(sentence);
    
    cout << "The string reversed is: " << sentence << endl;
    
    return 0;
}






/*
 Project name: calc vol and SAS of circular cone
 */

/* Calc volume of circ cone */
float __declspec(naked) asmVolume(float, float, float)
{
    __asm
    {
    START:
        push    ebp                     // preserve base ptr
        mov     ebp, esp                // est stack frame
        finit                           // init FPU
        
        fldpi                           // load pi onto ST
        fld     DWORD PTR[ebp+16]       // load radius on ST
        fmul    ST,ST(0)                // compute r^2
        fmul                            // comput pi * r^2
        fmul    DWORD PTR[ebp+8]        // pi * r ^ 2 * h, as thirdVol
        push    3                       // ready 3 for divide
        fidiv                           // thirdVol as volume
        
        add     esp, 4                  // deallocate L.V.
        pop     ebp                     // restore base ptr
        ret                             // return to calling code
    }
}

/* Calc SA of circ cone */
float __declspec(naked) asmSurfaceArea(float, float, float)
{
    __asm
    {
    START:
        push    ebp                     // preserve base ptr
        mov     ebp, esp                // est stack frame
        finit                           // init FPU
        
        fldpi                           // load pi onto ST
        fld     DWORD PTR[ebp+16]       // load radius on ST
        fmul    ST,ST(0)                // compute r^2
        fld     DWORD PTR[ebp+8]        // load h onto ST
        fmul    ST,ST(0)                // compute h^2
        fadd                            // compute h^2 + r ^2, as sum
        fsqrt                           // sqrt{sum}, as len
        fadd    DWORD PTR[ebp+16]       // add r to the len
        fmul                            // compute pi * len, as SA_soFar
        fmul    DWORD PTR[ebp+16]       // computer SA
        
        pop     ebp                     // restore base ptr
        ret                             // return to calling code
    }
}

#include <iostream>      // cin, cout

using namespace std;     // introducing namespace std

int main () {
    
    // Data Abstraction
    float height = 2.01;
    float base = 3.2;
    float radius = 5.6;
    float volume;
    float surfaceArea;
    // User Input
    
    // Data Processing & Output
    
    /* calc volume */
    volume = asmVolume(height, base, radius);
    surfaceArea = asmSurfaceArea(height,base,radius);
    
    cout << "volume is: " << volume << endl;
    surfaceArea << "SA is: " << surfaceArea << endl;
    
    return 0;
}

/*
 Project name:
 */

/* calc volume of rect prism */
float __declspec(naked) asmVolume(float, float, float)
{
    __asm
    {
    START:
        push    ebp                     // preserve base ptr
        mov     ebp, esp                // est stack frame
        finit                           // init FPU
        
        fld     DWORD PTR[ebp+16]       // load h on ST
        fmul    DWORD PTR[ebp+12]       // compute h * w
        fmul    DWORD PTR[ebp+8]        // compute volume
        
        pop     ebp                     // restore base ptr
        ret                             // return to calling code
    }
}

/* calc SA */
float __declspec(naked) asmSurfaceArea(float, float, float)
{
    __asm
    {
    START:
        push    ebp                     // preserve base ptr
        mov     ebp, esp                // est stack frame
        finit                           // init FPU
        
        fld     DWORD PTR[ebp+8]        // load l on ST
        fld     DWORD PTR[ebp+12]       // load w on ST
        fld     DWORD PTR[ebp+16]       // load h on ST
        fld     ST                      // duplicate h for computation
        fadd    ST(1), ST               // add l + h
        fmul    ST(3), ST               // compute l*h
        fmul                            // w * (l + h)
        fadd                            // l*h + w*(l+h)
        fadd    ST,ST(0)                // compute surface area
        
        pop     ebp                     // restore base ptr
        ret                             // return to calling code
    }
}

#include <iostream>      // cin, cout

using namespace std;     // introducing namespace std

int main () {
    
    // Data Abstraction
    float height = 2.3;
    float length = 5.4;
    float width = 6.4;
    float volume;
    float surfaceArea;
    
    // User Input
    
    // Data Processing & Output
    
    /* cacl vol */
    volume = asmVolume(length, width, height);
    
    /* calc SA*/
    surfaceArea = asmSurfaceArea(length,width,height);
    
    cout << "Vol: " << volume;
    cout << "\nSA: " << surfaceArea << endl;
    
    return 0;
}

/*
 Project name: valid Password
 */

void __declspec(naked) asmValidPassWord(char[],bool&)
{
    __asm
    {
    START:
        push    ebp                     // preserve base ptr
        mov     ebp, esp                // est stack frame
        push    eax                     // save reg
        push    ebx                     // save reg
        push    edx                     // save reg
        pushfd                          // save flags
        
        mov     ebx, [ebp+8]            // est ptr to array
        sub     ecx, ecx                // init hasLower, hasUpper hasSpec,
                                        //  hasNum to false
        sub     edx, edx                // init numAlpha to 0
        
    BEG_PROCESS:
        mov     al, [ebx]               // store char in scratch
        cmp     al, '\0'                // char == '\0'
        je      DONE                    // yes, we done, else cont process
        cmp     al, '0'                 // char < '0' ?
        jb      HAS_SPECIAL             // yes, jmp to set hasSpec, else cont
        cmp     al, '9'                 // char > '9' ?
        ja      CMP_UPPER               // yes, jmp to cmp upper alpha, else
                                        //  cont
        or      cl, 08h                 // set hasNum to true, bit3
        jmp     NEXT_CHAR               // jmp to move to next char
        
    CMP_UPPER:
        cmp     al, 'A'                 // char < 'A' ?
        jb      HAS_SPECIAL             // yes, jmp to set hasSpec, else cont
        cmp     al, 'Z'                 // char > 'Z' ?
        ja      CMP_LOWER               // yes, jmp to cmp lower alpha, else
                                        // cont
        or      cl, 02h                 // set hasUpper to true, bit1
        inc     edx                     // inc numAlpha
        jmp     NEXT_CHAR               // jmp to move to next char
    
    CMP_LOWER:
        cmp     al, 'a'                 // char < 'a'
        jb      HAS_SPECIAL             // yes, jmp to set hasSpec, else cont
        cmp     al, 'z'                 // char > 'z'
        ja      HAS_SPECIAL             // yes, jmp to set hasSpec, else cont
        
        or      cl, 01h                 // set hasLower to true, bit0
        inc     edx                     // inc numAlpha
        jmp     NEXT_CHAR               // jmp to move to next char
        
    HAS_SPECIAL:
        or      cl, 04h                 // set hasSpecto true, bit2
        
    NEXT_CHAR:
        inc     ebx                     // move to next char
        jmp     BEG_PROCESS             // jmp to process next char
        
    DONE:
        cmp     edx, 8                  // numAlpha < 8 ?
        jb      FINISH                  // yes, we are finished, else cont
        cmp     cl, 0fh                 // does not meet 4 conds ?
        jne     FINISH                  // if so, we finished, else cont
        mov     ebx, [ebp+12]           // est ptr to validPass
        inc     BYTE PTR[ebx]           // set validPass to true
        
    FINISH:
        popfd                           // restore flags
        pop     edx                     // restore reg
        pop     ebx                     // restore reg
        pop     eax                     // restore reg
        pop     ebp                     // restore base ptr
        ret                             // return to calling code
    }
}

#include <iostream>      // cin, cout

const short MAX = 80;

using namespace std;     // introducing namespace std

int main () {
    
    // Data Abstraction
    char passWord[MAX] = "Topoc8.1che";
    bool validPass = false;
    
    // User Input
    
    // Data Processing & Output
    asmValidPassWord(passWord, validPass);

    if (validPass) {
        cout << "The passWord is valid" << endl;
    } else {
        cout << "The passWord is not valid" << endl;
    }
    
    return 0;
}





/*
 Project name: timeStamp
 */

int __declspec(naked) asmTimeStamp(char[])
{
    __asm
    {
    START:
        push    ebp                     // preserve base ptr
        mov     ebp, esp                // est stack frame
        push    ebx                     // save reg
        push    eax                     // save reg
        push    edx                     // save reg
        pushfd                          // save flags
        
        mov     ebx,[ebp+8]             // est ptr to array
        sub     edx, edx                // init sum to 0
        sub     eax, eax                // zero out scratch value
    
    REPEAT:
        mov     dl, [ebx]               // store char in scratch
        cmp     dl, '\0'                // char == '\0'
        je      DONE_PROC               // yes, done process, else ocnt
        imul    dx, dx                  // square the hex value
        add     eax, edx                // add int squared to sum
        inc     ebx                     // move to next char in array
        jmp     REPEAT                  // repeat procoess
        
        cdq                             // prepare dividend
        mov     ebx, 100000             // prepare the divisor as 100,000
        div     ebx                     // divide sum by 100,000
        mov     eax, edx                // init last 5 digit to remainder
        
        popfd                           // restore flags
        pop     edx                     // restore reg
        pop     eax                     // restore reg
        pop     ebx                     // restore reg
        pop     ebp                     // restore base ptr
        ret                             // return to calling code
    }
}

#include <iostream>      // cin, cout

const short MAX = 80;

using namespace std;     // introducing namespace std

int main () {
    
    // Data Abstraction
    char time[MAX] = "badfoei2049tay2;5";
    int  timeStamp;
    
    // User Input
    
    // Data Processing & Output
    
    timeStamp = asmTimeStamp(time);
    
    
    cout << "Time stamp: " << timeStamp << endl;
    
    return 0;
}







/*
 Project name: Bsearch
 */

short __declspec(naked) asmBSearch(int[], short, int)
{
    __asm
    {
    START:
        push    ebp                     // preserve base ptr
        mov     ebp, esp                // est stack frame
        push    eax                     // save reg
        push    ebx                     // save reg
        push    ecx                     // save reg
        push    edx                     // save reg
        push    edi                     // save reg
        pushfd                          // save flags
        
        movzx   ecx, WORD PTR[ebp+12]   // init r to len
        dec     ecx                     // init r to len - 1
        sub     edx, edx                // init l to 0
        sub     eax, eax                // clear out index
        dec     eax, eax                // init index to -1
        
    FIND_VALUE:
        cmp     edx, ecx                // l > r ?
        ja      DONE                    // yes, then done, else cont proc
        mov     edx, ecx                // store r in scratch
        dec     edi                     // dec r
        shr     edi,1                   // divide r by 2
        add     edi, edi                // add l to mid as mid
        mov     ebx, [ebp+8]            // est ptr to array
        mov     eax, [ebx+4*edi]        // mov curVal to scratch
        cmp     eax, [ebp+16]           // curVal != key ?
        jmp     CMP_LESS                // yes, jmp to cmp less, else cont
        mov     eax, edi                // else set index to mid
        jmp     DONE                    // we are done
        
        jb      UPPER_HALF              // value is greater than
        mov     ecx, edi                // r := m
        dec     ecx                     // r := m - 1
        jmp     FIND_VALUE              // jmp to search upper half
    UPPER_HALF:
        mov     edx, edi                // l := m
        dec     edx                     // l := m - 1
        jmp     FIND_VALUE              // jmp to search lower half
        
    DONE:
        popfd                           // restore flags
        pop     edi                     // restore reg
        pop     edx                     // restore reg
        pop     ecx                     // restore reg
        pop     ebx                     // restore reg
        pop     eax                     // restore reg
        pop     ebp                     // restore base ptr
        ret                             // return to calling code
    }
}

#include <iostream>      // cin, cout

using namespace std;     // introducing namespace std

const short MAX = 1000;

int main () {
    
    // Data Abstraction
    int[MAX] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    short len = 10;
    int key = 3;
    short index;
    
    // User Input
    index = asmBSearch;
    
    // Data Processing & Output
    cout << "Index of item is: " << index << endl;
    
    return 0;
}






/*
 Project name: Palindrome
 */

void __declspec(naked) asmPalindrome(char[],bool&)
{
    __asm
    {
    START:
        push    ebp                     // preserve base ptr
        mov     ebp, esp                // est stack frame
        push    eax                     // save reg
        push    edx                     // save reg
        push    ebx                     // save reg
        pushfd                          // save flags
        
        mov     edx, [ebp+8]            // est ptr2 to array
        cmp     [edx], '\0'             // char2 == '\0' ?
        je      DONE                    // yes, we are done, else cont
        
    FIND_END:
        inc     edx                     // move to next char
        cmp     [edx], '\0'             // char2 != '\0' ?
        jne     FIND_END                // yes, next char, else cont
        
        mov     ebx, [ebp+8]            // init ptr1 to beg of array
        
    BEG_PROCESS:
        cmp     ebx, edx                // ptr >= ptr2 ?
        jmp     DONE                    // yes, done, else cont
        mov     al,[ebx]                // move char to scratch
        or      20h                     // convert to lower
        cmp     al, 'a'                 // char1 < 'a' ?
        jb      NEXT_CHAR1              // yes, mov to next char, else cont
        cmp     al, 'z'                 // char1 < 'z'
        jb      CMP_CHAR2               // yes, goto cmp char2, else cont
    
    NEXT_CHAR1:
        inc     ebx                     // inc ptr1
        jmp     BEG_PROCESS             // goto process next alpha char1
        
    CMP_CHAR2:
        mov     ah, [edx]               // store char2 in scratch
        cmp     ah, 'a'                 // char2 < 'a'
        jb      NEXT_CHAR2              // yes, mov to next char, else cont
        cmp     ah, 'z'                 // char2 < 'z' ?
        jb      CMP_CHARS               // yes, goto cmp char1 & char2, else
                                        // cont
    NEXT_CHAR2:
        dec     edx                     // dec ptr2
        jmp     BEG_PROCESS             // goto process preceding alpha char2
        
    CMP_CHARS:
        cmp     al, ah                  // char1 != char2 ?
        jne     EST_PAL                 // yes, set pal to false
        inc     ebx                     // inc ptr1
        dec     edx                     // dec ptr2
        jmp     BEG_PROCESS             // go process next characters
    
    EST_PAL:
        mov     ebx, [ebp+12]           // est ptr to isPaldindrome
        dec     BYTE PTR[ebx]           // set isPalindrome to false
        
    DONE:
        popfd                           // restore flags
        pop     ebx                     // restore reg
        pop     edx                     // restore reg
        pop     eax                     // restore reg
        pop     ebp                     // restore base ptr
        ret                             // return to calling code
    }
}

#include <iostream>      // cin, cout

using namespace std;     // introducing namespace std

const short MAX = 80;

int main () {
    
    // Data Abstraction
    char sentence[MAX] = "Madam I'm Adam";
    bool isPalindrome = true;
    
    // User Input
    
    // Data Processing & Output
    
    asmPalindrome(sentence, isPalindrome);
    
    if (isPalindrome) {
        cout << "Is a palindrome\n";
    } else {
        cout << "NOT a palindrome\n";
    }
    
    return 0;
}

/*
 Project name:
 */

__declspec(naked) asm()
{
    __asm
    {
    START:
        push    ebp                     // preserve base ptr
        mov     ebp, esp                // est stack frame
        push    eax                     // save reg
        pushfd                          // save flags
        finit
        
        popfd                           // restore flags
        pop     eax                     // restore reg
        pop     ebp                     // restore base ptr
        ret                             // return to calling code
    }
}

#include <iostream>      // cin, cout

using namespace std;     // introducing namespace std

int main () {
    
    // Data Abstraction
    
    // User Input
    
    // Data Processing & Output
    
    return 0;
}

