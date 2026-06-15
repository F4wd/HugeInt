//#include <iostream>
//#include "HugeInteger.h"
//
//using namespace std;
//
//bool isPositiveNumber(const string& str) {
//    if (str.empty()) return false;
//    for (char c : str) {
//        if (!isdigit(c)) return false;
//    }
//    return true;
//}
//
//void menu() {
//    cout << "\nHugeInteger Calculator\n";
//    cout << "1. Addition (+)\n";
//    cout << "2. Subtraction (-)\n";
//    cout << "3. Compare numbers (>, <, ==)\n";
//    cout << "4. Increment/Decrement (++, --)\n";
//    cout << "5. Multiplication (*)\n";
//    cout << "6. Division (/)\n";
//    cout << "7. Modulus (%)\n";
//    cout << "8. Exit\n";
//    cout << "Enter your choice: ";
//}
//
//int main() {
//    int choice;
//    bool running = true;
//    string input;
//    HugeInteger num1, num2;
//
//    while (running) {
//        menu();
//        cin >> choice;
//
//        switch (choice) {
//        case 1: { // Addition
//            cout << "Enter first positive number: ";
//            cin >> num1;
//            cout << "Enter second positive number: ";
//            cin >> num2;
//            HugeInteger result = num1 + num2;
//            cout << "Result of addition: " << result << endl;
//            break;
//        }
//        case 2: { // Subtraction
//            cout << "Enter first positive number: ";
//            cin >> num1;
//            cout << "Enter second positive number: ";
//            cin >> num2;
//            if (num1 < num2) {
//                cout << "Error: First number must be greater than or equal to second number.\n";
//            }
//            else {
//                HugeInteger result = num1 - num2;
//                cout << "Result of subtraction: " << result << endl;
//            }
//            break;
//        }
//        case 3: { // Comparison
//            cout << "Enter first positive number: ";
//            cin >> num1;
//            cout << "Enter second positive number: ";
//            cin >> num2;
//            if (num1 > num2) {
//                cout << "First number is greater than second number.\n";
//            }
//            else if (num1 < num2) {
//                cout << "First number is less than second number.\n";
//            }
//            else {
//                cout << "Both numbers are equal.\n";
//            }
//            break;
//        }
//        case 4: { // Increment/Decrement
//            HugeInteger num;
//            cout << "Enter a positive number: ";
//            cin >> num;
//            cout << "Original number: " << num << endl;
//            HugeInteger incNum = num;
//            incNum++;
//            cout << "After increment (++): " << incNum << endl;
//            HugeInteger decNum = num;
//            HugeInteger zero(1, 0);
//            if (!(decNum == zero)) {
//                decNum--;
//                cout << "After decrement (--): " << decNum << endl;
//            }
//            else {
//                cout << "Cannot decrement zero.\n";
//            }
//            break;
//        }
//        case 5: { // Multiplication
//            cout << "Enter first positive number: ";
//            cin >> num1;
//            cout << "Enter second positive number: ";
//            cin >> num2;
//            HugeInteger result = num1 * num2;
//            cout << "Product of multiplication: " << result << endl;
//            break;
//        }
//        case 6: { // Division
//            cout << "Enter first positive number: ";
//            cin >> num1;
//            cout << "Enter second positive number: ";
//            cin >> num2;
//            HugeInteger result = num1 / num2;
//            cout << "Result of division: " << result << endl;
//            break;
//        }
//        case 7: { // Modulus
//            cout << "Enter first positive number: ";
//            cin >> num1;
//            cout << "Enter second positive number: ";
//            cin >> num2;
//            HugeInteger result = num1 % num2;
//            cout << "Result of modulus: " << result << endl;
//            break;
//        }
//        case 8: // Exit
//            running = false;
//            break;
//        default:
//            cout << "Invalid choice. Please try again.\n";
//            break;
//        }
//
//        system("pause");
//        system("cls");
//    }
//
//    return 0;
//}
#include <iostream>
#include "HugeInteger.h"
#include "HugeFraction.h"

using namespace std;

int main()
{
    HugeInteger num1, den1, num2, den2;

    cout << "Enter numerator for first fraction: ";
    cin >> num1;
    cout << "Enter denominator for first fraction: ";
    cin >> den1;

    cout << "Enter numerator for second fraction: ";
    cin >> num2;
    cout << "Enter denominator for second fraction: ";
    cin >> den2;

    HugeFraction frac1(num1, den1);
    HugeFraction frac2(num2, den2);

    cout << "First Fraction: " << num1 << "/" << den1 << endl;
    cout << "Second Fraction: " << num2 << "/" << den2 << endl;

    HugeFraction sum = frac1 + frac2;
    HugeFraction diff = frac1 - frac2;
    HugeFraction prod = frac1 * frac2;
    HugeFraction quot = frac1 / frac2;

    cout << "Sum: " << sum.getNum() << "/" << sum.getDen() << endl;
    cout << "Difference: " << diff.getNum() << "/" << diff.getDen() << endl;
    cout << "Product: " << prod.getNum() << "/" << prod.getDen() << endl;
    cout << "Quotient: " << quot.getNum() << "/" << quot.getDen() << endl;

    return 0;
}
