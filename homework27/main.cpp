#include <iostream>
#include "DynamicArray.h"
#include "String.h"
using namespace std;

int main() {
    cout << "----------Operator * /----------" << endl;
    String a = "Microsoft", b = "Windows", c;
    c = a * b;
    cout << "\na * b: " << c.c_str() << endl << endl;
    c = a / b;
    cout << "a / b: " << c.c_str() << endl << endl;

    cout << "----------Move string-----------" << endl;
    String s1(String("velo"));
    cout << "\nAfter move constructor:" << endl;
    cout << "s1 = " << s1.c_str() << endl << endl;

    String s2("siped");
    s2 = (String&&)s1;
    cout << "After move assignment:" << endl;
    cout << "s2 = " << s2.c_str() << endl << endl;
    //cout << "s1 = " << s1.c_str() << endl; не вызовется, объект перемещён

    cout << "--------Move dynamic Arr--------" << endl;
    DynamicArray arr1(10);
    arr1 += 42; arr1 += 7; arr1 += 88; 
    arr1 += 15; arr1 += 63; arr1 += 29; 
    arr1 += 91; arr1 += 54; arr1 += 36;

    DynamicArray arr2((DynamicArray&&)arr1);
    cout << "\nAfter move constructor:" << endl;
    cout << "arr2 = ";
    arr2.print();
    cout << endl;

    DynamicArray arr3;
    arr3 = (DynamicArray&&)arr2;
    cout << "After move assignment:" << endl;
    cout << "arr3 = ";
    arr3.print();
    /*cout << "arr2 = ";
    arr2.print(); не вызовется, объект перемещён*/
}