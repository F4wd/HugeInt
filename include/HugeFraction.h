
#pragma once
#include <iostream>
#include "HugeInteger.h"

using namespace std;

class HugeFraction
{
private:
    HugeInteger numerator;
    HugeInteger denominator;

    HugeInteger gcd(HugeInteger a, HugeInteger b) const
    {
        if (a < a.zero_return()) 
            a = a-a-a;
        if (b < b.zero_return())
            b = b-b-b;

        while (!(b == b.zero_return()))
        {
            HugeInteger temp = b;
            b = a % b;
            a = temp;
        }
        return a;
    }

    void reduce()
    {
        if (numerator == numerator.zero_return())
        {
            denominator = denominator.one_return();
            return;
        }

        HugeInteger divisor = gcd(numerator, denominator);
        if (!(divisor == divisor.one_return()))
        {
            numerator = numerator / divisor;
            denominator = denominator / divisor;
        }
    }

public:
    HugeFraction()
    {
        numerator = numerator.zero_return();
        denominator = denominator.one_return();
    }

    HugeFraction(const HugeInteger& num, const HugeInteger& den)
    {
        HugeInteger d = den;
        if (d == den.zero_return())
        {
            cerr << "Error: Division by zero in HugeFraction constructor" << endl;
            numerator = numerator.zero_return();
            denominator = denominator.one_return();  
        }
        else
        {
            numerator = num;
            denominator = den;
            reduce();
        }
    }

    HugeFraction operator+(const HugeFraction& other) const
    {
        HugeInteger newNum = (numerator * other.denominator) + (other.numerator * denominator);
        HugeInteger newDen = denominator * other.denominator;
        return HugeFraction(newNum, newDen);
    }

    HugeFraction operator-(const HugeFraction& other) const
    {
        HugeInteger newNum = (numerator * other.denominator) - (other.numerator * denominator);
        HugeInteger newDen = denominator * other.denominator;
        return HugeFraction(newNum, newDen);
    }

    HugeFraction operator*(const HugeFraction& other) const
    {
        HugeInteger newNum = numerator * other.numerator;
        HugeInteger newDen = denominator * other.denominator;
        return HugeFraction(newNum, newDen);
    }

    HugeFraction operator/(const HugeFraction& other) const
    {
        HugeInteger o = other.numerator;
        if (o == other.numerator.zero_return())
        {
            cerr << "Error: Division by zero in HugeFraction division" << endl;
            return HugeFraction(numerator.zero_return(), denominator.one_return());
        }
        HugeInteger newNum = numerator * other.denominator;
        HugeInteger newDen = denominator * other.numerator;
        return HugeFraction(newNum, newDen);
    }

    HugeFraction& operator+=(const HugeFraction& other)
    {
        *this = *this + other;
        return *this;
    }

    HugeFraction& operator-=(const HugeFraction& other)
    {
        *this = *this - other;
        return *this;
    }

    HugeFraction& operator*=(const HugeFraction& other)
    {
        *this = *this * other;
        return *this;
    }

    HugeFraction& operator/=(const HugeFraction& other)
    {
        *this = *this / other;
        return *this;
    }

    bool operator==(const HugeFraction& other) const
    {
        HugeInteger n = numerator;
        HugeInteger d = denominator;
        return (n == other.numerator) && (d == other.denominator);
    }

    bool operator!=(const HugeFraction& other) const
    {
        return !(*this == other);
    }

    bool operator<(const HugeFraction& other) const
    {
        return (numerator * other.denominator) < (other.numerator * denominator);
    }

    bool operator<=(const HugeFraction& other) const
    {
        return (*this < other) || (*this == other);
    }

    HugeInteger getNum() const
    {
        return numerator; 
    }
    HugeInteger getDen() const
    { 
        return denominator;
    }
};
