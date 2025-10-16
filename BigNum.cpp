#include "BigNum.h"
#include <iostream>
#include <fstream>
#include <algorithm>
using namespace std;

//-----------------PRIVATE HELPER FUNCTIONS-----------------

void BigNum :: removeLeadingZeros() {
    int i = 0;
    while (i < digits.size() - 1 && digits[i] == '0') {
        i++;
    }
    string newDigits = "";
    for (int j = i; j < digits.size(); j++) {
        newDigits += digits[j];
    }
    digits = newDigits;

    if (digits == "0") {
        isNegative = false;
    }
}

void BigNum :: clear() {
    digits = "0";
    isNegative = false;
}

// helper: add two positive numbers (as strings)
string addStrings(string a, string b) {
    string result = "";
    int carry = 0;
    int i = a.size() - 1;
    int j = b.size() - 1;

    while (i >= 0 || j >= 0 || carry) {
        int sum = carry;
        if (i >= 0) {
            sum += stoi(string(1, a[i--]));
        }
        if (j >= 0) {
            sum += stoi(string(1, b[j--]));
        }
        result += to_string(sum % 10);  // add rightmost digit
        carry = sum / 10;               // update carry
    }

    reverse(result.begin(), result.end()); // fix order
    return result;
}


// helper: subtract b from a (assuming a >= b)
string subtractStrings(string a, string b) {
    string result = "";
    int i = a.size() - 1;
    int j = b.size() - 1;
    int borrow = 0;

    while (i >= 0) {
        int digitA = stoi(string(1, a[i--]));        // take digit from a, then i--
        int digitB = 0;
        if (j >= 0) {
            digitB = stoi(string(1, b[j--])); // take digit from b if present, then j--
        }

        int diff = digitA - borrow - digitB;
        if (diff < 0) {
            diff += 10;
            borrow = 1;
        } else {
            borrow = 0;
        }

        result.insert(result.begin(), char(diff + '0'));
    }

    // remove leading zeros but keep one digit
    int k = 0;
    while (k < result.size() - 1 && result[k] == '0') {
        k++;
    }
    return result.substr(k);
}


// helper: multiply two positive numbers
string multiplyStrings(string a, string b) {
    int n = a.size(), m = b.size();
    string res(n + m, '0');

    for (int i = n - 1; i >= 0; i--) {
        int carry = 0;
        for (int j = m - 1; j >= 0; j--) {
            int sum = (a[i] - '0') * (b[j] - '0') + (res[i + j + 1] - '0') + carry;
            res[i + j + 1] = (sum % 10) + '0';
            carry = sum / 10;
        }
        res[i] = ((res[i] - '0') + carry) + '0';
    }

    int k = 0;
    while (k < res.size() - 1 && res[k] == '0') k++;
    return res.substr(k);
}

// helper: compare absolute values
int compareAbs(string a, string b) {
    if (a.size() > b.size()) return 1;
    if (a.size() < b.size()) return -1;
    if (a == b) return 0;
    return (a > b) ? 1 : -1;
}

//-----------------CONSTRUCTORS & DESTRUCTOR-----------------

BigNum :: BigNum() {
    digits = "0";
    isNegative = false;
}

BigNum :: BigNum(const BigNum& bigNum) {
    digits = bigNum.digits;
    isNegative = bigNum.isNegative;
}

BigNum :: BigNum(const std::string& bigStr) {
    if (bigStr.empty()) {
        digits = "0";
        isNegative = false;
    } else {
        if (bigStr[0] == '-') {
            isNegative = true;
            digits = bigStr.substr(1);
        } else {
            isNegative = false;
            digits = bigStr;
        }
    }
    removeLeadingZeros();
}

BigNum :: BigNum(const int num) {
    if (num < 0) {
        isNegative = true;
        digits = to_string(-num);
    } else {
        isNegative = false;
        digits = to_string(num);
    }
    removeLeadingZeros();
}

BigNum :: ~BigNum() {
    digits = "0";
    isNegative = false;
}

//-----------------INPUT/OUTPUT OPERATIONS-----------------

void BigNum :: input() {
    clear();
    cout << "Enter number: ";
    string s;
    cin >> s;
    BigNum temp(s);
    digits = temp.digits;
    isNegative = temp.isNegative;
}

void BigNum :: print() {
    string formatted = digits;
    int pos = formatted.size() - 3;
    while (pos > 0) {
        formatted.insert(pos, ",");
        pos -= 3;
    }
    if (isNegative && digits != "0") {
        cout << "-";
    }
    cout << formatted << endl;
}

void BigNum :: inputFromFile(const std::string& fileName) {
    clear();
    ifstream inFile(fileName);
    if (!inFile) {
        cout << "Error opening file for reading: " << fileName << endl;
        return;
    }
    string s;
    inFile >> s;
    inFile.close();
    BigNum temp(s);
    digits = temp.digits;
    isNegative = temp.isNegative;
}

void BigNum :: printToFile(const std::string& fileName) {
    ofstream outFile(fileName);
    if (!outFile) {
        cout << "Error opening file for writing: " << fileName << endl;
        return;
    }
    if (isNegative && digits != "0") {
        outFile << "-";
    }
    outFile << digits << endl;
    outFile.close();
}

//-----------------INITIALIZATION/ASSIGNMENT OPERATIONS-----------------

void BigNum :: copy(const BigNum& bigNum) {
    digits = bigNum.digits;
    isNegative = bigNum.isNegative;
}

void BigNum :: operator=(const BigNum& bigNum) {
    if (&bigNum == this) return;
    digits = bigNum.digits;
    isNegative = bigNum.isNegative;
}

void BigNum :: zerofy() {
    digits = "0";
    isNegative = false;
}

//-----------------ARITHMETIC OPERATIONS: ADDITION-----------------

void BigNum :: increment() {
    BigNum one(1);
    BigNum result = add(one);
    digits = result.digits;
    isNegative = result.isNegative;
}

BigNum BigNum :: add(const BigNum& bigNum) {
    BigNum result;
    if (isNegative == bigNum.isNegative) {
        result.digits = addStrings(digits, bigNum.digits);
        result.isNegative = isNegative;
    } else {
        int cmp = compareAbs(digits, bigNum.digits);
        if (cmp == 0) {
            result.digits = "0";
            result.isNegative = false;
        } else if (cmp > 0) {
            result.digits = subtractStrings(digits, bigNum.digits);
            result.isNegative = isNegative;
        } else {
            result.digits = subtractStrings(bigNum.digits, digits);
            result.isNegative = bigNum.isNegative;
        }
    }
    result.removeLeadingZeros();
    return result;
}

BigNum BigNum :: add(const int num) {
    BigNum temp(num);
    return add(temp);
}

void BigNum :: compoundAdd(const BigNum& bigNum) {
    BigNum result = add(bigNum);
    digits = result.digits;
    isNegative = result.isNegative;
}

void BigNum :: compoundAdd(const int num) {
    BigNum temp(num);
    BigNum result = add(temp);
    digits = result.digits;
    isNegative = result.isNegative;
}

//-----------------ARITHMETIC OPERATIONS: SUBTRACTION-----------------

void BigNum :: decrement() {
    BigNum one(1);
    BigNum result = subtract(one);
    digits = result.digits;
    isNegative = result.isNegative;
}

BigNum BigNum :: subtract(const BigNum& bigNum) {
    BigNum result;
    if (isNegative != bigNum.isNegative) {
        result.digits = addStrings(digits, bigNum.digits);
        result.isNegative = isNegative;
    } else {
        int cmp = compareAbs(digits, bigNum.digits);
        if (cmp == 0) {
            result.digits = "0";
            result.isNegative = false;
        } else if (cmp > 0) {
            result.digits = subtractStrings(digits, bigNum.digits);
            result.isNegative = isNegative;
        } else {
            result.digits = subtractStrings(bigNum.digits, digits);
            result.isNegative = !isNegative;
        }
    }
    result.removeLeadingZeros();
    return result;
}

BigNum BigNum :: subtract(const int num) {
    BigNum temp(num);
    return subtract(temp);
}

void BigNum :: compoundSubtract(const BigNum& bigNum) {
    BigNum result = subtract(bigNum);
    digits = result.digits;
    isNegative = result.isNegative;
}

void BigNum :: compoundSubtract(const int num) {
    BigNum temp(num);
    BigNum result = subtract(temp);
    digits = result.digits;
    isNegative = result.isNegative;
}

//-----------------ARITHMETIC OPERATIONS: MULTIPLICATION & DIVISION-----------------

BigNum BigNum :: multiply(const BigNum& bigNum) {
    BigNum result;
    result.digits = multiplyStrings(digits, bigNum.digits);
    result.isNegative = (isNegative != bigNum.isNegative) && (result.digits != "0");
    result.removeLeadingZeros();
    return result;
}

BigNum BigNum :: div(const BigNum& bigNum) {
    if (bigNum.digits == "0") {
        cout << "Invalid operation" << endl;
        BigNum zero(0);
        return zero;
    }

    BigNum dividend(digits);
    dividend.isNegative = isNegative;

    BigNum divisor(bigNum.digits);
    divisor.isNegative = bigNum.isNegative;

    dividend.isNegative = false;
    divisor.isNegative = false;

    if (compareAbs(dividend.digits, divisor.digits) < 0) {
        BigNum zero(0);
        return zero;
    }

    string quotient = "";
    string current = "";

    for (int i = 0; i < dividend.digits.size(); i++) {
        current += dividend.digits[i];
        BigNum tempA(current);
        int count = 0;
        while (compareAbs(tempA.digits, divisor.digits) >= 0) {
            tempA.digits = subtractStrings(tempA.digits, divisor.digits);
            count++;
        }
        current = tempA.digits;
        quotient += (count + '0');
    }

    BigNum result(quotient);
    result.isNegative = (isNegative != bigNum.isNegative) && (result.digits != "0");
    result.removeLeadingZeros();
    return result;
}

BigNum BigNum :: mod(const BigNum& bigNum) {
    if (bigNum.digits == "0") {
        cout << "Invalid operation" << endl;
        BigNum zero(0);
        return zero;
    }
    BigNum q = div(bigNum);
    BigNum tempDivisor = bigNum;
    BigNum product = tempDivisor.multiply(q);
    BigNum remainder = subtract(product);
    remainder.isNegative = false;
    remainder.removeLeadingZeros();
    return remainder;
}

//-----------------COMPARISON OPERATIONS-----------------

bool BigNum :: equals(const BigNum& bigNum) {
    return digits == bigNum.digits && isNegative == bigNum.isNegative;
}

bool BigNum :: notEquals(const BigNum& bigNum) {
    return !equals(bigNum);
}

bool BigNum :: lessThan(const BigNum& bigNum) {
    if (isNegative != bigNum.isNegative){
        return isNegative;
    }
    int cmp = compareAbs(digits, bigNum.digits);
    if (!isNegative){
        return cmp < 0;
    }
    return cmp > 0;
}

bool BigNum :: greaterThan(const BigNum& bigNum) {
    if (equals(bigNum)) return false;
    return !lessThan(bigNum);
}
