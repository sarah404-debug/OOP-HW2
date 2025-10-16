#include "BigNum.cpp"
#include <iostream>
#include <fstream>
using namespace std;


int main(){
    string num1 = "49999999999";
    string num2 =  "1";
    BigNum big1(num1);
    BigNum big2(num2);
    cout << "Example 1" << endl;
    cout << "num1 = " << num1 << endl;
    cout << "num2 = " << num2 << endl;
    cout << "Addition: ";
    BigNum sum = big1.add(big2);
    sum.print();
    cout << "Subtraction: ";
    BigNum diff = big1.subtract(big2);
    diff.print();
    cout << "Multiplication: ";
    BigNum prod = big1.multiply(big2);
    prod.print();
    cout << "Div: ";
    BigNum quotient = big1.div(big2);
    quotient.print();
    cout << "Mod: ";
    BigNum remainder = big1.mod(big2);
    remainder.print();


    cout << "\nExample 2" << endl;
    BigNum big3;
    big3.inputFromFile("test1.txt");
    big3.printToFile("output1.txt");
   
    return 0;
}



