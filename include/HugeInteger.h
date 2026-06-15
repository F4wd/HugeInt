#include <iostream>
#include <vector>
#include<fstream>
using namespace std;

#pragma once
class HugeInteger
{
private:
    vector<int> Ds; // dynamic array of digits
    bool isNeg;
    HugeInteger ADDQuantityWise(const HugeInteger& H2) const
    {
        //assume left sided is greater ,obj.addquantywise(H2) tou obj bara hoga
        //obj k size +1 ki hugeinteger
        int carry = 0;
        HugeInteger result(this->Ds.size() + 1,0);
        result.isNeg = this->isNeg;
        for (int i = 0;i < result.Ds.size();i++)
        {
            result[i] = ((*this)[i] + H2[i] + carry) %10;
            carry= ((*this)[i] + H2[i] + carry) / 10;
            
        }
        result.trim();
        return result;
    }
    HugeInteger SUBQuantityWise(const HugeInteger& H2) const
    {
        
        HugeInteger result(this->Ds.size(), 0);
        int borrow = 0;

        for (int i = 0; i < result.Ds.size(); i++)
        {
            int sub = ((*this)[i] -  H2[i]  - borrow);

            if (sub < 0)
            {
                sub += 10;
                borrow = 1;
            }
            else
            {
                borrow = 0;
            }

            result[i] = sub;
        }
        result.trim();
        return result;
    }
    bool LessThanQuantityWise(const HugeInteger& H2) const
    {
        if (this->Ds.size() > H2.Ds.size())
            return false;
        if (this->Ds.size() < H2.Ds.size())
            return true;
        for (int i = this->Ds.size() - 1; i >= 0;i--)
        {
            if ((*this)[i] > H2[i])
                return false;
            if ((*this)[i] < H2[i])
                return true;
        }
        return false;
    }
    bool GreaterThanQuantityWise(const HugeInteger& H2) const
    {
        return H2.LessThanQuantityWise(*this);
    }
    bool EqualQuantityWise(const HugeInteger& H2) const
    {
        return (!GreaterThanQuantityWise(H2) && !LessThanQuantityWise(H2));
    }
    int& ithDigit(int i)
    {
        int x = -1;
        if (i < 0 || i >= Ds.size())
            return x;
        return ((*this)[i]);
       // return this->Ds.at(i);
    }
public:
    HugeInteger():isNeg{0}
    {
        Ds.push_back(0);
    }
    HugeInteger(int size,int x):isNeg{0}
    {
        Ds.resize(size, {x});
    }
    int operator [] (int i)const
    {
        if (i < Ds.size())
            return Ds[i];
        return 0;
    }
    int& operator [] (int i)
    {
        return Ds[i];
    }
   

    void trim()
    {
        int count = 0;
        for (int i = Ds.size() - 1;Ds[i] == 0 && i>=0;i--)
        {
            count++;
        }
        Ds.resize(Ds.size() - count);
    }
    HugeInteger(ifstream& rdr)
    {
        string D;
        rdr >> D;
        if (D[0] == '-' || D[0] == '+')//-29 or +992
        {
            if (D[0] == '-')
            {
                isNeg = true;
            }
            else
                isNeg = false;
            D.erase(D.begin());
        }
        else
            isNeg = false;//992
        Ds.resize(D.length());
        for (int i = D.length() -1; i >= 0; i--)
        {
            Ds[D.length() - 1 - i] = D[i] - '0'; 
        }
    }
    friend ostream& operator<<(ostream&,const HugeInteger obj)
    {
        if (obj.isNeg)
            cout << "-";
        for (int i = 0;i < obj.Ds.size();i++)
        {
            cout << obj[obj.Ds.size() - 1 - i] << " ";
        }
        return cout;
    }
    friend istream& operator>>(istream& , HugeInteger& obj)
    {
        string D;
        cout << "write the stream of numbers(avoid spaces):\n";
        cin >> D; 
        obj.Ds.clear();
        obj.isNeg = false;
        if (D[0] == '-' || D[0] == '+')//-29 or +992
        {
            if (D[0] == '-')
            {
                obj.isNeg = true;
            }
            else
               obj.isNeg = false;
            D.erase(D.begin());
        }
        else
            obj.isNeg = false;
        obj.Ds.resize(D.size());
        for (int i = D.size() - 1; i >= 0; i--)
        {
            obj.Ds[D.length() - 1 - i] = D[i] - '0'; 
        }

        return cin;
    }
    /*void print()
    {
        trim();
        for (int i = 0;i < Ds.size();i++)
        {
            cout << Ds[Ds.size() - 1 - i];
        }
        cout<<endl;
    }*/
    HugeInteger operator++()
    {
        HugeInteger R(1, 1);
        return this->ADDQuantityWise(R);
    }
    HugeInteger& operator++(int)
    {
        HugeInteger temp = *this; 
        HugeInteger R(1, 1);
        *this = this->ADDQuantityWise(R); 
        return temp; 
    }


    HugeInteger operator+(const HugeInteger& H2)
    {
        //scenarios like signs will be added, unlike signs will be subtracted,or jo bara hoga uska sign jaega
        HugeInteger result;
        //this+H2
        if (!this->isNeg && !H2.isNeg)
        {
            result = this->ADDQuantityWise(H2);
            return result;
        }
        //-this-H2;
        else if (this->isNeg && H2.isNeg)
        {
            result = this->ADDQuantityWise(H2);
            return result;
        }
        //this-H2 or -this+H2
        result = this->SUBQuantityWise(H2);
        result.isNeg = ((*this > H2) ? this->isNeg : H2.isNeg);
        return result;
    }
    bool operator <(const HugeInteger R)
    {
        return this->LessThanQuantityWise(R);
    }
    bool operator <=(const HugeInteger R)
    {
        return (this->LessThanQuantityWise(R) || this->EqualQuantityWise(R));
    }
    bool operator >(const HugeInteger R)
    {
        return this->GreaterThanQuantityWise(R);
    }
    bool operator >=(const HugeInteger R)
    {
        return (this->GreaterThanQuantityWise(R) || this->EqualQuantityWise(R));
    }
    bool operator==(const HugeInteger R)
    {
        return this->EqualQuantityWise(R);
    }
    bool operator !=(const HugeInteger& H2)
    {
        return !(*this == H2);
    }

    HugeInteger operator+=(const HugeInteger& H2)
    {
        //this=this+H2;
        *this = this->ADDQuantityWise(H2);
        return *this;
    }


    HugeInteger operator--()
    {
        HugeInteger R(1, 1);
        return this->SUBQuantityWise(R);
    }
    HugeInteger& operator--(int)
    {
        HugeInteger temp = *this;
        HugeInteger R(1, 1);
        *this = this->SUBQuantityWise(R);
        //--(*this);
        return temp;
    }


    HugeInteger operator-(const HugeInteger& H2)
    {
        //A-(+B),-A-(+B)
        
        HugeInteger result;
        //this-(+H2)
        //19-(+5)=14
        if (!this->isNeg && !H2.isNeg)
        {
            result = this->SUBQuantityWise(H2);
            return result;
        }
        //-19-(+5)=24
        else if (this->isNeg && !H2.isNeg)
        {
            result = this->ADDQuantityWise(H2);
            result.isNeg = ((*this > H2) ? this->isNeg : H2.isNeg);
            return result;
        }
        //19-(-5)=24
        else if (!this->isNeg && H2.isNeg)
        {
            result = this->ADDQuantityWise(H2);
            result.isNeg = ((*this > H2) ? this->isNeg : H2.isNeg);
            return result;
        }
        //-19-(-6)
        else if (this->isNeg && H2.isNeg)
        {
            result = this->SUBQuantityWise(H2);
            result.isNeg = ((*this > H2) ? this->isNeg : H2.isNeg);
            return result;
        }
      
        //19-(+5)=14
        result = this->SUBQuantityWise(H2);
        return result;
    }
    HugeInteger operator-=(const HugeInteger& H2)
    {
        //this=this-H2;
        *this = this->SUBQuantityWise(H2);
        return *this;
    }

    HugeInteger zero_return() const
    {
        return HugeInteger(1, 0);
    }

    HugeInteger one_return() const
    {
       
        return HugeInteger(1, 1);
    }
    HugeInteger two_return()
    {
        return HugeInteger(1, 2);
    }
    HugeInteger operator*(const HugeInteger& H) const
    {

        //scenarios 
        //-9*-9 9*9 9*-9
        HugeInteger tempthis = *this;
        HugeInteger tempthis1 = *this;
        HugeInteger tempH = H;
        HugeInteger counter = one_return();
        if (tempthis == zero_return() or tempH == zero_return())
        {
            return zero_return();
        }
        while (counter+counter<tempH)
        {
            counter += counter;
            tempthis += tempthis;
        }
        while (counter != tempH)
        {
            tempthis += tempthis1;
            counter++;
        }
        //-9*-9 9*-9 -9*9
        if (this->isNeg)
        {
            if (H.isNeg)
            {
                tempthis.isNeg = false;
            }
            else
            {
                tempthis.isNeg = true;
            }
        }
        //9*-9 9*9
        if (!this->isNeg)
        {
            if (H.isNeg)
            {
                tempthis.isNeg = true;
            }
            else
            {
                tempthis.isNeg = false;
            }
        }

        return tempthis;
    }
    HugeInteger operator*= (const HugeInteger& H2)
    {
        *this = *this * H2;
        return *this;
    }
    HugeInteger operator/(const HugeInteger& divisor) const
    {
        HugeInteger quotient = one_return();
        HugeInteger div = divisor;
        HugeInteger tdiv = divisor;
        HugeInteger N1 = *this;
        if ((N1.Ds.size()==1 && N1<div))
        {
            return zero_return();
        }
        if (N1 == zero_return() or div == zero_return())
        {
            return zero_return();
        }
        while (div<=N1)
        {
            div += tdiv;
            quotient++;
        }
        quotient--;
        if (this->isNeg)
        {
            if (divisor.isNeg)
            {
                quotient.isNeg = false;
            }
            else
            {
                quotient.isNeg = true;
            }
        }
        
        if (!this->isNeg)
        {
            if (divisor.isNeg)
            {
                quotient.isNeg = true;
            }
            else
            {
                quotient.isNeg = false;
            }
        }
        return quotient;
    }
    HugeInteger operator/= (const HugeInteger& H2)
    {
        *this = *this / H2;
        return *this;
    }
    HugeInteger operator%(const HugeInteger& divisor) const
    {
        HugeInteger thisC = *this;
        HugeInteger DivC = divisor;
        HugeInteger div = thisC / DivC;
        if (thisC == (div * DivC))
            return zero_return();
        else
            return thisC - (div * DivC);
    }
    HugeInteger ten_return()
    {
        return HugeInteger(1, 10);
    }
};

