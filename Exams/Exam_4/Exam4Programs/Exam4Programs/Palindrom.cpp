/*
 FileName:
 Author: Owen Murphy
 Assingment Title: Palindrome
 Assignment Description: Program prompts user for string, passes string into
    AL function, funcitons determines whether the string is a palindrome or not
    and displays the findings
 Due Date: 06-29-2020
 Date Created: 06-29-2020
 Date Last Modified: 06-29-2020
 */

/*
Data Abstraction:
    MAX - 1 is max # of char from input
    buffer holds the chars in the array from user
    isPalindrome holds condition of result. true if yes, and false o.w.
    len stores len of char array. Used to get a ptr to end of string instead of
        "looping to end of array" ( tradeoff: space for time )
Input:
    prompt user for string
Process:
    Call AL function, establishes ptr's to beg and end string, determine if
        string is palindrom and sets isPalindrome accordingly
Output:
    display result to screen
Assumptions:
    is is assumed user input MAX - 1 chars
    It is assumed user inputs valid input
    It is assumed user only want to determine palindrome condition of string
*/

#include <iostream>     // cin, cout
#include <string>       // strlen(), .getline()

const int MAX = 80;     // max amount of string including null term

void __declspec(naked) asmPalindrome(char[], bool&i = 0, short)
{
    __asm
    {
    START:
        push    ebp             // store base ptr contents
        mov     ebp, esp        // estblish stack frame
        push    ebx             // save register
        push    edx             // save register
        push    eax             // save register
        push    ecx             // save register
        pushfd                  // save flags
        
        movzx   edx, [ebp+16]   // init len to strlen, as len
        dec     edx             // len is now endArray
        mov     ebx, [ebp+8]    // est ptr1 to begArray
        mov     ecx, ebx        // est ptr2 to begArray
        add     ecx, edx        // est ptr2 to endArray
        mov     edx, [ebp+12]   // est ptr to isPalindrome
        
    PROCES_BEG:
        mov     al, [ebx]       // move char1 to scratch
        mov     ah, [ecx]       // move char2 to scratch
        
        cmp     al, 'A'         // char1 < 'A' ?
        jb      CMP_CHAR2       // if so, jmp to cmp char2, else continue
        cmp     al, 'Z'         // char1 > 'Z' ?
        ja      CMP_CHAR2       // yes, jmp to cmp char2, else cont
        or      al, 20h         // convert char1 to lower
        
    CMP_CHAR2:
        cmp     ah, 'A'         // char2 < 'A' ?
        jb      CMP_BEG         // yes, jmp to cmp char1 & char2, else cont
        cmp     ah, 'Z'         // char2 > 'Z' ?
        ja      CMP_BEG         // yes, jmp to cmp char1 & char2, else cont
        or      ah, 20h         // convert char2 to lower
        
    CMP_BEG:
        cmp     al, ah          // char1 == char2 ?
        je      NEXT_CHAR       // yes, goto next chars
        mov     [edx], 0        // else, it is not a palindrome
        mov     ebx, ecx        // set ptr1 to ptr2 to exit loop
        
    NEXT_CHAR:
        inc     ebx             // move char1 to subsequent char
        dec     ecx             // move char2 to preceding char
        cmp     ebx, ecx        // ptr1 < ptr2 ?
        jb      PROCES_BEG      // if so, jmp to cmp next chars, else done
        
        popfd                   // restore flags
        pop     ecx             // restore register
        pop     eax             // restore reg
        pop     edx             // restore reg
        pop     ebx             // restore reg
        mov     esp, ebp        // est stack ptr back to base ptr
        pop     ebp             // restore base ptr
        
        ret                     // return to calling code
    }
}

int main() {
    
    // Data Abstraction
    char buffer[MAX];           // holds string from user input
    bool isPalindrome = true;   // defualt value, will clear if not a palindrome
    short len                   // length of string
    
    // User Input
    
    /* Prompt user for string */
    std::cout << "Enter a string: \n";
    std::cin.getline(buffer, MAX - 1);
    len = strlen(buffer);
    
    // Data Processing & Output
    
    /* Call AL function to determine string is palindrom or not */
    asmPalindrome(buffer, isPalindrome, len);
    
    if (isPalindrome) {
        std::cout << "The string is a palindrome\n";
    } else {
        std::cout << "String is not a palindrome\n";
    }
    
    return 0;
}




/*
 FileName:
 Author: Owen Murphy
 Assingment Title:
 Assignment Description: with a values in array, length of array, and index of
    value in array to be removed from user input, program calls AL func to
    remove the value in array
 Due Date: 06-29-2020
 Date Created: 06-29-2020
 Date Last Modified: 06-29-2020
 */

/*
 Data Abstraction:
    MAX is max capacity of array
    toRemove is index of value to remove
    len is length of array of integers
 Input:
    prompt user for size of array
    prompt user for values to fill array
    prompt user for index to be removed
 Process:
    Call AL function to determine delete the element of the array and shift
        elements down
 Output:
    display the array before and after to user
 Assumptions:
    It is assumed the user inputs valid input
    It is assumed the user wants to delete an item at specified index
 */

#include <iostream>         // cin, cout

const short MAX = 1000;     // max capcity of array

void __declspec(naked) asmDeleteElmt(int[], short&, short)
{
    __asm
    {
    START:
        push    ebp             // store base ptr contents
        mov     ebp, esp        // estblish stack frame
        push    ebx             // save register
        push    edx             // save register
        push    eax             // save register
        push    ecx             // save register
        pushfd                  // save flags
        
        movzx   ebx, [ebp+16]   // init toRemove to toRemove on stack
        mov     edx, [ebp+12]   // init ptrToSize to len of array
        mov     ecx, edx        // store size in scratch
        sub     ecx, ebx        // sub toRemove from size as CD ctr
        dec     edx             // dec size, as newSize
        cmp     ebx, edx        // toRemove == len ?
        je      DONE            // if so, we are done, else cont
        
        shl     ebx, 1          // mult to remove by 2, word length size
        dec     ebx             // setting to remove
        dec     ebx             // toRemove is offset from beginning
        mov     edx, [ebp+8]    // est ptr to begArray
        add     edx, ebx        // add toRemove to ptr, as ndxArray
        
    BEG_PROCESS:
        mov     eax, [edx+2]    // 2 for 16-bit, move next value in scratch
        mov     [edx], eax      // mov next value to curr val
        inc     edx             // move to next pos in array
        inc     edx             // now at next pos in array
        loop    BEG_PROCESS     // CD ctr != 0, yes, process next values, else
                                // done
    DONE:
        popfd                   // restore flags
        pop     ecx             // restore register
        pop     eax             // restore reg
        pop     edx             // restore reg
        pop     ebx             // restore reg
        mov     esp, ebp        // est stack ptr back to base ptr
        pop     ebp             // restore base ptr
        
        ret                     // return to calling code
    }
}

int main() {
    
    // Data Abstraction
    int myArray[MAX];       // store value by user input
    short toRemove;         // index of item to be deleted
    short len;              // stores length of array
    
    // User Input
    /* prompt user for length of array 1 <= len <= 1000 */
    do {
        std::cout << "enter length of array 1 <= lenght <= 1000\n";
        std::cin >> len;
        
        /* display error if value not within range */
        if ( len < 1 || len > 1000 ) {
            std::cout << "Error, value not with in range\n";
        }
    } while ( len < 1 || len > 1000 );
    
    /* prompt user for values in array*/
    std::cout << "Enter values in array\n";
    for ( short i = 0; i < len; i++ ) {
        std::cout << "\nValue " << i + 1 << ": ";
        std::cin >> myArray[i];
    }
    
    /* prompt user for index of item to be deleted*/
    std::cout << "Enter index of item to be deleted 1 <= index <= 10\n";
    do {
        std::cout << "enter index to remove 1 <= index <= len\n";
        std::cin >> toRemove;
        
        /* display error if value not within range */
        if ( toRemove < 1 || toRemove > len ) {
            std::cout << "Error, value not with in range\n";
        }
    } while ( toRemove < 1 || toRemove > len );
    
    // Data Processing & Output
    
    /* Call AL function to process array */
    asmDeleteElmt(myArray, len, toRemove);
    
    return 0;
}


/*
 FileName:
 Author: Owen Murphy
 Assingment Title:
 Assignment Description: Program takes string from user input, calls AL
    func to encrypt it by ensuring every char in string is odd parity, w/ bit7
    being set if curChar is even parity, thus, making it odd. Displays result
    to user
 Due Date: 06-29-2020
 Date Created: 06-29-2020
 Date Last Modified: 06-29-2020
 */

/*
 Data Abstraction:
    MAX stores max length of string
    userString store the string from the user
 Input:
    prompt user for string
 Process:
    Call AL function. function evaluates each char, if char has even parity,
        bit7 is set to make it odd parity, else no change to char made.
 Output:
    display the newly edited message to the user
 Assumptions:
    It is assumed the user inputs valid input
    It is assumed the user want to encrypt the message in the following way as
        described above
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
        push    ebx             // save register
        push    edx             // save register
        push    eax             // save register
        push    ecx             // save register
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
        pop     ecx             // restore register
        pop     eax             // restore reg
        pop     edx             // restore reg
        pop     ebx             // restore reg
        mov     esp, ebp        // est stack ptr back to base ptr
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
 FileName:
 Author: Owen Murphy
 Assingment Title:
 Assignment Description: taking a, b, c as integers from user input, calls AL
    func to caclulate the discriminant and returns that value to display
 Due Date: 06-29-2020
 Date Created: 06-29-2020
 Date Last Modified: 06-29-2020
 
 NOTE: we user 16-bit values to store a b c. Reason is b/c largest magnitud
       16-bit value squared will need to fit in a 32-bit value, and scaling that
       to 32-bit would need to fit in a 64-bit value. We are only using
       32-bit registers, thus we use 16-bit values.
 */

/*
 Data Abstraction:
    a, b, c hold values to use to calculate discriminant
    discriminant holds the value return from AL function
 Input:
    prompt user for a, b, and c values
 Process:
    Call AL function. Function calcluates b^2 - 4ac, the discriminant, then
        returns that value
 Output:
    Display the calculated result from AL function
 Assumptions:
    It is assumed the inputs valid input
    It is assumed the user only wants the discriminant calculated
 */

#include <iostream>         // cin, cout

int __declspec(naked) asmDiscriminant(short, short, short)
{
    __asm
    {
    START:
        push    ebp             // store base ptr contents
        mov     ebp, esp        // estblish stack frame
        push    ebx             // save register
        push    edx             // save register
        push    ecx             // save register
        pushfd                  // save flags
        
        movsx   eax, [ebp+12]   // store b in scratch as b
        imul    eax, eax        // calculate b^2, as bSquared
        
        movsx   ebx, [ebp+8]    // store a in scratch
        movsx   ecx, [ebp+16]   // store c in scratch
        imul    ebx, ecx        // mult a by c, as ac
        sal     ebx, 2          // mult ac by 4, as 4ac
        sub     eax, ebx        // sub 4ac, from bSquared, as discriminant
        
        popfd                   // restore flags
        pop     ecx             // restore register
        pop     edx             // restore reg
        pop     ebx             // restore reg
        mov     esp, ebp        // est stack ptr back to base ptr
        pop     ebp             // restore base ptr
        
        ret                     // return to calling code
    }
}

int main() {
    
    // Data Abstraction
    short  a, b, c; // stores a, b, and c values of discriminant
    int discriminant // stores value calculated from asm func
    
    // User Input
    /* prompt user for a, b, and c */
    std::cout << "Enter a, b, c in that order: ";
    std::cin >> a >> b >> c;
    
    // Data Processing & Output
    
    /* Call AL function to calculate discriminant */
    discriminant = asmDiscriminant(a, b, c);
    
    /* display resutls to user */
    std::cout << "\n\nDiscriminant: " << discriminant << std::endl;
    
    return 0;
}


/*
 FileName:
 Author: Owen Murphy
 Assingment Title:
 Assignment Description: With 2 values input by user, this program calls AL
    func to calcutate GCD of the 2 values, returns it and displays the value
 Due Date: 06-29-2020
 Date Created: 06-29-2020
 Date Last Modified: 06-29-2020
 */

/*
 Data Abstraction:
    val1 and val2 hold the 2 values to find the GCD of
    valueGCD stores the greatest common divisor of the 2 values
 Input:
    prompt user for 2 values
 Process:
    call AL function. Function sets val1 & val2. Want val2 to be greater, so
        swap the two if val2 < val1. Next, check val1 == val2, if so, val1 or
        val2 is the GCD. Else, repeatedly divide val2 by val1, until remainder
        is zero. the last Quotient calcuated before stopping is GCD. Return GCD
 Output:
    display the GCD to user
 Assumptions:
    It is assumed the user inputs valid input
    It is assumed the user only want the GCD
 */

#include <iostream>         // cin, cout

int __declspec(naked) asmGCD(int, int)
{
    __asm
    {
    START:
        push    ebp             // store base ptr contents
        mov     ebp, esp        // estblish stack frame
        push    ebx             // save register
        push    edx             // save register
        pushfd                  // save flags
        
        mov     ebx, [ebp+8]    // init val1 to 1st param
        mov     eax, [ebp+12]   // init val2 to 2nd param
        
        cmp     eax ebx         // val1 == val2 ?
        je      DONE            // we are done, else cont w/ process
        jl      BEG_PROCESS     // val1 < val2 ? then skip swap, else go swap
        xchg    eax, ebx        // swap val & val2
        
    BEG_PROCESS:
        cdq                     // prepare val1 as remainder
        idiv    ebx             // div val2 by val1
        mov     eax, ebx        // set new dividend to result
        mov     ebx, edx        // set set val2 to remainder
        test    ebx, ebx        // remainder != 0 ?
        jnz     BEG_PROCESS     // yes, divide again, else we found gcd
        
    DONE:
        popfd                   // restore flags
        pop     edx             // restore reg
        pop     ebx             // restore reg
        mov     esp, ebp        // est stack ptr back to base ptr
        pop     ebp             // restore base ptr
        
        ret                     // return to calling code
    }
}

int main() {
    
    // Data Abstraction
    int val1, val2      // stores the 2 values to calculate GCD
    int valueGCD        // store GCD of 2 numbers
    
    // User Input
    /* prompt user for 2 values to calc GCD */
    std::cout << "input 2 values: ";
    cin >> val1 >> val2;
    
    // Data Processing & Output
    
    /* Call AL function to find GCD */
    valueGCD = asmGCD(val1, val2);
    
    /* display GCD to user */
    std::cout << "GCD(" << val1 << ", " << val2 << ") = " << valueGCD
              << std::endl;
    
    return 0;
}5``

/*
 FileName:
 Author: Owen Murphy
 Assingment Title:
 Assignment Description: Taking a string from user, calls AL func to determine
    wheter stirng has a lower case alpha char
 Due Date: 06-29-2020
 Date Created: 06-29-2020
 Date Last Modified: 06-29-2020
 */

/*
 Data Abstraction:
    MAX stores the max length of user string
    userString stores the string
    hasLower is set if string has a lower case alpha char
 Input:
    prompt user for string
 Process:
    Call AL function. Function traverses through each char determinin if there
        is a lower case alpha. If there is, it sets hasLower.
 Output:
    Display whether the string has a lower case alpha char
 Assumptions:
    It is assumed that the user inputs valid input
    It is assumed the user only want to know if there is a lower case alpha char
 */

#include <iostream>         // cin, cout
#include <string>           // .getline()

const short MAX = 80;       // max length of string

void __declspec(naked) asmHasLower(char[], bool&)
{
    __asm
    {
    START:
        push    ebp             // store base ptr contents
        mov     ebp, esp        // estblish stack frame
        push    ebx             // save register
        push    edx             // save register
        push    eax             // save register
        push    ecx             // save register
        pushfd                  // save flags
        
        mov     ebx, [ebp+8]    // est ptr to begArray
        mov     ecx, [ebp+12]   // est ptr to hasLower
        
    BEG_PROCESS:
        mov     al, [ebx]       // store curChar in scratch
        cmp     al, '\0'        // curChar == '\0'
        je      DONE            // yes we are done, else cont
        
        cmp     al, 'a'         // curChar < 'a' ?
        jb      NEXT_CHAR       // if so jmp to move to next char
        cmp     al, 'z'         // curChar > 'z' ?
        ja      NEXT_CHAR       // if so, jmp to move to next char
        move    [ecx], 1b       // else set has hasLower to true
        jmp     DONE            // jmp, we are done
        
    NEXT_CHAR:
        inc     ebx             // move to next char in array
        jmp     BEG_PROCESS     // jmp back up to process again
        
    DONE:
        popfd                   // restore flags
        pop     ecx             // restore register
        pop     eax             // restore reg
        pop     edx             // restore reg
        pop     ebx             // restore reg
        mov     esp, ebp        // est stack ptr back to base ptr
        pop     ebp             // restore base ptr
        
        ret                     // return to calling code
    }
}

int main() {
    
    // Data Abstraction
    char userString[MAX];       // holds string from user
    bool hasLower = false;      // true if has lower case, o.w. false
    
    // User Input
    /* prompt user for string */
    std::cout << "Enter string to evalaute: ";
    std::cin.getline(userString, MAX - 1);
    
    // Data Processing & Output
    
    /* Call AL function to determine if string has lower or not */
    asmHasLower(userString, asmHasLower);
    
    /* display the results to user */
    if (asmHasLower) {
        std::cout << "\n\nThe string has a lower case alpha\n";
    } else {
        std::cout << "\n\nThe string does not have a lower case alpha\n";
    }
    
    return 0;
}

/*
 FileName:
 Author: Owen Murphy
 Assingment Title:
 Assignment Description: with array of values, length of array, from user,
    the program calls AL function to do selection sort on array. Displays
    results
 Due Date: 06-29-2020
 Date Created: 06-29-2020
 Date Last Modified: 06-29-2020
 
 NOTE: I am pushing each individual so I know which registers will be used
 */

/*
 Data Abstraction:
    MAX holds max capacity of array
    myArray holds values from input
    size holds size of array indicated by user
 Input:
    prompt user for the size of the array
    prompt user to populate array
 Process:
    Call AL func. Function implements the SelectionSort as indicated by the
        desing in "Introduction to 80x86 Assembly Language and Computer
        Architecture" 3rd edition by Richard Detmer.
 Output:
    display the array to user before and after the sort
 Assumptions:
    It is assumed that the input is valid from user
    It is assuemd the user only wants to sort the numbers
 */

#include <iostream>         // cin, cout

const short MAX = 10000;       // max capacity of array

void __declspec(naked) asmSelectionSort(int[], short)
{
    __asm
    {
    START:
        push    ebp             // store base ptr contents
        mov     ebp, esp        // estblish stack frame
        push    ebx             // save register
        push    edx             // save register
        push    eax             // save register
        push    ecx             // save register
        push    edi             // save register
        push    esi             // save register
        pushfd                  // save flags
    
        mov     esi, [ebp+8]    // est ptr to begArray (esi)
        mov     ecx, [ebp+12]   // init nbrElts to len of array (ecx)
        sub     edx, edx        // init pos to 0
        inc     edx             // init pos to 1 (edx)
    
    FIRST_FOR:
        dec     ecx             // for comparison to "nbrElts - 1"
        cmp     ecx, ecx        // pos > "nbrElts - 1" ?
        jg      END_FOR1        // yes, then done, else cont w/ process
        inc     ecx             // restore back to "nbrElts"
        mov     ebx, edx        // init smallSpot to pos (ebx)
        mov     eax, esi[4*edx] // init smallValue to value at pos
        
        
    SEC_FOR:
        mov     edi, edx        // init i to pos
        inc     edi             // init i to pos + 1
        cmp     edi, ecx        // i > "nbrElts" ?
        jg      END_FOR2        // yes, then exit inner loop, else cont w/ inner
        cmp     esi[4*edi], eax // currVal >= smallValue ?
        jge     SEC_FOR2        // if so, skip to end loop
        mov     ebx, edi        // set smallSpot to i
        mov     eax, esi[4*edi] // set smallValue to value at i
        jmp     SEC_FOR         // repeat
        
    END_FOR2:
        push    esi[4*edx]      // store value at pos in temp
        pop     esi[4*ebx]      // mov temp val to index smallSpot
        mov     esi[4*edx],eax  // move smallVal to index pos in array
        jmp     FIRST_FOR       // repeat process
        
    END_FOR1:
        
        popfd                   // restore flags
        pop     esi             // restore reg
        pop     edi             // restore reg
        pop     ecx             // restore reg
        pop     eax             // restore reg
        pop     edx             // restore reg
        pop     ebx             // restore reg
        mov     esp, ebp        // est stack ptr back to base ptr
        pop     ebp             // restore base ptr
        
        ret                     // return to calling code
    }
}

int main() {
    
    // Data Abstraction
    int myArray[MAX];           // stores values from input
    short size;                 // stores size of array
    
    // User Input
    /* prompt user for the size of array */
    do {
        std::cout << "Enter size, 1 <= size <= 1000: ";
        std::cin >> size;
        
        /* display error if value is not in range */
        if (size < 1 || size > 1000) {
            std::cout << "Error, value not within range\n";
        }
    } while (size < 1 || size > 1000);
    
    /* prompt user for values to populate array */
    for (short i = 0; i < size; i++) {
        std::cout << "Value " << i + 1 << ": ";
        std::cin >> myArray[i];
    }
    
    // Data Processing & Output
    /* Display array before */
    std::cout << "array BEFORE:\n";
    for (short i = 0; i < size; i++) {
        std::cout << myArray[i] << " ";
    }
    std::cout << std::endl;
    
    /* Call AL function to sort array */
    asmSelectionSort(myArray, size);
    
    /* display array after sort */
    std::cout << "array AFTER:\n";
    for (short i = 0; i < size; i++) {
        std::cout << myArray[i] << " ";
    }
    std::cout << std::endl;
    
    return 0;
}




/*
 FileName:
 Author: Owen Murphy
 Assingment Title:
 Assignment Description: w/ size of array and values in array input by user,
    the program calls AL func and returns the number of odd values in the array
    Displays the result to user
 Due Date: 06-29-2020
 Date Created: 06-29-2020
 Date Last Modified: 06-29-2020
 */

/*
 Data Abstraction:
    MAX is max capacity of array
    myArray stores the values the user input
    size is the number of values in array
    numOdds store the number of odd integers in array
 Input:
    prompt user for size of array, following the values to put in array
 Process:
    Call AL functio to count number of odds in array. A set bit0 in the
        binary form fo the number indicates odd
 Output:
    Displays the values to the user
 Assumptions:
    It is assumed that size of array is >= 1, thus no need for loop guard jecxz
    It is assumed user input valid input
    It is assumed user only wants to cound numOdd integers in array
 */


#include <iostream>         // cin, cout

const short MAX = 1000;     // max capacity of array

short __declspec(naked) asmNumOddInts(int[], short)
{
    __asm
    {
    START:
        push    ebp             // store base ptr contents
        mov     ebp, esp        // estblish stack frame
        push    ebx             // save register
        push    edx             // save register
        push    eax             // save register
        push    ecx             // save register
        pushfd                  // save flags
        
        mov     ebx, [ebp+8]    // est ptr to beg of array
        sub     eax, eax        // init countOdd to 0
        mov     ecx, [ebp+12]   // init CD ctr to size
        
    BEG_PROCESS:
        test    [ebx], 1b       // bit0 != 1 ?
        jz      NEXT_VAL        // if so, skip to move, else cont
        inc     eax             // inc countOdd
        loop
        
    NEXT_VAL:
        add     ebx, 4          // move to next value in array
        loop    BEG_PROCESS     // CD ctr != 0 ? if so, process next value
                                // else we are done
    DONE:
        popfd                   // restore flags
        pop     ecx             // restore register
        pop     eax             // restore reg
        pop     edx             // restore reg
        pop     ebx             // restore reg
        mov     esp, ebp        // est stack ptr back to base ptr
        pop     ebp             // restore base ptr
        
        ret                     // return to calling code
    }
}

int main() {
    
    // Data Abstraction
    int myArray[MAX];       // store values from user input
    short size;             // size of array indicated by user
    short numOdds;          // stores number of odd ints
    
    // User Input
    /* prompt user for size of array 1 <= size <= 1000 */
    do {
        std::cout << "enter length of array 1 <= size <= 1000\n";
        std::cin >> size;
        
        /* display error if value not within range */
        if ( size < 1 || size > 1000 ) {
            std::cout << "Error, value not with in range\n";
        }
    } while ( size < 1 || size > 1000 );
    
    /* prompt user for values in array*/
    std::cout << "Enter values in array\n";
    for ( short i = 0; i < size; i++ ) {
        std::cout << "\nValue " << i + 1 << ": ";
        std::cin >> myArray[i];
    }
    
    // Data Processing & Output
    
    /* Call AL function to count odds in array */
    numOdds = asmNumOddInts(myArray, size);
    
    /* display results */
    std::cout << "The number of odd integers in array is: " << numOdds;
    std::cout << std::endl;
    
    return 0;
}


