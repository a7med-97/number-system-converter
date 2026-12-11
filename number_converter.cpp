// =============================================================
//  Number System Converter
//  CS101 - Introduction to Computer Systems
//  Horus University - Egypt | Faculty of Artificial Intelligence
//
//  Converts a number between Decimal, Binary, Octal and
//  Hexadecimal, and can show the steps of the conversion.
// =============================================================

#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

const string DIGITS = "0123456789ABCDEF";   // digit symbols for bases up to 16
const long long INVALID   = -1;             // error code: wrong digit
const long long TOO_LARGE = -2;             // error code: number does not fit
const long long MAX_VALUE = 1000000000000000000LL;   // 10^18 (safe limit)

// Returns the name of a number system
string baseName(int base) {
    if (base == 2)  return "Binary";
    if (base == 8)  return "Octal";
    if (base == 10) return "Decimal";
    return "Hexadecimal";
}

// Returns the value of one digit character, or -1 if it is not a digit
int digitValue(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    return -1;
}

// ---------- Any base  ->  Decimal  (positional value) ----------
// result = result * base + digit   for every digit (left to right)
long long toDecimal(string num, int base) {
    if (num.empty()) return INVALID;
    long long result = 0;
    for (int i = 0; i < (int)num.length(); i++) {
        int value = digitValue(num[i]);
        if (value == -1 || value >= base) return INVALID;   // e.g. "2" in binary
        if (result > (MAX_VALUE - value) / base) return TOO_LARGE;
        result = result * base + value;
    }
    return result;
}

// ---------- Decimal  ->  Any base  (repeated division) ----------
// keep dividing by the base; the remainders (read backwards) are the answer
string fromDecimal(long long num, int base) {
    if (num == 0) return "0";
    string result = "";
    while (num > 0) {
        result += DIGITS[num % base];   // remainder = next digit
        num /= base;
    }
    reverse(result.begin(), result.end());
    return result;
}

// Shows how a number is changed to decimal, e.g. 9C = 9x16^1 + 12x16^0 = 156
void showToDecimalSteps(string num, int base) {
    int n = (int)num.length();
    cout << "  " << num << " (" << baseName(base) << ") = ";
    for (int i = 0; i < n; i++) {
        cout << digitValue(num[i]) << "x" << base << "^" << (n - 1 - i);
        if (i < n - 1) cout << " + ";
    }
    cout << " = " << toDecimal(num, base) << "\n";
}

// Shows the division table used to change a decimal number to a base
void showDivisionSteps(long long num, int base) {
    cout << "\n  " << num << " to " << baseName(base) << " (divide by " << base << "):\n";
    if (num == 0) { cout << "  0 -> 0\n"; return; }
    while (num > 0) {
        cout << "  " << num << " / " << base << " = " << num / base
             << "   remainder " << DIGITS[num % base] << "\n";
        num /= base;
    }
    cout << "  Read the remainders from bottom to top.\n";
}

// Reads the whole line and makes sure it is a menu number from 0 to 4
int readChoice() {
    string line;
    while (true) {
        cout << "Your choice: ";
        if (!getline(cin, line)) return 0;            // end of input -> exit
        if (line.length() == 1 && line[0] >= '0' && line[0] <= '4')
            return line[0] - '0';
        cout << "Invalid choice. Please enter a number from 0 to 4.\n";
    }
}

int main() {
    int bases[] = {10, 2, 8, 16};

    while (true) {
        cout << "\n========== Number System Converter ==========\n";
        cout << "What is the system of your number?\n";
        cout << "  1. Decimal      (base 10)\n";
        cout << "  2. Binary       (base 2)\n";
        cout << "  3. Octal        (base 8)\n";
        cout << "  4. Hexadecimal  (base 16)\n";
        cout << "  0. Exit\n";

        int choice = readChoice();
        if (choice == 0) break;
        int base = bases[choice - 1];

        string input;
        cout << "Enter the " << baseName(base) << " number: ";
        if (!getline(cin, input)) break;

        long long decimal = toDecimal(input, base);
        if (decimal == INVALID) {
            cout << "Error: \"" << input << "\" is not a valid " << baseName(base) << " number.\n";
            continue;
        }
        if (decimal == TOO_LARGE) {
            cout << "Error: the number is too large (limit is 10^18).\n";
            continue;
        }

        cout << "\n--------------- Results ---------------\n";
        cout << "  Decimal     : " << decimal << "\n";
        cout << "  Binary      : " << fromDecimal(decimal, 2) << "\n";
        cout << "  Octal       : " << fromDecimal(decimal, 8) << "\n";
        cout << "  Hexadecimal : " << fromDecimal(decimal, 16) << "\n";

        cout << "\nShow the steps? (y/n): ";
        string answer;
        if (!getline(cin, answer)) break;
        if (answer == "y" || answer == "Y") {
            cout << "\n--------------- Steps ---------------\n";
            if (base != 10) showToDecimalSteps(input, base);
            int targets[] = {2, 8, 16};
            for (int i = 0; i < 3; i++)
                if (targets[i] != base) showDivisionSteps(decimal, targets[i]);
        }
    }

    cout << "Goodbye!\n";
    return 0;
}
