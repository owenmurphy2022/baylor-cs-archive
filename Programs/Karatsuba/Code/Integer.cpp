/*
 * file: Integer.cpp
 * author: Owen Murphy
 * assignment title: Big Integer Multiplication
 * assignment description: implements the karatsuba algorithm to computer a
 *  multiplication expression.
 * due date: September 11, 2020
 * date created: September 1, 2020
 * date last modified: September 11, 200
 */

#include "Integer.hpp"

Integer::Integer(int cap) {
    this->cap = cap;
    this->size = 0;

    this->num = new int[this->cap];
}

Integer::Integer(Integer *n) {
    this->size = n->getSize();
    this->cap = this->size * 2;
    this->num = new int[this->cap];

    for (int i = 0; i < this->size; i++) {
        this->num[i] = (*n)[i];
    }
}

Integer::~Integer() {
    delete [] this->num;
}

void Integer::print(ostream &out) {
    for (int i = 0; i < this->size; i++) {
        out << this->num[i];
    }
    out << endl;
}

void Integer::resize() {
    if (this->size >= this->cap) {
        this->cap *= 2;

        int *temp = new int[this->cap];

        for (int i = 0; i < this->size; i++) {
            temp[i] = this->num[i];
        }
        delete [] this->num;
        this->num = temp;
    }
}

int Integer::getSize() {
    return this->size;
}

void Integer::convertToInt(string str) {

    /* convert string of numbers to actual numbers */
    for(int i = 0; i < str.size(); i++, this->size++) {

        resize();

        this->num[i] = str[i] - '0';
    }
}

int Integer::operator[](int n) {
    //try {
    cout << "\nn: " << n;
    cout << "\nsize: " << this->getSize() << endl;
        if (n < this->size) {
            return this->num[n];
        }
    //    } else {
    //        throw n + " !< " + this->getSize();
    //    }
    ///} catch (...) {

}

void Integer::append(int n) {
    resize();

    this->num[size++] = n;
}

void Integer::reverse() {

    if (this->num[this->size - 1] == 0 && this->size > 1) {
        this->size--;
    }

    for (int low = 0, high = this->size - 1; low < high; low++, high--) {
        swap(this->num[low], this->num[high]);
    }
}

void Integer::shiftLeft(int n) {

    for (int i = 0; i < n; i++, this->size++) {
        resize();

        this->num[i + this->size] = 0;
    }
}

void Integer::padZero(int n) {
    if (n > this->size) {
        int diff = n - this->size;
        this->size = 0;
        int *array = new int[n];

        /* padding with zeroes */
        while (this->size < diff) {
            array[this->size++] = 0;
        }

        /* filling rest of array */
        int i = 0;
        while (this->size < n) {
            array[this->size] = this->num[i++];
            this->size++;
        }

        delete [] this->num;
        this->num = array;
        array = nullptr;
    }
}

int findNonDigit(string str) {
    bool found = false;
    int i = -1;

    /* */
    for (i = 0; i < str.length() && !found; i++) {
        if (!isdigit(str[i])) {
            found = true;
        }
    }

    return i;
}

int findDigit(string str) {
    int i;

    for (i = 0; i < str.length() && !isdigit(str[i]); i++);

    return i;
}

bool findTwoInt(Integer *n1, Integer *n2, string str) {
    bool neg, neg1 = false, neg2 = false;
    int ndx, ndx1;
    string strTemp, str1, str2;

    /* find first negative sign if one exists */
    ndx = findDigit(str);

    /* extract ascii values before integers start, if none exist, it returns
       substring of first char number */
    strTemp = str.substr(0, ndx);

    /* set new string */
    str = str.substr(ndx);

    /* find if '-' sign exists */
    ndx = strTemp.find('-');

    /* if exists, then set negative to true */
    if (ndx != string::npos) {
        neg1 = true;
    }

    /* find the '*' sign; ndx holds index of position of first non-digit values between
       the 2 integers*/
    ndx = findNonDigit(str);

    /* initialize first first operand */
    str1 = str.substr(0, ndx - 1);

    /* set rest of string to be parsed */
    strTemp = str.substr(ndx - 1);

    /* find the index for start of second number */
    ndx1 = findDigit(strTemp);

    /* initialize second operand */
    str2 = strTemp.substr(ndx1);

    /* strTemp stores the space between the two operands */
    strTemp = strTemp.substr(ndx, ndx1 -1);

    /* find if '-' on 2nd operand */
    ndx = strTemp.find('-');

    /* if exists, then set 2nd neg to true */
    if (ndx != string::npos) {
        neg2 = true;
    }

    neg = neg1 != neg2;

    /* convert the strings to array of integers, each digit it's own index */
    n1->convertToInt(str1);
    n2->convertToInt(str2);

    return neg;

}

Integer *karatsuba(Integer *num1, Integer *num2) {


    if (num1->getSize() == 1 || num2->getSize() == 1) {

        Integer *newA = nullptr;

        newA = multArrays(num1, num2);

        return newA;

    } else {

        /* find max size of the two */
        int n = max(num1->getSize(), num2->getSize());

        /* pad either number with zeros if different lengths */
        num1->padZero(n);
        num2->padZero(n);

        /* calculate the dividing line of the integer */
        int nBy2 = n / 2;

        /* if odd # of digits, then want 'a' and 'c' to contain the greater #
         * digits */
        if (n % 2 == 1) {
            nBy2++;
        }

        /* declare new arrays and set them to their respective value */
        Integer *a = getArray(num1, 0, nBy2);
        Integer *b = getArray(num1, nBy2, num1->getSize());
        Integer *c = getArray(num2, 0, nBy2);
        Integer *d = getArray(num2, nBy2, num2->getSize());

        /* set back to original number of odd % digits  */
        if (n % 2 == 1) {
            nBy2--;
        }

        /* recursively compute ac */
        Integer *ac = nullptr;
        ac = karatsuba(a, c);

        /* recursively computer bd */
        Integer *bd = nullptr;
        bd = karatsuba(b, d);

        /* compute a+b  */
        Integer *a_plus_b = nullptr;
        a_plus_b = addArray(a, b);

        /* computer c+d */
        Integer *c_plus_d = nullptr;
        c_plus_d = addArray(c, d);

        /* find max of the two integers 'a+b' and 'c+d' */
        n = max(a_plus_b->getSize(), c_plus_d->getSize());
        a_plus_b->padZero(n);
        c_plus_d->padZero(n);
        Integer *ab_cd = nullptr;

        /* computer ad+bc */
        Integer *ad_plus_bc = nullptr;
        ad_plus_bc = calc3rdMult(ab_cd, ac, bd);

        /* computer K(#, #) */
        Integer *prod = nullptr;
        prod = calcFormula(ac, ad_plus_bc, bd, nBy2);

        return prod;
    }
}

Integer *multArrays(Integer *num1, Integer *num2) {

    int number = (*num1)[0] * (*num2)[0];
    auto *array = new Integer(4);

    while (number > 0) {
        array->append(number % 10);
        number /= 10;
    }
    if (array->getSize() == 0) {
        array->append(0);
    }

    array->reverse();

    return array;
}

Integer *calc3rdMult(Integer *n1, Integer *n2, Integer *n3) {

    Integer *retInt = nullptr;

    /* calculate (1) - (2) */
    retInt = subArray(n1, n2);

    /* calculate (1) - (2) - (3) */
    retInt = subArray(retInt, n3);

    return retInt;
}

Integer *calcFormula(Integer *n1, Integer *n2, Integer *n3, int n) {
    Integer *newArray;

    n1->shiftLeft(n * 2);
    n2->shiftLeft(n);

    newArray = addArray(n1, n2);

    newArray = addArray(newArray, n3);

    return newArray;
}

Integer *addArray(Integer *n1, Integer *n2) {
    int i = n1->getSize() - 1; // index n1 array
    int j = n2->getSize() - 1; // index n2 array
    auto *retArray = new Integer(i + j + 5);

    int carry = 0;  // store carry
    int temp;       // used for storage


    /* add arrays */
    while (i >= 0 && j >= 0) {

        /* store the value */
        temp = ((*n1)[i--] + (*n2)[j--] + carry);

        /* add value to new array */
        retArray->append(temp % 10);

        /* calculate carry */
        carry = temp / 10;
    }

    /* add rest of first array if some left */
    while (i >= 0) {

        /* store the value */
        temp = ((*n1)[i--] + carry);

        /* add value to new array */
        retArray->append(temp % 10);

        /* calculate carry */
        carry = temp / 10;
    }

    /* add rest of 2nd array if some left */
    while (j >= 0) {

        /* store the value */
        temp = ((*n2)[j--] + carry);

        /* add value to new array */
        retArray->append(temp % 10);

        /* calculate carry */
        carry = temp / 10;
    }

    if (carry > 0) {
        retArray->append(carry);
    }

    /* reverse array */
    retArray->reverse();

    return retArray;
}

string getInput(istream &in, ostream &out) {
    string str;

    cout << "Enter 2 numbers to be multiplied:\n";
    getline(in, str);

    return str;
}

Integer *subArray(Integer *n1, Integer *n2) {

    int i = n1->getSize() - 1;
    int j = n2->getSize() - 1;
    int borrow = 0;
    int temp;

    auto *retArray = new Integer(i + j + 5);

    while (i >= 0 && j >= 0) {

        temp = (*n1)[i--] - borrow;

        borrow = 0;

        if (((*n2)[j]) > temp) {
            borrow++;
            temp += 10;
        }
        retArray->append((temp - (*n2)[j--]));

    }

    while (i >= 0) {

        temp = (*n1)[i--] - borrow;

        retArray->append(temp);

        borrow = 0;
    }

    while (j >= 0) {

        temp = (*n2)[j--] - borrow;

        retArray->append(temp);

        borrow = 0;
    }

    /* reversing array */
    retArray->reverse();

    return retArray;
}

Integer *getArray(Integer *n, int s1, int s2) {
    Integer *array = new Integer(s2 - s1 + 5);

    for (int i = s1; i < s2; i++) {
        array->append((*n)[i]);
    }

    return array;
}