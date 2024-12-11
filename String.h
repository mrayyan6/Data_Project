#pragma once
#include <iostream>
#include <climits>
using namespace std;
#pragma once

class String
{
public:
    char* data;
    int length;
    String(int n = 200)
    {
        data = new char[n + 1];
        for (int i = 0; i < n; i++)
        {
            data[i] = '\0';
        }
        data[n] = '\0';
        length = n;
    }
    // initializes the string with constant c-string
    String(const char* str)
    {
        int l = 0;
        while (str[l] != '\0')
        {
            l++;
        }
        data = new char[l + 1];
        for (int i = 0; i < l; i++)
        {
            data[i] = str[i];
        }
        data[l] = '\0';
        length = l;
    }
    // copy constructor to initialize the string from the existing string
    String(const String& other)
    {
        int len = other.getLength();
        data = new char[len + 1];
        for (int i = 0; i < len; i++)
        {
            data[i] = other.data[i];
        }
        data[len] = '\0';
        length = len;
    }
    //Sub-script Operators
    // returns the character at index [x]
    const char operator[](int i) const
    {
        int length = 0;
        while (data[length] != '\0')
        {
            length++;
        }
        if (i >= 0)
        {
            return data[i];
        }
        else
        {
            int reverseIndex = length + i;
            if (reverseIndex >= 0 && reverseIndex < length)
            {
                return data[reverseIndex];
            }
            else
            {
                return '\0';
            }
        }
    }
    // Arithmetic Operators
     // appends a String at the end of the String
    String operator+(const String& str)
    {
        int len1 = getLength();
        int len2 = str.getLength();
        int len = len1 + len2;
        char* temp = new char[len + 1];
        for (int i = 0; i < len1; i++)
        {
            temp[i] = data[i];
        }
        for (int i = len1, j = 0; i < len; j++, i++)
        {
            temp[i] = str.data[j];
        }
        temp[len] = '\0';
        data = temp;
        length = len;
        return *this;
    }
    // appends a char at the end of the String
    String operator+(const char& str)
    {
        int len1 = 1;
        int len2 = 0;
        while (data[len2] != '\0')
        {
            len2++;
        }
        int len = 1 + len2;
        char* temp = new char[len + 1];
        for (int i = 0; i < len2; i++)
        {
            temp[i] = data[i];
        }
        temp[len - 1] = str;
        temp[len] = '\0';
        data = temp;
        length = len;
        /*data[length++] = str;
        data[length] = '\0';*/
        return *this;
    }
    // Appends a String at the end of the String
    String operator+(const char* str)
    {
        int len1 = getLength(), len2 = 0;
        while (str[len2] != '\0')
        {
            len2++;
        }
        int len = len1 + len2;
        /*if (len < 200)
        {
            for (int i = 0; i < len2; i++)
            {
                data[len1++] = str[i];
            }
            data[len1] = '\0';
            return *this;
        }*/
        char* temp = new char[len + 1];
        for (int i = 0; i < len1; i++)
        {
            temp[i] = data[i];
        }
        for (int i = len1, j = 0; i < len; j++, i++)
        {
            temp[i] = str[j];
        }
        temp[len] = '\0';
        data = temp;
        length = len;
        return *this;
    }
    // Appends number at the end of the String
    String operator+(int n)
    {
        int len1 = getLength();
        int len2 = 0;
        int temp = n;
        if (temp == 0)
        {
            len2++;
        }
        while (temp != 0)
        {
            temp = temp / 10;
            len2++;
        }
        int len = len1 + len2;
        char* temp1 = new char[len + 1];
        for (int i = 0; i < len1 || data[i] != '\0'; i++)
        {
            temp1[i] = data[i];
        }
        int i = len - 1;
        if (n == 0)
        {
            temp1[i] = n % 10 + '0';
        }
        while (n != 0)
        {
            temp1[i] = n % 10 + '0';
            n = n / 10;
            i--;
        }
        temp1[len] = '\0';
        data = temp1;
        length = len;
        return *this;
    }
    // Removes the substr from the String
    String operator-(const String& substr)
    {
        int len1 = getLength();
        int len2 = substr.getLength();
        int len = len1 - len2;
        char* temp = new char[len1 + 1];
        for (int i = 0; i < len1; i++)
        {
            temp[i] = data[i];
        }
        temp[len1] = '\0';
        for (int i = 0; i < len1; i++)
        {
            if (temp[i] == substr.data[0])
            {
                int j = 0;
                for (j = 0; j < len2; j++)
                {
                    if (temp[i + j] != substr.data[j])
                    {
                        break;
                    }
                }
                if (j == len2)
                {
                    for (int k = 0, l = i; k < len2; l++, k++, i++)
                    {
                        temp[l] = '\0';
                    }
                    break;
                }
            }
            else
            {
                temp[i] = data[i];
            }
        }
        temp[len1] = '\0';
        int  x = 0;
        len = 0;
        for (int i = 0; i < len1; i++)
        {
            if (temp[i] != '\0')
            {
                len++;
            }
        }
        char* temp1 = new char[len + 1];
        for (int i = 0; i < len1; i++)
        {
            if (temp[i] == '\0')
            {
                x++;
            }
            else if (temp[i] != '\0')
            {
                temp1[i - x] = temp[i];
            }
        }
        temp1[len] = '\0';
        length = len;
        data = temp1;
        return *this;
    }
    // Removes all occurrences of a character from the String
    String operator-(const char& str)
    {
        int len1 = getLength(), len2 = 0, x = 0, y = 0;
        for (int i = 0; i < len1; i++)
        {
            if (data[i] == str)
            {
                x++;
            }
        }
        int len = len1 - x;
        char* temp = new char[len + 1];
        x = 0;
        for (int i = 0; i < len1; i++)
        {
            if (data[i] == str)
            {
                x++;
            }
            else if (data[i] != str)
            {
                temp[i - x] = data[i];
            }
        }
        temp[len] = '\0';
        data = temp;
        length = len;
        return *this;
    }
    // Removes the c-string from the String
    String operator-(const char* str)
    {
        int len1 = getLength();
        int len2 = 0;
        while (str[len2] != '\0')
        {
            len2++;
        }
        int len = len1 - len2;
        char* temp = new char[len1 + 1];
        for (int i = 0; i < len1; i++)
        {
            temp[i] = data[i];
        }
        temp[len1] = '\0';
        for (int i = 0; i < len1; i++)
        {
            if (temp[i] == str[0])
            {
                int j = 0;
                for (j = 0; j < len2; j++)
                {
                    if (temp[i + j] != str[j])
                    {
                        break;
                    }
                }
                if (j == len2)
                {
                    for (int k = 0, l = i; k < len2; l++, k++, i++)
                    {
                        temp[l] = '\0';
                    }
                }
            }
            else
            {
                temp[i] = data[i];
            }
        }
        temp[len1] = '\0';
        int  x = 0;
        len = 0;
        for (int i = 0; i < len1; i++)
        {
            if (temp[i] != '\0')
            {
                len++;
            }
        }
        char* temp1 = new char[len + 1];
        for (int i = 0; i < len1; i++)
        {
            if (temp[i] == '\0')
            {
                x++;
            }
            else if (temp[i] != '\0')
            {
                temp1[i - x] = temp[i];
            }
        }
        temp1[len] = '\0';
        length = len;
        data = temp1;
        return *this;
    }
    // Assignment Operators
    // Copies one String to another
    String& operator=(const String& other)
    {
        int len = other.getLength();
        data = new char[len + 1];
        for (int i = 0; i < len; i++)
        {
            data[i] = other.data[i];
        }
        data[len] = '\0';
        length = len;
        return *this;
    }
    // Copies one c-string to another
    String& operator=(char* str)
    {
        int len = 0;
        while (str[len] != '\0')
        {
            len++;
        }
        data = new char[len + 1];
        for (int i = 0; i < len; i++)
        {
            data[i] = str[i];
        }
        data[len] = '\0';
        length = len;
        return *this;
    }
    // Logical Operators
    // Returns true if two Strings are equal
    bool operator==(const String& other) const
    {
        int len1 = length;
        int len2 = other.length;
        if (len1 != len2) {
            return false;
        }
        for (int i = 0; i < len1; i++)
        {
            if (data[i] != other.data[i])
            {
                return false;
            }
        }
        return true;
    }
    // Returns true if the c-string is equal to the String
    bool operator==(const char* str) const
    {
        int len1 = getLength();
        int len2 = 0;
        while (str[len2] != '\0')
        {
            len2++;
        }
        if (len1 != len2) {
            return false;
        }
        for (int i = 0; i < len1; i++)
        {
            if (data[i] != str[i])
            {
                return false;
            }
        }
        return true;
    }
    // Returns true if two Strings are not equal
    bool operator!=(const String& other) const
    {
        int len1 = getLength();
        int len2 = other.getLength();
        if (len1 != len2)
        {
            return true;
        }
        for (int i = 0; i < len1; i++)
        {
            if (data[i] != other.data[i])
            {
                return true;
            }
        }
        return false;
    }
    // Returns true if the c-string is not equal to the String
    bool operator!=(const char* str) const
    {
        int len1 = length;
        int len2 = 0;
        while (str[len2] != '\0')
        {
            len2++;
        }
        if (len1 != len2)
        {
            return true;
        }
        for (int i = 0; i < len1; i++)
        {
            if (data[i] != str[i])
            {
                return true;
            }
        }
        return false;
    }
    bool operator<(const char* str)
    {
        int a = 0;
        while (data[a] != '\0' && str[a] != '\0')
        {
            if (data[a] != str[a])
            {
                break;
            }
            a++;
        }
        if (data[a] < str[a])
        {
            return true;
        }
        else
        {
            return false;
        }
    }
    bool operator>(const char* str)
    {
        int a = 0;
        while (data[a] != '\0' && str[a] != '\0')
        {
            if (data[a] != str[a])
            {
                break;
            }
            a++;
        }
        if (data[a] > str[a])
        {
            return true;
        }
        else
        {
            return false;
        }
    }
    bool operator<(const String& str)
    {
        if (getLength() < str.getLength())
        {
            return true;
        }
        else if (getLength() > str.getLength())
        {
            return false;
        }
        int a = 0;
        while (data[a] != '\0' && str.data[a] != '\0')
        {
            if (data[a] != str.data[a])
            {
                break;
            }
            a++;
        }
        if (data[a] < str.data[a])
        {
            return true;
        }
        else
        {
            return false;
        }
    }
    bool operator>(const String& str)
    {
        if (getLength() > str.getLength())
        {
            return true;
        }
        else if (getLength() < str.getLength())
        {
            return false;
        }
        int a = 0;
        while (data[a] != '\0' && str.data[a] != '\0')
        {
            if (data[a] != str.data[a])
            {
                break;
            }
            a++;
        }
        if (data[a] > str.data[a])
        {
            return true;
        }
        else
        {
            return false;
        }
    }
    // Boolean Not Operator
    // Returns true if the String is empty
    bool operator!()
    {
        if (data[0] == '\0')
            length = 0;
        if (length == 0)
        {
            return true;
        }
        else
        {
            return false;
        }
    }
    // Function-Call Operators
    // Returns the first index of the character being searched
    int operator()(char c) const
    {
        int len = length;
        for (int i = 0; i < len; i++)
        {
            if (data[i] == c)
            {
                return i;
            }
        }
        return -1;
    }
    // Returns the first index of the String being searched
    int operator()(const String& str) const
    {
        int len1 = length;
        int len2 = str.length;
        for (int i = 0; i < len1; i++)
        {
            if (data[i] == str.data[0])
            {
                int j = 0;
                for (j = 0; j < len2; j++)
                {
                    if (data[i + j] != str.data[j])
                    {
                        break;
                    }
                }
                if (j == len2)
                {
                    return i;
                }
            }
        }
        return -1;
    }
    // Returns the index of the c-string being searched
    int operator()(const char* str) const
    {
        int len1 = length;
        int len2 = 0;
        while (str[len2] != '\0')
        {
            len2++;
        }
        for (int i = 0; i < len1; i++)
        {
            if (data[i] == str[0])
            {
                int j = 0;
                for (j = 0; j < len2; j++)
                {
                    if (data[i + j] != str[j])
                    {
                        break;
                    }
                }
                if (j == len2)
                {
                    return i;
                }
            }
        }
        return -1;
    }
    int getLength() const
    {
        int len = 0;
        for (int i = 0; data[i] != '\0'; i++)
        {
            len++;
        }
        return len;
    }
    // Conversion Operator
    // Returns the length of the String
    /*operator int() const
    {
        int len = length;
        return len;
    }*/
    char operator[](int i)
    {
        return data[i];
    }
    void remove(String*& ptr, int count, int lim = 0)
    {
        if (!check(*this, ptr, count))
        {
            return;
        }
        String b = *this;
        int a;
		int c1 = 0;
        while (true)
        {
            a = (b)(ptr[0]);
            if (a == -1)
            {
                break;
            }
            while (b.data[a] != '\n' && a >= 0)
            {
                a--;
            }
            String c = b;
            store(c, a + 1);
            if (check(c, ptr, count) == false)
            {
                b - c;
            }
            else
            {
                c1++;
                del(b, a + 1, *this);
				if (c1 == lim)
				{
					break;
				}
            }
        }
        /*for (int i = 0; i < getLength(); i++)
        {
            if (data[i] == '\n' && data[i + 1] == '\n')
            {
                
            }
        }*/
    }
    void del(String& a, int b, String& e)
    {
        String d;
        int c = 0;
        while (a.data[b] != '\n' && a.data[b] != '\0')
        {
            d.data[c++] = a.data[b++];
        }
        d.data[c] = '\0';
        e - d;
        a - d;
    }
    bool check(String& b, String*& ptr, int count)
    {
        for (int i = 0; i < count; i++)
        {
            if ((b)(ptr[i]) == -1)
            {
                return false;
            }
        }
        return true;
    }
    void store(String& ptr, int a)
    {
        String b;
        int c = 0;
        while (ptr.data[a] != '\n' && ptr.data[a] != '\0')
        {
            b.data[c++] = ptr.data[a++];
        }
        ptr.length = c;
        ptr = b;
    }
    void freeString(String& str)
    {
        if (str.data)
            delete[] str.data; // Free the allocated memory
        str.data = nullptr; // Set the pointer to null
        str.length = 0; // Reset the length to 0
    }
    void update(String& a, String& b, String& c)
    {
        while (true)
        {
            int a1 = a(b);
            if (a1 == -1)
            {
                return;
            }
            int len = a.getLength() + c.getLength() - b.getLength();
            String d;
            int c1 = 0;
            while (c1 < a1)
            {
                d + a.data[c1++];
            }
            for (int i = 0; i < c.getLength(); i++)
            {
                d + c.data[i];
            }
			for (int i = a1 + b.getLength(); i < a.getLength(); i++)
			{
				d + a.data[i];
			}
            a = d;  
        }
    }
    // Destructor
    ~String()
    {
        //delete[] data;
        data = NULL;
        length = 0;
    }
    // Friend Function Definitions
    // Outputs the String to the stream
    friend std::ostream& operator<<(std::ostream& output, const String& str);
    // Inputs the String from the stream
    friend std::istream& operator>>(std::istream& input, String& str);

};
// Friend Function Definitions
std::ostream& operator<<(std::ostream& output, const String& str)
{
    if (str.data != NULL)
        output << str.data;
    return output;
}
istream& operator>>(istream& input, String& str)
{
    int size = 200;
    char* temp = new char[size];
    input.clear();
    input.getline(temp, size);
    //input.ignore(numeric_limits<streamsize>::max(), '\n');

    int len = 0;
    while (temp[len] != '\0')
    {
        len++;
    }
    //delete[] str.data;
    str.data = nullptr;
    str.data = new char[len + 1];
    for (int i = 0; i < len; ++i)
    {
        str.data[i] = temp[i];
    }
    str.data[len] = '\0';
    str.length = len;
    delete[] temp;
    return input;
}
