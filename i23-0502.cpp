/*
i23-0502 M.Rayyan
i23-0684 M.Zaeem
i23-0756 M.Abdullah Masood
*/

#pragma once
#pragma comment(lib, "advapi32.lib") // Required for CryptoAPI

#include <windows.h>
#include <wincrypt.h>
#include <iostream>
#include <climits>
#include <windows.h>
#include <wincrypt.h>
#include <fstream>
#include <filesystem>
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
        if (!data)
            return 0;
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

#include <iostream>
#pragma comment(lib, "advapi32.lib") // Required for CryptoAPI

void computeSHA256(const char* data, size_t dataLen, char* outputHash)
{
    HCRYPTPROV hProv = 0;
    HCRYPTHASH hHash = 0;
    unsigned char hash[32]; // SHA-256 outputs 256 bits = 32 bytes
    DWORD hashLen = 32;

    // Acquire a cryptographic provider context
    if (!CryptAcquireContext(&hProv, NULL, NULL, PROV_RSA_AES, CRYPT_VERIFYCONTEXT))
    {
        std::cerr << "Error acquiring cryptographic context." << std::endl;
        return;
    }

    // Create a hash object
    if (!CryptCreateHash(hProv, CALG_SHA_256, 0, 0, &hHash))
    {
        std::cerr << "Error creating hash object." << std::endl;
        CryptReleaseContext(hProv, 0);
        return;
    }

    // Hash the data
    if (!CryptHashData(hHash, reinterpret_cast<const unsigned char*>(data), dataLen, 0))
    {
        std::cerr << "Error hashing data." << std::endl;
        CryptDestroyHash(hHash);
        CryptReleaseContext(hProv, 0);
        return;
    }

    // Retrieve the hash value
    if (!CryptGetHashParam(hHash, HP_HASHVAL, hash, &hashLen, 0))
    {
        std::cerr << "Error retrieving hash value." << std::endl;
        CryptDestroyHash(hHash);
        CryptReleaseContext(hProv, 0);
        return;
    }

    // Convert the hash to a hex string
    const char hexDigits[] = "0123456789abcdef";
    for (DWORD i = 0; i < hashLen; ++i) {
        outputHash[i * 2] = hexDigits[(hash[i] >> 4) & 0xF];
        outputHash[i * 2 + 1] = hexDigits[hash[i] & 0xF];
    }
    outputHash[hashLen * 2] = '\0'; // Null-terminate the string

    // Clean up
    CryptDestroyHash(hHash);
    CryptReleaseContext(hProv, 0);
}

int inshash(const char* arr)//instructor hash
{
    int sum = 1;
    int i = 0;
    while (arr[i] != '\0')
    {
        if (arr[i] == 29)
        {
            break;
        }
        sum = (sum * arr[i]) % 29;
        i++;
    }
    return sum;
}

class merkle
{
public:
    int count = 1;
    int size;
    bool rbt;
    bool ins;
    String first;
    void makeMerkle(String& root, int treesize, bool r, bool in = true)//root, size, true = redblack, true = SHA256
    {
        rbt = r;
        ins = in;
        size = treesize + 1;
        inorderhash(root);
        if (first.length >= 1)
        {
            char output[65]; // 64 chars for hash + 1 for null terminator
            computeHash(first.data, first.length, output);
            String b;
            b + size;
            b + "hash.txt";
            String a;
            a + (count - 1);
            a + "hash.txt";
            ofstream f1(b.data, ios::app);
            f1 << output << endl << a << endl << "nullptr" << endl;
            f1.close();
            first.freeString(first);
            size++;
        }
        maketree();
    }
    void maketree()
    {
        int start = size;
        while (count < size - 2)
        {
            if (count == start)
            {
                start = size;
            }
            String h, h2;
            String a;
            a + count;
            a + "hash.txt";
            fstream f;
            f.open(a.data, ios::in); // lc reading
            f >> h;
            f.close();

            String b;
            b + (count + 1);
            b + "hash.txt";
            f.open(b.data, ios::in); // rc reading
            f >> h2;
            f.close();
            if (count + 1 != start)
                h + h2;
            char outputHash[65]; // 64 chars for hash + 1 for null terminator
            computeHash(h.data, h.length, outputHash);

            String c;
            c + size;// make parent
            c + "hash.txt";
            ofstream f1(c.data, ios::app);
            f1 << outputHash << endl << a << endl;
            if (count + 1 != start)
                f1 << b << endl;
            else
                f1 << "nullptr" << endl;
            f1.close();

            f1.open(a.data, ios::app);//add parent to left child
            f1 << c << endl;
            f1.close();
            if (count + 1 != start)
            {
                f1.open(b.data, ios::app);//add parent to right child
                f1 << c << endl;
                f1.close();
            }
            count += 1;
            size++;
            if (count != start)
            {
                count++;
            }
        }
        String h, h2;
        if (start != count)
        {
            String h, h2;
            String a;
            a + count;
            a + "hash.txt";
            fstream f;
            f.open(a.data, ios::in); // lc reading
            f >> h;
            f.close();

            char outputHash[65]; // 64 chars for hash + 1 for null terminator
            computeHash(h.data, h.length, outputHash);

            String c;
            c + size;// make parent
            c + "hash.txt";
            ofstream f1(c.data, ios::app);
            f1 << outputHash << endl << a << endl;
            f1 << "nullptr" << endl;
            f1.close();

            f1.open(a.data, ios::app);//add parent to left child
            f1 << c << endl;
            f1.close();

            count++;
            size++;
        }
        String a;
        a + count;
        a + "hash.txt";
        fstream f;
        f.open(a.data, ios::in); // lc reading
        f >> h;
        f.close();

        String b;
        b + (count + 1);
        b + "hash.txt";
        f.open(b.data, ios::in); // rc reading
        f >> h2;
        f.close();

        h + h2;
        char outputHash[65]; // 64 chars for hash + 1 for null terminator
        computeHash(h.data, h.length, outputHash);

        String c("roothash.txt");// make parent
        ofstream f1(c.data, ios::app);
        f1 << outputHash << endl << a << endl << b << endl << "nullptr" << endl;
        f1.close();

        f1.open(a.data, ios::app);//add parent to left child
        f1 << c << endl;
        f1.close();

        f1.open(b.data, ios::app);//add parent to right child
        f1 << c << endl;
        f1.close();

    }
    void inorderhash(String& root)
    {
        if (root == "nullptr")
        {
            return;
        }
        fstream f;

        f.open(root.data, ios::in); // root reading
        String pr, lc, rc, dummy;
        if (rbt)
        {
            f >> dummy;
        }
        f >> pr >> lc >> rc;
        f.close();

        inorderhash(lc);
        char outputHash[65]; // 64 chars for hash + 1 for null terminator
        String places;
        f.open(root.data, ios::in); // root reading
        if (rbt)
        {
            f >> dummy;
        }
        f >> pr >> lc >> rc;
        while (!f.eof())
        {
            String A;
            f >> A;
            places + A;
        }
        f.close();
        computeHash(places.data, places.length, outputHash);
        String a;
        a + count;
        a + "hash.txt";
        String b;
        b + size;
        b + "hash.txt";
        ofstream f1(a.data, ios::app);
        f1 << outputHash << endl << root << endl << "leaf" << endl << b << endl;
        f1.close();
        first + outputHash;
        if (count % 2 == 0)
        {
            String c;
            c + (count - 1);
            c + "hash.txt";
            char output[65]; // 64 chars for hash + 1 for null terminator
            computeHash(first.data, first.length, output);
            ofstream f1(b.data, ios::app);
            f1 << output << endl << c << endl << a << endl;
            f1.close();
            first.freeString(first);
            first.data = new char[200];
            first.data[0] = '\0';
            size++;
        }
        count++;
        places.freeString(places);
        inorderhash(rc);
        return;
    }
    void computeHash(const char* data, int dataLen, char* outputHash)
    {
        if (ins)
            computeSHA256(data, dataLen, outputHash);
        else
        {
            int a = inshash(data);
            String num;
            num + a;
            outputHash[0] = num[0];
            outputHash[1] = num[1];
            outputHash[2] = '\0';
        }
    }
};
void inordercheck(String& folder1, String& folder2, String& c1, String& c2)
{
    if (c1 == "nullptr" || c2 == "nullptr")
    {
        return;
    }
    String a, b;
    a + folder1;
    a + "/";
    a + c1;
    b + folder2;
    b + "/";
    b + c2;
    fstream f;

    f.open(a.data, ios::in); // root reading
    String h, lc, rc;
    f >> h >> lc >> rc;
    f.close();

    f.open(b.data, ios::in); // root2 reading
    String h1, lc1, rc1;
    f >> h1 >> lc1 >> rc1;
    f.close();

    if (h == h1)
    {
        return;
    }

    if (rc == "leaf" || rc1 == "leaf")
    {
        ofstream f("corrupted.txt", ios::app);// saves the name of the files that changed to currupted.txt
        f << lc << endl;
    }

    inordercheck(folder1, folder2, lc, lc1);

    inordercheck(folder1, folder2, rc, rc1);
}

bool checkcorruption(String& folder1, String& folder2)
{
    String a, b;
    a + folder1;
    a + "/roothash.txt";
    b + folder2;
    b + "/roothash.txt";
    fstream f;

    f.open(a.data, ios::in); // root reading
    String h, pr, lc, rc;
    f >> h >> lc >> rc >> pr;
    f.close();

    f.open(b.data, ios::in); // root reading
    String h1, pr1, lc1, rc1;
    f >> h1 >> lc1 >> rc1 >> pr1;
    f.close();

    if (h == h1)
    {
        cout << "No corruption detected\n";
        return false;
    }

    inordercheck(folder1, folder2, lc, lc1);
    inordercheck(folder1, folder2, rc, rc1);
    return true;
}


void file_compare(String& b1, String& b2, String& file)
{
    String br1;
    br1 + b1;
    br1 + '/';
    br1 + file;
    String br2;
    br2 + b2;
    br2 + '/';
    br2 + file;


    cout << "In file " << file << endl;


    String* places = new String[1000];
    int num = 0;
    fstream f(br1.data, ios::in); // corrupted file reading
    while (!f.eof())
    {
        String A;
        f >> A;
        if (f.peek() != EOF)
        {
            A = A + '\n';
        }
        places[num] + A;
        num++;
    }
    f.close();
    for (int i = num; i < 1000; i++)
    {
        places[i] = '\n';
    }

    String* places2 = new String[1000];
    int num2 = 0;
    f.open(br2.data, ios::in); // corrupted file reading
    while (!f.eof())
    {
        String A;
        f >> A;
        if (f.peek() != EOF)
        {
            A = A + '\n';
        }
        places2[num2] + A;
        num2++;
    }
    for (int i = num2; i < 1000; i++)
    {
        places2[i] = '\n';
    }
    f.close();
    String* places3 = new String[1000];
    int i = 0;
    int count = (num > num2) ? num : num2;
    while (count != 0)
    {
        if (places[i] == places2[i])
        {
            places3[i] = places[i];
        }
        else
        {
            cout << b1 << ": " << "\033[31m" << places[i] << "\033[0m" << endl;
            cout << b2 << ": " << "\033[31m" << places2[i] << "\033[0m" << endl;
            cout << "1 for " << b1 << endl;
            cout << "2 for " << b2 << endl;

            int n;
            cout << "Enter your choice : ";
            cin >> n;
            while (n < 1 && n > 2)
            {
                cout << "Teri MKS, invalid mat dal" << endl;
                cout << "Enter your choice : ";
                cin >> n;
            }
            cin.ignore();
            if (n == 1)
            {
                places3[i] = places[i];
            }
            else
            {
                places3[i] = places2[i];
            }
        }
        i++;
        count--;
    }
    num = 0;
    ofstream f1(br1.data, ios::out);
    while (num != i)
    {
        f1 << places3[num];
        num++;
    }
    f1.close();
}

void merge(String& b1, String& b2)
{
    String* places = new String[100];
    int num = 0;
    fstream f("corrupted.txt", ios::in); // corrupted file reading
    while (!f.eof())
    {
        String A;
        f >> A;
        places[num] + A;
        num++;
    }
    f.close();
    int i = 0;
    while (num != 0)
    {
        file_compare(b1, b2, places[i]);
        num--;
        i++;
    }
    cout << "successfully merged" << endl;
}

#pragma once
#include <iostream>
#include <filesystem>
#include <fstream>
//#include "String.h"
using namespace std;

class RedBlack
{
public:
    String Root;
    String black = "black";// intialized black
    String red = "red  ";// initialized red
    int count = 0;
    RedBlack()
    {
        Root = "nullptr";
    }
    void insert(String& key, String& fileName, String& line)
    {
        String a = fileName;
        a + ' ';
        a + line;
        String pr = "nullptr";
        if (filesystem::exists(key.data))// if duplicate so just append
        {
            ofstream f;
            f.open(key.data, ios::app);
            f << endl << a;
            f.close();
            return;
        }
        insert_helper(Root, key, a, pr);// new unique file
        fstream file;
        file.open(Root.data, ios::in | ios::out);
        file.seekp(0, ios::beg);
        file << black;// root is re-initiailized who black
        file.close();
    }
    void insert_helper(String& root, String& key, String& line, String& parent)
    {
        if (root == "nullptr")// base case is root is null or chid where insertion is to be doone is null
        {
            root = key;
            fstream file;
            file.open(root.data, ios::out);
            file << red << endl << parent.data << endl << "nullptr\n" << "nullptr\n" << line;
            file.close();
            count++;
            return;
        }
        if (root == key)
        {
            ofstream outfile(root.data, ios::app);
            if (!outfile)
            {
                cout << "Error opening file!" << endl;
                return;
            }
            outfile << endl << line;
            outfile.close();
            return;
        }
        fstream file;
        file.open(root.data, ios::in | ios::out);// open root
        String pr, lc, rc, color, places;
        file >> color >> pr >> lc >> rc;// copy parent, and children
        while (!file.eof())// not eof
        {
            String A;
            file >> A;
            if (file.peek() != EOF)// copy all data
            {
                A = A + '\n';
            }
            places + A;
        }
        file.close();
        bool flag;
        if (root > key)// if key is less than go to right child
        {
            flag = true;
            if (lc == "nullptr")
            {
                file.open(root.data, ios::out);
                file << color << endl << pr << endl << key << endl << rc << endl;//update data
                file << places;
                file.close();
            }
            insert_helper(lc, key, line, root);// insert to left child
        }
        else// if key is greater than go to right child
        {
            flag = false;
            if (rc == "nullptr")
            {
                file.open(root.data, ios::out);
                file << color << endl << pr << endl << lc << endl << key << endl;// update data
                file << places;
                file.close();
            }
            insert_helper(rc, key, line, root);// insert to right child
        }
        file.open(root.data, ios::in);
        file >> color;//read color
        file.close();
        String child;
        if (flag)
        {
            child = lc;// if insertion was done to left child
        }
        else
        {
            child = rc;// if insertion was done to left child
        }
        file.open(child.data, ios::in);
        String cc;
        file >> cc;// reading childrens colour
        file.close();
        if (color == red && cc == red)
        {
            red_red(root, parent, child);// if parent and child are both red
        }
    }
    void red_red(String& root, String& parent, String& child)
    {
        fstream file1, file2, file3;
        file1.open(parent.data, ios::in | ios::out);
        String ppr, plc, prc, pcolor;// reading grandparent
        file1 >> pcolor >> ppr >> plc >> prc;
        file2.open(root.data, ios::in | ios::out);
        String pr, lc, rc, color;
        file2 >> color >> pr >> lc >> rc;// reading parent
        String uncle;
        if (root == plc)
        {
            uncle = prc;
        }
        else
        {
            uncle = plc;
        }
        file3.open(uncle.data, ios::in | ios::out);
        String color2;
        file3 >> color2;// reading uncle color
        if (uncle == "nullptr" || color2 == black)// if uncle black or nullptr
        {
            if (root == plc && child == lc)
            {

                right_rotate(parent);// rotation
            }
            else if (root == prc && child == rc)
            {
                left_rotate(parent);// rotation
            }
            else if (root == plc && child == rc)
            {
                left_rotate(root);// rotation
                right_rotate(parent);// rotation

            }
            else if (root == rc && child == lc)
            {
                right_rotate(root);// rotation
                left_rotate(parent);// rotation
            }


        }
        else
        {
            file1.clear();
            file1.seekp(0, ios::beg);
            if (pcolor == black)
            {
                file1 << red << endl << ppr << endl << plc << endl << prc;// swap grandparent color
            }
            else
            {
                file1 << black << endl << ppr << endl << plc << endl << prc;
            }
            file1.close();
            file2.clear();
            file2.seekp(0, ios::beg);
            file2 << black << endl << pr << endl << lc << endl << rc;// make parent black
            file2.close();
            file3.clear();
            file3.seekp(0, ios::beg);
            file3 << black;// make uncle black
            file3.close();
        }
    }
    void rebalance(String& root)// it corrcts the balance
    {
        if (root == "nullptr")
        {
            return;
        }
        fstream file1, file2;
        file1.open(root.data, ios::in);
        String pr, lc, rc, c;// reading file of root
        file1 >> c >> pr >> lc >> rc;
        file1.close();
        file2.open(pr.data, ios::in);
        String pc, ppr, plc, prc;// reading file of parent
        file2 >> pc >> ppr >> plc >> prc;
        file2.close();
        if (c == red && pc == red)
        {
            red_red(pr, ppr, root);// if both are red
        }
        rebalance(lc);// lc deletion
        rebalance(rc);// rc deletion
    }
    void right_rotate(String& root)
    {
        fstream file1, file2, file3, file4;

        file1.open(root.data, ios::in | ios::out); // root reading
        String pr, lc, rc, color, places;
        file1 >> color >> pr >> lc >> rc;
        while (!file1.eof())
        {
            String A;
            file1 >> A;
            if (file1.peek() != EOF)
            {
                A = A + '\n';
            }
            places = places + A;
        }
        file1.close();
        file2.open(lc.data, ios::in | ios::out); // left child reading
        String lpr, llc, lrc, lplaces, lcolor;
        file2 >> lcolor >> lpr >> llc >> lrc;
        while (!file2.eof())
        {
            String B;
            file2 >> B;
            if (file2.peek() != EOF)
            {
                B = B + '\n';
            }
            lplaces = lplaces + B;
        }
        file2.close();
        file3.open(pr.data, ios::in | ios::out); // parent reading
        String ppr, plc, prc, pcolor, pplaces;
        file3 >> pcolor >> ppr >> plc >> prc;
        while (!file3.eof())
        {
            String C;
            file3 >> C;
            if (file3.peek() != EOF)
            {
                C = C + '\n';
            }
            pplaces = pplaces + C;
        }
        file3.close();
        file4.open(lrc.data, ios::in | ios::out); // left ka right child reading
        String lrpr, lrlc, lrrc, lrcolor, lrplaces;
        file4 >> lrcolor >> lrpr >> lrlc >> lrrc;
        while (!file4.eof())
        {
            String D;
            file4 >> D;
            if (file4.peek() != EOF)
            {
                D = D + '\n';
            }
            lrplaces = lrplaces + D;
        }
        file4.close();
        file1.open(root.data, ios::out);
        file1.seekp(0, std::ios::beg); // root assign
        file1 << red << endl << lc << endl << lrc << endl << rc << endl;
        file1 << places;
        file1.close();

        file2.open(lc.data, ios::out);
        file2.seekp(0, std::ios::beg);
        file2 << black << endl << pr << endl << llc << endl << root << endl;
        file2 << lplaces;
        file2.close();

        if (!(lrc == "nullptr"))
        {
            file4.open(lrc.data, ios::out);
            file4.seekp(0, std::ios::beg); // left ka right child assign
            file4 << lrcolor << endl << root << endl << lrlc << endl << lrrc << endl;
            file4 << lrplaces;
            file4.close();
        }

        if (!(pr == "nullptr")) // parent assign
        {
            if (root == prc)
            {
                prc = lc;
            }
            else if (root == plc)
            {
                plc = lc;
            }
            file3.open(pr.data, ios::out);
            file3.seekp(0, std::ios::beg);
            file3 << pcolor << endl << ppr << endl << plc << endl << prc << endl;
            file3 << pplaces;
            file3.close();

        }
        root = lc;
    }
    void left_rotate(String& root)
    {
        fstream file1, file2, file3, file4;

        file1.open(root.data, ios::in | ios::out); // root reading
        String pr, lc, rc, color, places;
        file1 >> color >> pr >> lc >> rc;
        while (!file1.eof())
        {
            String A;
            file1 >> A;
            if (file1.peek() != EOF)
            {
                A = A + '\n';
            }
            places = places + A;
        }
        file1.close();
        file2.open(rc.data, ios::in | ios::out); // right child reading
        String rpr, rlc, rrc, rplaces, rcolor;
        file2 >> rcolor >> rpr >> rlc >> rrc;
        while (!file2.eof())
        {
            String B;
            file2 >> B;
            if (file2.peek() != EOF)
            {
                B = B + '\n';
            }
            rplaces = rplaces + B;
        }
        file2.close();
        file3.open(pr.data, ios::in | ios::out); // parent reading
        String ppr, plc, prc, pcolor, pplaces;
        file3 >> pcolor >> ppr >> plc >> prc;
        while (!file3.eof())
        {
            String C;
            file3 >> C;
            if (file3.peek() != EOF)
            {
                C = C + '\n';
            }
            pplaces = pplaces + C;
        }
        file3.close();
        file4.open(rlc.data, ios::in | ios::out); // right ka left child reading
        String rlpr, rllc, rlrc, rlcolor, rlplaces;
        file4 >> rlcolor >> rlpr >> rllc >> rlrc;
        while (!file4.eof())
        {
            String D;
            file4 >> D;
            if (file4.peek() != EOF)
            {
                D = D + '\n';
            }
            rlplaces = rlplaces + D;
        }
        file4.close();
        file1.open(root.data, ios::out);
        file1.seekp(0, std::ios::beg); // root assign
        file1 << red << endl << rc << endl << lc << endl << rlc << endl;
        file1 << places;
        file1.close();
        file2.open(rc.data, ios::out);
        file2.seekp(0, std::ios::beg);
        file2 << black << endl << pr << endl << root << endl << rrc << endl;
        file2 << rplaces;
        file2.close();
        if (!(rlc == "nullptr"))
        {
            file4.open(rlc.data, ios::out);
            file4.seekp(0, std::ios::beg); // right ka left child assign
            file4 << rlcolor << endl << root << endl << rllc << endl << rlrc << endl;
            file4 << rlplaces;
            file4.close();
        }

        if (!(pr == "nullptr")) // parent assign
        {
            if (root == prc)
            {
                prc = rc;
            }
            else if (root == plc)
            {
                plc = rc;
            }
            file3.open(pr.data, ios::out);
            file3.seekp(0, ios::beg);
            file3 << pcolor << endl << ppr << endl << plc << endl << prc << endl;
            file3 << pplaces;
            file3.close();
        }
        root = rc;
    }
     //Public delete function
    void delete_node(String& key)
    {
        delete_helper(Root, key);
    }

    void delete_helper(String& root, String& key)
    {
        if (root == "nullptr")
        {
            cout << "Key not found in the tree." << endl;
            return;
        }

        fstream file(root.data, ios::in | ios::out);
        String color, pr, lc, rc, data;
        file >> color >> pr >> lc >> rc;

        while (!file.eof())
        {
            String A;
            file >> A;
            if (file.peek() != EOF)
            {
                A = A + '\n';
            }
            data + A;
        }
        file.close();

        if (key < root)
        {
            delete_helper(lc, key);
        }
        else if (key > root)
        {
            delete_helper(rc, key);
        }
        else
        {
            count--;
            if (lc == "nullptr" && rc == "nullptr")
            {
                // Case 1: No children
                filesystem::remove(root.data);
                root = "nullptr";
                return;
            }
            else if (lc == "nullptr")
            {
                 //Case 2: One child (right)
                String child = rc;
                
                    fstream child_file(child.data, ios::in);
                String child_color, child_pr, child_lc, child_rc;
                child_file >> child_color >> child_pr >> child_lc >> child_rc;
                child_file.close();

                 //Update child parent to root parent
                if (!(pr == "nullptr"))
                {
                    fstream parent_file(pr.data, ios::in | ios::out);
                    String pcolor, ppr, plc, prc;
                    parent_file >> pcolor >> ppr >> plc >> prc;
                    parent_file.close();

                    if (root == plc)
                    {
                        plc = child;
                    }
                    else
                    {
                        prc = child;
                    }


                    parent_file.open(pr.data, ios::out);
                    parent_file << pcolor << endl << ppr << endl << plc << endl << prc << endl;
                    parent_file.close();
                }
                else
                {

                    Root = child;
                }


                filesystem::remove(root.data);
                return;
            }
            else if (rc == "nullptr")
            {
                 //Case 2: One child (left)
                String child = lc;

                fstream child_file(child.data, ios::in);
                String child_color, child_pr, child_lc, child_rc;
                child_file >> child_color >> child_pr >> child_lc >> child_rc;
                child_file.close();

                 //Update child’s parent to root’s parent
                if (!(pr == "nullptr"))
                {
                    fstream parent_file(pr.data, ios::in | ios::out);
                    String pcolor, ppr, plc, prc;
                    parent_file >> pcolor >> ppr >> plc >> prc;
                    parent_file.close();

                    if (root == plc)
                    {
                        plc = child;
                    }
                    else
                    {
                        prc = child;
                    }

                    // Update parent file
                    parent_file.open(pr.data, ios::out);
                    parent_file << pcolor << endl << ppr << endl << plc << endl << prc << endl;
                    parent_file.close();
                }
                else
                {

                    Root = child;
                }


                filesystem::remove(root.data);
                return;
            }
            else
            {
                // Case 3: Two children

                String successor = find_min(rc);

                replace_node_data(root, successor);

                delete_helper(rc, successor);
            }
        }

        rebalance(root);
    }

    String find_min(String& root)
    {
        String current = root;// finding root
        while (true)
        {
            fstream file(current.data, ios::in);
            String color, pr, lc, rc;
            file >> color >> pr >> lc >> rc;// reading iterativley and going left
            file.close();
            if (lc == "nullptr")
            {
                break;
            }
            current = lc;//making current left
        }
        return current;
    }

    void replace_node_data(String& target, String& source)// copy the data from one string to another
    {
        fstream src_file(source.data, ios::in);
        String src_color, src_pr, src_lc, src_rc, src_data;
        src_file >> src_color >> src_pr >> src_lc >> src_rc;
        while (!src_file.eof())
        {
            String A;
            src_file >> A;
            if (src_file.peek() != EOF)
            {
                A = A + '\n';// reading the data
            }
            src_data + A;
        }
        src_file.close();

        fstream tgt_file(target.data, ios::out);
        tgt_file << src_color << endl << src_pr << endl << src_lc << endl << src_rc << endl;//copying the data
        tgt_file << src_data;
        tgt_file.close();
    }
};
#pragma once
#include <iostream>
//#include "String.h"
using namespace std;

struct node
{
    String data;
    node* next = nullptr;
    node(String d)// Constructor of node
    {
        data = d;
    }
};

class LL
{
public:
    node* head;
    LL() // Constructor of linked list
    {
        head = NULL; // head equal to null
    }
    void insert(String& d)
    {
        if (head == NULL)
        {
            head = new node(d); // insert when head is null 
            return;
        }
        if (d < head->data)
        {
            node* temp = new node(d);// Inserting the node 
            temp->next = head;
            head = temp;
            return;
        }
        node* t = head;
        while (t->next != NULL && t->next->data < d)
        {
            t = t->next; // Moving the t pointer 
        }
        if (t->next == NULL)
        {
            node* temp = new node(d);
            t->next = temp;
            return;
        }
        else if (t->next->data == d)
        {
            return; // If already present 
        }
        node* temp = new node(d);
        temp->next = t->next;
        t->next = temp;
    }
    void remove(String& d)
    {
        if (head == NULL)
        {
            return;
        }
        if (head->data == d)
        {
            node* temp = head;
            head = head->next;
            delete temp; // Deleting the head here 
            return;
        }
        node* t = head;
        while (t->next != NULL && t->next->data < d)
        {
            t = t->next; // Moving the t pointer 
        }
        if (t->next == NULL || (!(t->next->data == d)))
        {
            return;
        }
        node* temp = t->next;
        t->next = t->next->next; // Deletign the node when it is found 
        delete temp;
    }
    String*& find(String& d) // Find 
    {
        node* t = head;
        node* t1 = head->next;
        String* ptr = new String[2];
        while (t1 != NULL) // Finding the node
        {
            if ((t->data < d && t1->data > d) || (t->data > d))
            {
                break;
            }
            t = t->next;
            t1 = t1->next;
        }
        ptr[0] = t->data;
        if (t1)
        {
            ptr[1] = t1->data;
        }
        else
        {
            ptr[1] = "nullptr";
        }
        return ptr; // Returning the Node found
    }
    void write_to_file() // Writing to the file 
    {
        node* t = head;
        fstream file;
        file.open("leafs.txt", ios::out);
        while (t != NULL)
        {
            file << t->data << endl; // Storing the data in the files 
            t = t->next;
        }
        file.close();
    }
    ~LL() // Destructor of linked list 
    {
        node* t = head;
        while (t != NULL)
        {
            node* temp = t;
            t = t->next;
            delete temp;
        }
    }
};
#pragma once
#include <iostream>
#include <filesystem>
#include <fstream>
//#include "String.h"
//#include "LinkList.h"
using namespace std;

class AVL
{
public:
    String Root;
    int count = 0;
    LL Leaf; // Linkedlist object
    String null = "nullptr";
    AVL() // Constructor of AVL
    {
        Root = "nullptr";
    }
    void insert(String& data, String& File, String& line) //Inserting the node
    {
        String a = File;
        a + ' ';
        a + line;
        if (Root == "nullptr") //If the inserting node is first 
        {
            Root = data;
            fstream file;
            file.close();
            file.open(data.data, ios::out);
            file << "nullptr\n" << "nullptr\n" << "nullptr\n" << a;
            file.close();
            Leaf.insert(data);
            count++;
            return;
        }
        if (filesystem::exists(data.data)) // If node already exists
        {
            ofstream f;
            f.open(data.data, ios::app);
            f << endl << a;
            f.close();
            return;
        }
        else // Inserting new node
        {
            String* ptr = Leaf.find(data);
            String right = ptr[1], left = ptr[0];
            insert_at_leaf(data, a, right, left);
            set(data);
        }
    }
    bool child(String& pr, String& ch)
    {
        fstream file;
        file.open(pr.data, ios::in);
        String pr1, lc, rc;
        file >> pr1 >> lc >> rc;
        file.close();
        if (lc == ch || rc == ch)
        {
            return true;
        }
        else
        {
            return false;
        }
    }
    bool isleft(String& data, String& right, String& left, String& folder) // Going on left 
    {
        fstream file; // Making and openning the file
        file.open(right.data, ios::in);
        String pr, pr1;
        file >> pr;
        file.close();

        file.open(left.data, ios::in);
        file >> pr1;
        file.close();
        if (pr == pr1)
        {
            file.open(pr.data, ios::in);
            String pr2;
            file >> pr2;
            insert_helper(pr, data, folder, pr2);
            return true;
        }
        bool flag = false;
        if (pr == "nullptr")
        {
            if (data > right)
            {
                insert_helper(right, data, folder, pr);
                flag = true;
                return flag;
            }
        }
        else if (pr1 == "nullptr")
        {
            if (data < left)
            {
                insert_helper(left, data, folder, pr1);
                flag = true;
                return flag;
            }
        }
        else if (pr > data && pr1 > data)// Moving to the left side
        {
            insert_helper(left, data, folder, pr1);
            flag = true;
            return flag;
        }
        else if (pr < data && pr1 < data)// Moving to the right side
        {
            insert_helper(right, data, folder, pr);
            flag = true;
            return flag;
        }
        return flag;
    }
    void insert_at_leaf(String& data, String& folder, String& right, String& left)
    {
        if (right == "nullptr") // if right is null 
        {
            insert_helper(left, data, folder, right); //moving to the left 
            return;
        }
        if (child(right, left))
        {
            insert_helper(right, data, folder, right); // Moving to the right 
            return;
        }
        else if (child(left, right))
        {
            insert_helper(left, data, folder, left);
            return;
        }
        else
        {
            while (isleft(data, right, left, folder) == false) // Checking the left 
            {
                fstream file;
                file.open(right.data, ios::in); // Openeing the right child 
                file >> right;
                file.close();
                file.open(left.data, ios::in); // Openeing the left child 
                file >> left;
                file.close();
            }
        }
    }
    void insert_helper(String& root, String& data, String& folder, String& parent)
    {
        if (root == "nullptr") // If root becomes null 
        {
            root = data; // making the root to key 
            fstream file;
            file.open(root.data, ios::out);
            file << parent.data << endl << "nullptr\n" << "nullptr\n" << folder;
            file.close();
            Leaf.insert(root);
            count++;
            return;
        }
        fstream file;
        file.close();
        file.open(root.data, ios::in); // Reading the root and storing it 
        String pr, lc, rc, places;
        file >> pr >> lc >> rc;
        while (!file.eof())
        {
            String A;
            file >> A;
            if (file.peek() != EOF)
            {
                A = A + '\n';
            }
            places + A;
        }
        file.close();
        if (root > data)
        {
            insert_helper(lc, data, folder, root);
        }
        else
        {
            insert_helper(rc, data, folder, root);
        }
        file.open(root.data, ios::out);
        file << pr << endl << lc << endl << rc << endl;
        file << places;
        file.close();
        if (lc != "nullptr" && rc != "nullptr")
        {
            Leaf.remove(root);
        }
        else
        {
            Leaf.insert(root);
        }
    }
    void delete_node(String& data)// Deleting the node 
    {
        if (filesystem::exists(data.data))
        {
            delete_helper(data);
            count--;
        }
        else
        {
            cout << "Error: Record does not exist." << endl; //  Record does not exist
        }
    }
    void delete_helper(String& data) // calling helper for deletion 
    {
        fstream file;
        file.open(data.data, ios::in);
        String pr, lc, rc, places;
        file >> pr >> lc >> rc;
        while (!file.eof())
        {
            String A;
            file >> A;
            if (file.peek() != EOF)
            {
                A = A + '\n';
            }
            places = places + A;
        }// storing the places 
        file.close();
        String check;
        if (lc == "nullptr" && rc == "nullptr")// If lc and rc are  nullptr 
        {
            filesystem::remove(data.data);
            if (pr != null) // When pr is not null 
            {
                fstream file;
                file.open(pr.data, ios::in);
                String ppr, plc, prc, pplaces;
                file >> ppr >> plc >> prc;
                while (!file.eof())
                {
                    String A;
                    file >> A;
                    if (file.peek() != EOF)
                    {
                        A = A + '\n';
                    }
                    pplaces = pplaces + A;// storing the places 
                }
                file.close();
                if (data == plc)
                {
                    plc = "nullptr"; // plc = nullptr
                }
                else
                {
                    prc = "nullptr";  // prc = nullptr
                }
                file.open(pr.data, ios::out);
                file << ppr << endl << plc << endl << prc << endl;
                file << pplaces;
                file.close();
                check = pr;
                //Closing all the files 
            }
            if (data == Root) //if root == data 
            {
                check = pr;
                Root = "nullptr";
            }
        }
        else if (lc == "nullptr")
        {
            fstream file, file1;
            file.open(rc.data, ios::in | ios::out);
            String pr1, lc1, rc1, places1;
            file >> pr1 >> lc1 >> rc1;
            while (!file.eof())
            {
                String A;
                file >> A;
                if (file.peek() != EOF)
                {
                    A = A + '\n';
                }
                places1 = places1 + A;
            }
            file.close();

            if (pr != null) // When pr is not null 
            {
                file1.open(pr.data, ios::in | ios::out);
                String ppr, plc, prc, pplaces;
                file1 >> ppr >> plc >> prc;
                while (!file1.eof())
                {
                    String A;
                    file1 >> A;
                    if (file1.peek() != EOF)
                    {
                        A = A + '\n';// storing the places 
                    }
                    pplaces = pplaces + A;
                }

                if (data == plc)
                {
                    plc = rc; // plc = rc
                }
                else
                {
                    prc = rc;// prc = rc
                }
                file1.close();
                file1.open(pr.data, ios::out);
                file1 << ppr << endl << plc << endl << prc << endl;
                file1 << pplaces;
                file1.close();
            }
            else
            {
                Root = rc;
            }
            file.open(rc.data, ios::out);
            file << pr << endl << lc1 << endl << rc1 << endl;
            file << places1;
            file.close();
            check = rc;
            filesystem::remove(data.data);
        }
        else if (rc == "nullptr")
        {
            fstream file, file1;
            file.open(lc.data, ios::in | ios::out);
            String pr1, lc1, rc1, places1;
            file >> pr1 >> lc1 >> rc1;
            while (!file.eof())
            {
                String A;
                file >> A;
                if (file.peek() != EOF)
                {
                    A = A + '\n';
                }// storing the places 
                places1 = places1 + A;
            }
            file.close();

            if (pr != null)
            {
                file1.open(pr.data, ios::in | ios::out);
                String ppr, plc, prc, pplaces;
                file1 >> ppr >> plc >> prc;
                while (!file1.eof())
                {
                    String A;
                    file1 >> A;
                    if (file1.peek() != EOF)
                    {
                        A = A + '\n';
                    }
                    pplaces = pplaces + A;// storing the places 
                }
                file1.close();
                if (data == plc)
                {
                    plc = lc;
                }
                else
                {// storing the places 
                    prc = lc;
                }
                file1.open(pr.data, ios::out);
                file1 << ppr << endl << plc << endl << prc << endl;
                file1 << pplaces;
                file1.close();
            }
            else
            {
                Root = lc;
            }
            file.open(lc.data, ios::out);
            file << pr << endl << lc1 << endl << rc1 << endl;
            file << places1;
            file.close();
            check = lc;
            filesystem::remove(data.data);
        }
        else
        {
            String temp = rc;// to find inorder successor
            while (temp != null)
            {
                fstream file;
                file.open(temp.data, ios::in);
                String pr, lc, rc, places;
                file >> pr >> lc >> rc;
                while (!file.eof())
                {
                    String A;
                    file >> A;
                    if (file.peek() != EOF)
                    {
                        A = A + '\n';
                    }
                    places = places + A;// storing the places 
                }
                file.close();
                if (lc == "nullptr")
                {
                    break;
                }
                temp = lc;
            }
            fstream f1, f2, f3, f4, f5, f6;
            String tpr, tlc, trc, tplaces;// for inorder successor
            String trpr, trlc, trrc, trplaces;// for right child of inorder successor
            String ppr, plc, prc, pplaces;// for parent
            String rpr, rlc, rrc, rplaces;// for right child
            String lpr, llc, lrc, lplaces;// for left child
            String tppr, tplc, tprc, tpplaces;// for temp parent

            f1.open(temp.data, ios::in);// inorder successor
            f1 >> tpr >> tlc >> trc;
            while (!f1.eof())
            {
                String A;
                f1 >> A;
                if (f1.peek() != EOF)
                {
                    A = A + '\n';
                }
                tplaces = tplaces + A;// storing the places 
            }
            f1.close();

            f1.open(tpr.data, ios::in);// temp parent
            f1 >> tppr >> tplc >> tprc;
            while (!f1.eof())
            {
                String A;
                f1 >> A;
                if (f1.peek() != EOF)
                {
                    A = A + '\n';
                }
                tpplaces = tpplaces + A;
            }
           //  storing the places 
            f1.close();

            f4.open(rc.data, ios::in);// right child
            f4 >> rpr >> rlc >> rrc;
            while (!f4.eof())
            {
                String A;
                f4 >> A;
                if (f4.peek() != EOF)
                {
                    A = A + '\n';
                }
                rplaces = rplaces + A;
            }
            f4.close();
             //storing the places 
            f5.open(lc.data, ios::in);// left child
            f5 >> lpr >> llc >> lrc;
            while (!f5.eof())
            {
                String A;
                f5 >> A;
                if (f5.peek() != EOF)
                {
                    A = A + '\n';
                }
                lplaces = lplaces + A;
            }// storing the places 
            f5.close();

            if (trc != null) // right child of inorder successor
            {
                f2.open(trc.data, ios::in);
                f2 >> trpr >> trlc >> trrc;
                while (!f2.eof())
                {
                    String A;
                    f2 >> A;
                    if (f2.peek() != EOF)
                    {
                        A = A + '\n';
                    }
                    trplaces = trplaces + A;
                }// storing the places 
                f2.close();
                f2.open(trc.data, ios::out);
                f2 << tpr << endl << trlc << endl << trrc << endl;
                f2 << tplaces;
                f2.close();
                check = trc;
            }
            else
            {
                tpr;
            }

            if (pr != null) // parent
            {
                f3.open(pr.data, ios::in);
                f3 >> ppr >> plc >> prc;
                while (!f3.eof())
                {
                    String A;
                    f3 >> A;
                    if (f3.peek() != EOF)
                    {
                        A = A + '\n';
                    }
                    pplaces = pplaces + A;
                }
                f3.close();
                if (data == plc)
                {
                    plc = temp;
                }
                else
                {
                    prc = temp;
                }
                f3.open(pr.data, ios::out);
                f3 << ppr << endl << plc << endl << prc << endl;
                f3 << pplaces;
                f3.close();
            }
            else
            {
                Root = temp;
            }

            f1.open(temp.data, ios::out);// inorder successor
            f1 << pr << endl << lc << endl << rc << endl;
            f1 << tplaces;
            f1.close();

            if (rc != tpr)
            {
                f2.open(rc.data, ios::out);// right child
                f2 << temp << endl << rlc << endl << rrc << endl;
                f2 << rplaces;
                f2.close();

                f2.open(tpr.data, ios::out);// right child
                f2 << tppr << endl << trc << endl << tprc << endl;
                f2 << tpplaces;
                f2.close();
            }
            else
            {
                f2.open(rc.data, ios::out);// right child
                f2 << temp << endl << trc << endl << rrc << endl;
                f2 << rplaces;
                f2.close();
            }
            f3.open(lc.data, ios::out);// left child
            f3 << temp << endl << llc << endl << lrc << endl;
            f3 << lplaces;
            f3.close();

            filesystem::remove(data.data);
        }
    }
    int height(String& root)
    {
        if (root == "nullptr")
        {
            return -1;
        }
        fstream file;
        file.open(root.data, ios::in);
        String pr, lc, rc;
        file >> pr >> lc >> rc;
        file.close();
        if (lc == "nullptr" && rc == "nullptr")
        {
            return 0;
        }
        int left_height = height(lc);
        int right_height = height(rc);
        return 1 + max(left_height, right_height);
    }
    int balance_Factor(String& root)
    {
        if (root == "nullptr")
        {
            return 0;
        }
        fstream file;
        file.open(root.data, ios::in);
        String pr, lc, rc;
        file >> pr >> lc >> rc;
        file.close();
        if (lc == "nullptr" && rc == "nullptr")
        {
            return 0;
        }
        return height(rc) - height(lc);
    }
    void right_rotate(String& root)
    {
        fstream file1, file2, file3, file4;

        file1.open(root.data, ios::in | ios::out); // root reading
        String pr, lc, rc, places;
        file1 >> pr >> lc >> rc;
        while (!file1.eof())
        {
            String A;
            file1 >> A;
            if (file1.peek() != EOF)
            {
                A = A + '\n';
            }
            places = places + A;
        }
        file1.close();

        file2.open(lc.data, ios::in | ios::out); // left child reading
        String lpr, llc, lrc, lplaces;
        file2 >> lpr >> llc >> lrc;
        while (!file2.eof())
        {
            String B;
            file2 >> B;
            if (file2.peek() != EOF)
            {
                B = B + '\n';
            }
            lplaces = lplaces + B;
        }
        file2.close();

        file3.open(pr.data, ios::in | ios::out); // parent reading
        String ppr, plc, prc, pplaces;
        file3 >> ppr >> plc >> prc;
        while (!file3.eof())
        {
            String C;
            file3 >> C;
            if (file3.peek() != EOF)
            {
                C = C + '\n';
            }
            pplaces = pplaces + C;
        }
        file3.close();

        file4.open(lrc.data, ios::in | ios::out); // left ka right ki reading
        String lrpr, lrlc, lrrc, lrplaces;
        file4 >> lrpr >> lrlc >> lrrc;
        while (!file4.eof())
        {
            String D;
            file4 >> D;
            if (file4.peek() != EOF)
            {
                D = D + '\n';
            }
            lrplaces = lrplaces + D;
        }
        file4.close();

        file1.open(root.data, ios::out);// root assign
        file1 << lc << endl << lrc << endl << rc << endl;
        file1 << places;
        if (lrc != "nullptr" && rc != "nullptr")
        {
            Leaf.remove(root);
        }
        else
        {
            Leaf.insert(root);
        }

        file2.open(lc.data, ios::out); // left child assign
        file2 << pr << endl << llc << endl << root << endl;
        file2 << lplaces;
        if (llc != "nullptr" && root != "nullptr")
        {
            Leaf.remove(lc);
        }
        else
        {
            Leaf.insert(lc);
        }

        if (!(lrc == "nullptr"))
        {
            file4.open(lrc.data, ios::out); // left ka right ki assign
            file4 << root << endl << lrlc << endl << lrrc << endl;
            file4 << lrplaces;
            if (lrlc != "nullptr" && lrrc != "nullptr")
            {
                Leaf.remove(lrc);
            }
            else
            {
                Leaf.insert(lrc);
            }
        }

        if (!(pr == "nullptr")) // parent assign
        {
            if (root == prc)
            {
                prc = lc;
            }
            else if (root == plc)
            {
                plc = lc;
            }
            file3.open(pr.data, ios::in | ios::out);
            file3 << ppr << endl << plc << endl << prc << endl;
            file3 << pplaces;
            if (plc != "nullptr" && prc != "nullptr")
            {
                Leaf.remove(pr);
            }
            else
            {
                Leaf.insert(pr);
            }
        }

        file1.close();
        file2.close();
        file3.close();
        file4.close();
        root = lc;
    }
    void left_rotate(String& root)
    {
        fstream file1, file2, file3, file4;

        file1.open(root.data, ios::in | ios::out); // root reading
        String pr, lc, rc, places;
        file1 >> pr >> lc >> rc;
        while (!file1.eof())
        {
            String A;
            file1 >> A;
            if (file1.peek() != EOF)
            {
                A = A + '\n';
            }
            places = places + A;
        }

        file1.close();
        file2.open(rc.data, ios::in | ios::out); // right child reading
        String rpr, rlc, rrc, rplaces;
        file2 >> rpr >> rlc >> rrc;
        while (!file2.eof())
        {
            String B;
            file2 >> B;
            if (file2.peek() != EOF)
            {
                B = B + '\n';
            }
            rplaces = rplaces + B;
        }
        file2.close();

        file3.open(pr.data, ios::in | ios::out); // parent reading
        String ppr, plc, prc, pplaces;
        file3 >> ppr >> plc >> prc;
        while (!file3.eof())
        {
            String C;
            file3 >> C;
            if (file3.peek() != EOF)
            {
                C = C + '\n';
            }
            pplaces = pplaces + C;
        }
        file3.close();

        file4.open(rlc.data, ios::in | ios::out); // right ka left ki reading
        String rlpr, rllc, rlrc, rlplaces;
        file4 >> rlpr >> rllc >> rlrc;
        while (!file4.eof())
        {
            String D;
            file4 >> D;
            if (file4.peek() != EOF)
            {
                D = D + '\n';
            }
            rlplaces = rlplaces + D;
        }
        file4.close();

        file1.open(root.data, ios::out);// root assign
        file1 << rc << endl << lc << endl << rlc << endl;
        file1 << places;
        if (rlc != "nullptr" && lc != "nullptr")
        {
            Leaf.remove(root);
        }
        else
        {
            Leaf.insert(root);
        }

        file2.open(rc.data, ios::out);// right child assign
        file2 << pr << endl << root << endl << rrc << endl;
        file2 << rplaces;
        if (root != "nullptr" && rrc != "nullptr")
        {
            Leaf.remove(rc);
        }
        else
        {
            Leaf.insert(rc);
        }

        if (!(rlc == "nullptr"))
        {
            file4.open(rlc.data, ios::out);// right ka left ki assign
            file4 << root << endl << rllc << endl << rlrc << endl;
            file4 << rlplaces;
            if (rllc != "nullptr" && rlrc != "nullptr")
            {
                Leaf.remove(rlc);
            }
            else
            {
                Leaf.insert(rlc);
            }
        }

        if (!(pr == "nullptr")) // parent assign
        {
            if (root == prc)
            {
                prc = rc;
            }
            else if (root == plc)
            {
                plc = rc;
            }
            file3.open(pr.data, ios::in | ios::out);
            file3 << ppr << endl << plc << endl << prc << endl;
            file3 << pplaces;
            if (plc != "nullptr" && prc != "nullptr")
            {
                Leaf.remove(pr);
            }
            else
            {
                Leaf.insert(pr);
            }
        }

        file1.close();
        file2.close();
        file3.close();
        file4.close();
        root = rc;
    }
    void set(String& root)
    {
        if (root == "nullptr")
        {
            return;
        }
        fstream file;
        file.open(root.data, ios::in);
        String pr, lc, rc;
        file >> pr >> lc >> rc;
        file.close();
        int balance = balance_Factor(root); // checking balance factor
        int left = balance_Factor(lc);
        int right = balance_Factor(rc); // checking balance factor
        if (pr == null)
        {
            Root = root;
        }
        if (balance < -1 && left <= 0) // checking balance factor
        {
            right_rotate(root);
        }
        else if (balance > 1 && right >= 0) // checking balance factor 
        {
            left_rotate(root);
        }
        else if (balance < -1 && left > 0) // checking balance factor
        {
            left_rotate(lc);
            right_rotate(root);
        }
        else if (balance > 1 && right < 0)  // checking balance factor
        {
            right_rotate(rc);
            left_rotate(root);
        }
        set(pr);
    }
    String search(String& data)
    {
        return search_helper(Root, data);
    }
    String search_helper(String& root, String& data)
    {
        if (root == "nullptr") // root null
        {
            return "nullptr";
        }
        if (root == data)// root eq data
        {
            return root;
        }
        if (root > data)  // root > dat
        {
            return search_helper(root, data);
        }
        else
        {
            return search_helper(root, data);
        }
    }
    void display(String& root, int count)
    {
        if (root == "nullptr")
        {
            cout << "Tree is empty." << endl;
            return;
        }
        int h = calculateHeight(count);
        int spaces = pow(2, h) - 1;
        spaces /= 2;

        for (int i = 1; i <= h; i++)
        {
            printLevel(root, i, spaces);
            cout << endl;
            spaces /= 2;
        }
    }
    void printLevel(String& root, int level, int spaces)
    {
        if (root == "nullptr")
        {
            cout << string(spaces, ' ') << " ";
            return;
        }

        if (level == 1)
        {
            cout << string(spaces, ' ');

             //Open file to read node data
            fstream file;
            file.open(root.data, ios::in);

            String pr, lc, rc;
            file >> pr >> lc >> rc;
            file.close();

            cout << root;
        }
        else if (level > 1)
        {
            fstream file;
            file.open(root.data, ios::in);
            String pr, lc, rc;
            file >> pr >> lc >> rc;
            file.close();

            // Recur for left and right subtrees
            printLevel(lc, level - 1, spaces / 2);
            printLevel(rc, level - 1, spaces / 2);
        }
    }
    int calculateHeight(int nodes)
    {
        if (nodes <= 0)
        {
            return 0;
        }
        int h = 0;
        int N_h_minus_1 = 1;
        int N_h_minus_2 = 0;
        int N_h = 1;
        while (N_h <= nodes)
        {
            h++;
            N_h = N_h_minus_1 + N_h_minus_2 + 1;
            N_h_minus_2 = N_h_minus_1;
            N_h_minus_1 = N_h;
        }
        return h;
    }
};

#pragma once
#include <iostream>
//#include<queue>
//#include"String.h"
//#include<iomanip>
using namespace std;

//Linked List class for duplicates insertion
class BNode {
public:
    String value;
    BNode* next;

    BNode(const String& val) {
        value = val;
        next = nullptr;
    }
};

class LinkedList
{
public:
    BNode* head;

    LinkedList()
    {
        head = nullptr;
    }
    void insert(const String& val)
    {
        BNode* newBNode = new BNode(val);
        if (head == nullptr)
        {
            head = newBNode;
        }
        else {
            BNode* current = head;
            while (current->next != nullptr)
            {
                current = current->next;
            }
            current->next = newBNode;
        }
    }
};

class bTreeBNode
{
public:
    LinkedList* list;
    String* keys;
    String* value;
    String place;
    int order;
    bTreeBNode** children;
    int keycount;
    bTreeBNode(int order = 3)
    {
        keys = new String[order];
        value = new String[order];
        keycount = 0;
        this->order = order;
        children = new bTreeBNode * [order + 1];
        for (int i = 0; i < order + 1; i++) {
            children[i] = nullptr;
        }
        list = new LinkedList[order];
        for (int i = 0; i < order; i++) {
            list[i].head = nullptr;
        }
    }

};

class bTree
{
public:
    bTreeBNode* root;
    bool flag;
    int order;
    int count = 0;

    // Constructors
    bTree() {
        order = 3;
        root = nullptr;
        flag = false;
    }

    bTree(int order) {
        this->order = order;
        root = nullptr;
        flag = false;
    }

    // Returns the root node
    bTreeBNode* get_root() {
        return this->root;
    }

    // Returns the first key in root node
    String get_top()
    {
        return this->root->keys[0];
    }

    void insert(String& item, String& value)
    {
        if (filesystem::exists(item.data)) // If node already exists
        {
            ofstream f;
            f.open(item.data, ios::app);
            f << endl << value;
            f.close();
            return;
        }
        else
        {
            fstream file;
            file.open(item.data, ios::out);
            file << value << endl;
            file.close();
        }
        bTreeBNode* check_if_root = nullptr;
        check_if_root = insertion(item, value, root, root, 0);
        //Check if root is updated
        if (flag == false)
        {
            root = check_if_root;
        }
    }

    void inOrder() {
        inOrder_Recursive(root);
        cout << endl;
    }

    BNode* search(const String& searchItem, String& path) {
        bTreeBNode* temp = root;
        int i = 0;
        while (temp != nullptr) {

            if (temp->keys[i] == searchItem) {
                if (temp->list[i].head == nullptr) {
                    // if duplicates doesnt exist 
                    path = temp->value[i];
                    return nullptr;
                }
                else {
                    return temp->list[i].head; //return the list head
                }
            }
            else if (temp->keys[i] > searchItem)
            {
                temp = temp->children[i]; i = 0;
            }
            else if (i + 1 == temp->keycount)
            {
                temp = temp->children[i + 1]; i = 0;
            }
            else if (temp->keys[i] <searchItem && temp->keys[i + 1]> searchItem)
            {
                temp = temp->children[i + 1];
                i = 0;
            }
            else
                i++;
            if (temp == nullptr)
                return nullptr;
            if (i == temp->keycount)
                i = 0;
        }
        return nullptr;
    }

    void printTree() {
        print(root, 0, true);
    }

    void Delete(const String& item)
    {
        deletion(item, root, root, 0, 0);
    }

    bTreeBNode* insertion(const String& item, const String& value, bTreeBNode* ptr, bTreeBNode* parent, int i) {
        // If the current node is null (empty), create a new node and insert the key
        if (ptr == nullptr)
        {
            bTreeBNode* newnode = new bTreeBNode(order);
            ptr = newnode;
            ptr->keys[0] = item;
            ptr->value[0] = value;
            ptr->keycount++;
            return ptr;
        }
        else
        {
            if (ptr->keycount == i + 1)
            { // if next element doesnt exist 
                if (ptr->children[i])
                { // If the current node has a child, recursively insert into the appropriate child
                    if (ptr->keys[i] > item)
                    {
                        insertion(item, value, ptr->children[i], ptr, 0); //left child
                    }
                    else
                    {
                        insertion(item, value, ptr->children[i + 1], ptr, 0); // right child 
                    }
                }
                else
                { // If the node doesn't have a child, increment the key count and insert the item
                    ptr->keycount++;
                    Sort(ptr, item, value);
                }
            }
            else if (ptr->keys[i] > item && ptr->keycount <= order)
            { // If the item is less than the current key and there's space in the current node
                if (ptr->children[i]) // If the current node has a child, move to the child
                {
                    insertion(item, value, ptr->children[i], ptr, 0);
                }
                else
                {
                    // If the node doesn't have a child, increment the key count and insert the item
                    ptr->keycount++;
                    Sort(ptr, item, value);
                }
            }
            else if (ptr->keys[i] < item)
            { // If the item is greater than the current key, recursively check the next element in the keys array
                insertion(item, value, ptr, parent, i + 1); // check next element in keys array
            }

        }
        if (ptr->keycount == order)
        {  // If the max order is reached, perform splitting
            bTreeBNode* temp = Split(ptr, parent, i);
            if (ptr == parent)
            { // If the current node becomes the parent after splitting, update the root
                root = temp;
                flag = true;
                return root;
            }
            // Update the current node
            ptr = temp;
            return ptr;
        }
        return ptr;
    }

    bTreeBNode* Split(bTreeBNode* ptr, bTreeBNode* parent, int i)
    {

        // Find the middle element of the current node
        int mid = Mid(ptr->keys, ptr->keycount);
        String middle_key = ptr->keys[mid];
        String middle_val = ptr->value[mid];
        LinkedList node(ptr->list[mid]);
        // Create a new left child node
        bTreeBNode* leftChild = new bTreeBNode(order);
        int j = 0, k = 0;
        while (ptr->keys[k] < ptr->keys[mid]) {
            leftChild->keys[j] = ptr->keys[k];
            leftChild->value[j] = ptr->value[k];
            leftChild->list[j] = ptr->list[k];
            leftChild->children[j] = ptr->children[k];
            k++; j++;
            leftChild->keycount++;
        }
        leftChild->children[j] = ptr->children[k];
        k++;

        // Create a new right child node
        bTreeBNode* rightChild = new bTreeBNode(order);
        j = 0;
        while (k < ptr->keycount) {
            rightChild->keys[j] = ptr->keys[k];
            rightChild->value[j] = ptr->value[k];
            rightChild->list[j] = ptr->list[k];
            rightChild->children[j] = ptr->children[k];
            k++; j++; rightChild->keycount++;
        }
        rightChild->children[j] = ptr->children[k];

        // Remove the middle element from the current node
        remove(ptr, ptr->keys[mid]);
        //ptr->keycount--;

        if (ptr == parent) {
            // Create a new parent node and set it as the root
            bTreeBNode* temp = new bTreeBNode(order);
            temp->keys[0] = middle_key;
            temp->value[0] = middle_val;
            temp->list[0] = node;
            temp->keycount++;
            temp->children[0] = leftChild;
            temp->children[1] = rightChild;
            return temp;
        }
        // If the current node is not the root
        parent->keycount++;
        Sort(parent, middle_key, middle_val);
        //Find the position of middle element
        for (i = 0; i < parent->keycount; i++) {
            if (parent->keys[i] == middle_key) {
                break;
            }
        }
        // Shift right after i + 1 to make space for the right child
        j = parent->keycount;
        while (j > i + 1) {
            parent->children[j] = parent->children[j - 1];
            j--;
        }
        // Update the parent's children pointers to include the left and right children
        parent->children[i] = leftChild;
        parent->children[i + 1] = rightChild;

        return parent;

    }

    void inOrder_Recursive(bTreeBNode* root) {

        int i;
        if (root != nullptr) {
            for (i = 0; i < root->keycount; i++) {
                inOrder_Recursive(root->children[i]);
                if (root->list[i].head != nullptr) {
                    BNode* ptr = root->list[i].head;
                    while (ptr != nullptr) {
                        cout << root->keys[i] << " " << ptr->value << " , ";
                        ptr = ptr->next;
                    }
                }
                else
                    cout << root->keys[i] << " " << root->value[i] << " , ";

            }

            inOrder_Recursive(root->children[i]);
        }
    }

    void Sort(bTreeBNode* ptr, String item, String value) {
        int i = 0;
        bool inserted = false; int index = 0;
        // Find the correct position for the new key
        while (i < ptr->keycount) {
            // If we are at the last position and the key has not been inserted, place it at the end
            if (i + 1 == ptr->keycount && !inserted) {
                ptr->keys[i] = item;
                ptr->value[i] = value;
                break;
            }
            if (ptr->keys[i] > item) {
                if (!inserted) {
                    index = i;
                    inserted = true;
                    break;
                }
            }
            i++;
        }
        // Right-shift elements after the determined index to make space for the new key
        if (inserted) {
            i = ptr->keycount - 2;
            while (i >= index) {
                ptr->keys[i + 1] = ptr->keys[i];
                ptr->value[i + 1] = ptr->value[i];
                ptr->list[i + 1] = ptr->list[i];
                i--;
            }
            if (inserted) {
                ptr->keys[index] = item;
                ptr->value[index] = value;
                ptr->list[index].head = nullptr;
            }
        }
    }

    int Mid(String arr[], int size) {
        int i = 0;
        if (size % 2 != 0) //odd
            i = size / 2;
        else
            i = size / 2 - 1; //even
        return i;
    }

    void remove(bTreeBNode* ptr, String num) {
        bool flag = false;
        int i = 0;
        for (i = 0; i < ptr->keycount - 1; i++) {
            if (ptr->keys[i] == num) {
                flag = true;
            }
            if (flag) {
                ptr->keys[i] = ptr->keys[i + 1];
                ptr->value[i] = ptr->value[i + 1];
                ptr->list[i] = ptr->list[i + 1];
            }
        }
        if (ptr->keys[i] == num)
            flag = true;
        if (i == ptr->keycount - 1 && flag == true) {
            ptr->keys[i] = "";
            ptr->value[i] = "";
            ptr->list[i].head = nullptr;
            ptr->keycount--;
        }
    }

    void merge(bTreeBNode*& parent, bTreeBNode*& ptr, int loc, String key) {
        bool left = false;
        bool right = false;

        if (loc > 0)
            left = true;
        if (loc <= parent->keycount - 1)
            right = true;

        if (left) {
            bTreeBNode* merged = new bTreeBNode(order);
            int j = 0; int k = 0;
            //left child
            while (k < parent->children[loc - 1]->keycount) {
                merged->keys[j] = parent->children[loc - 1]->keys[k];
                merged->value[j] = parent->children[loc - 1]->value[k];
                merged->list[j] = parent->children[loc - 1]->list[k];
                merged->children[j] = parent->children[loc - 1]->children[k];
                k++; j++;
            }
            merged->children[j] = parent->children[loc - 1]->children[k];
            //parent key
            merged->keys[j] = parent->keys[loc - 1];
            merged->value[j] = parent->value[loc - 1];
            merged->list[j] = parent->list[loc - 1];
            j++;
            k = 0;
            //right child
            while (k < ptr->keycount) {
                merged->keys[j] = parent->children[loc]->keys[k];
                merged->value[j] = parent->children[loc]->value[k];
                merged->list[j] = parent->children[loc]->list[k];
                merged->children[j] = parent->children[loc]->children[k];
                k++; j++;
            }
            merged->children[j] = parent->children[loc]->children[k];
            merged->keycount = parent->children[loc - 1]->keycount + parent->children[loc]->keycount + 1;
            remove(merged, key);
            // remove the parent key
            remove(parent, parent->keys[loc - 1]);
            k = loc;
            parent->children[loc - 1] = merged;
            ptr = parent->children[loc - 1];
            if (parent->keycount != 0) {
                while (k < parent->keycount + 1) {
                    parent->children[k] = parent->children[k + 1];
                    k++;
                }
                parent->children[k] = nullptr;
            }
            else
                parent->children[1] = nullptr;

        }
        else if (right) {
            bTreeBNode* merged = new bTreeBNode(order);
            int j = 0; int k = 0;
            //left child
            while (k < ptr->keycount) {
                merged->keys[j] = ptr->keys[k];
                merged->value[j] = ptr->value[k];
                merged->list[j] = ptr->list[k];
                merged->children[j] = ptr->children[k];
                k++; j++;
            }
            merged->children[j] = ptr->children[k];
            //parent key
            merged->keys[j] = parent->keys[loc];
            merged->value[j] = parent->value[loc];
            merged->list[j] = parent->list[loc];
            j++;
            //right child
            k = 0;
            while (k < parent->children[loc + 1]->keycount) {
                merged->keys[j] = parent->children[loc + 1]->keys[k];
                merged->value[j] = parent->children[loc + 1]->value[k];
                merged->list[j] = parent->children[loc + 1]->list[k];
                merged->children[j] = parent->children[loc + 1]->children[k];
                k++; j++;
            }
            merged->children[j] = parent->children[loc + 1]->children[k];

            merged->keycount = parent->children[loc + 1]->keycount + ptr->keycount + 1;
            remove(merged, key);
            // remove the parent key
            remove(parent, parent->keys[loc]);
            k = loc + 1;
            parent->children[loc] = merged;
            ptr = parent->children[loc];
            if (parent->keycount != 0) {
                while (k < parent->keycount + 1) {
                    parent->children[k] = parent->children[k + 1];
                    k++;
                }
                parent->children[k] = nullptr;
            }
            else {
                parent->children[1] = nullptr;
            }

        }
    }

    void print(bTreeBNode* root, int indent, bool last) {
        if (root == nullptr)
            return;

        cout << setw(indent);
        if (last) {
            cout << "\\-";
            indent += 4;
        }
        else {
            cout << "|-";
            indent += 4;
        }

        for (int i = 0; i < root->keycount; i++) {
            cout << root->keys[i] << " ";
        }
        cout << endl;

        for (int i = 0; i <= root->keycount; i++) {
            print(root->children[i], indent, i == root->keycount);
        }
    }

    void deletion(const String& key, bTreeBNode* ptr, bTreeBNode* parent, int i, int loc) {

        bool flag = false;
        bool check = false;
        if (ptr == nullptr) { // if key doesnt exist
            return;
        }
        else if (ptr->keys[i] == key) {
            if (ptr->children[i] == nullptr) {
                flag = true;
                if (ptr == root && ptr->keycount == 1) {
                    root = nullptr;
                    return;
                }
            }
            else {
                //Predecessor
                bool left = false;
                bool right = false;
                if (loc >= 0)
                    left = true;
                if (loc <= ptr->keycount - 1)
                    right = true;
                if (left) {
                    bTreeBNode* temp;
                    temp = ptr;
                    bTreeBNode* temp2(ptr);
                    temp2 = temp2->children[i];
                    String max;
                    while (temp2->children[i] != nullptr) {
                        temp2 = temp2->children[temp2->keycount];
                    }
                    max = temp2->keys[temp2->keycount - 1];
                    String val = temp2->value[temp2->keycount - 1];
                    LinkedList node(temp2->list[temp2->keycount - 1]);
                    temp2->keys[temp2->keycount - 1] = temp->keys[i];
                    temp2->list[temp2->keycount - 1] = temp->list[i];
                    temp2->value[temp2->keycount - 1] = temp->value[i];
                    temp->keys[i] = max;
                    temp->list[i] = node;
                    temp->value[i] = val;
                    check = true;
                    deletion(key, ptr->children[i], ptr, 0, i);
                }
                if (right && check == false) {
                    //Successor
                    bTreeBNode* temp;
                    temp = ptr;
                    bTreeBNode* temp2(ptr);
                    temp2 = temp2->children[i + 1];
                    String min;
                    while (temp2->children[i] != nullptr) {
                        temp2 = temp2->children[0];
                    }
                    min = temp2->keys[0];
                    String val = temp2->value[0];
                    LinkedList node(temp2->list[0]);
                    temp2->keys[0] = temp->keys[i];
                    temp2->list[0] = temp->list[0];
                    temp2->value[0] = temp->value[0];
                    temp->keys[i] = min;
                    temp->list[i] = node;
                    temp->value[i] = val;
                    deletion(key, ptr->children[i + 1], ptr, 0, i + 1);
                }
            }
        }
        else if (ptr->keys[i] > key) {
            deletion(key, ptr->children[i], ptr, 0, i);
        }
        else if (i + 1 == ptr->keycount) {
            deletion(key, ptr->children[i + 1], ptr, 0, i + 1);
        }
        else if (ptr->keys[i] <key && ptr->keys[i + 1]> key) {
            deletion(key, ptr->children[i + 1], ptr, 0, i + 1);
        }
        else {
            deletion(key, ptr, parent, i + 1, i + 1);
        }

        //if key is in leaf node
           // if leaf node contains more than min no of keys 
        if (flag == true || (ptr->keycount < (order + 1) / 2 - 1 && ptr != root)) {
            if (ptr->keycount > (order + 1) / 2 - 1 || ptr == root) {
                remove(ptr, key);
            }
            // if leaf node contains min no of keys
            else if (ptr->keycount <= (order + 1) / 2 - 1) {
                //borrow from left sibling if left sibling contains more than min keys
                bool left = false;
                bool right = false;
                bool cont = true;
                bTreeBNode* location(parent);
                int j = 0;
                while (location->children[j] != ptr) {
                    j++;
                    if (location->children[j] == nullptr) {
                        j = loc;
                        cont = false;
                        break;
                    }
                }
                loc = j;
                if (loc > 0 && cont)
                    left = true;
                if (loc <= parent->keycount - 1 && cont)
                    right = true;
                if (left == true && parent->children[loc - 1]->keycount > (order + 1) / 2 - 1) {
                    //Transfer max value of sibling to its parent and max value of parent to ptr and then remove key
                    String max_c = parent->children[loc - 1]->keys[(parent->children[loc - 1]->keycount) - 1];
                    String max_cv = parent->children[loc - 1]->value[(parent->children[loc - 1]->keycount) - 1];
                    String max_p = parent->keys[loc - 1];
                    String max_pv = parent->value[loc - 1];
                    bTreeBNode* right = parent->children[loc - 1]->children[parent->children[loc - 1]->keycount];
                    parent->children[loc - 1]->children[parent->children[loc - 1]->keycount] = nullptr;

                    remove(parent->children[loc - 1], max_c);
                    remove(parent, max_p);

                    parent->keycount++;
                    Sort(parent, max_c, max_cv);
                    ptr->keycount++;
                    Sort(ptr, max_p, max_pv);
                    remove(ptr, key);
                    // relocate
                    int j = ptr->keycount;
                    while (j > 0) {
                        ptr->children[j] = ptr->children[j - 1];
                        j--;
                    }
                    ptr->children[0] = right;
                }

                else if (right && parent->children[loc + 1]->keycount > (order + 1) / 2 - 1) {
                    //Transfer in value of sibling to its parent and in value of parent to ptr and then remove key
                    String min_c = parent->children[loc + 1]->keys[0];
                    String min_cv = parent->children[loc + 1]->value[0];
                    String min_p = parent->keys[loc];
                    String min_pv = parent->value[loc];
                    bTreeBNode* left = parent->children[loc + 1]->children[0];

                    remove(parent->children[loc + 1], min_c);
                    remove(parent, min_p);

                    parent->keycount++;
                    Sort(parent, min_c, min_cv);
                    ptr->keycount++;
                    Sort(ptr, min_p, min_pv);
                    remove(ptr, key);
                    // relocate
                    ptr->children[ptr->keycount] = left;
                    int j = 0;
                    while (j < parent->children[loc + 1]->keycount + 1) {
                        parent->children[loc + 1]->children[j] = parent->children[loc + 1]->children[j + 1];
                        j++;
                    }
                    parent->children[loc + 1]->children[j] = nullptr;
                }
                else if (cont) {
                    //Merge the node with left sibling if exists
                    merge(parent, ptr, loc, key);

                    if (parent == root && parent->keycount == 0) {
                        root = parent->children[0];
                    }
                }
            }
        }
    }
};

#pragma once
#include <iostream>
//#include "Btree.h"
//#include "String.h"
//#include "AVL.h"
#include <filesystem>
#include <fstream>
#include <cstring>
//#include "RedBlack.h"
//#include "Merkle.h"
#include <chrono>
using namespace std;

const String RED = "\033[31m";
const String RESET = "\033[0m";
const String BLUE = "\033[34m";
const String GREEN = "\033[32m";
struct Repo
{
    String Name;// names of repositories
    String Branches[100];// branches in the repository
    int branch_count = 0;// count of branches
    void add(String& branch)
    {
        for (int i = 0; i < branch_count; i++)
        {
            if (Branches[i] == branch)
            {
                current_branch = Branches[i];
                return;
            }
        }
        Branches[branch_count] = branch;
        branch_count++;
    }
    String current_branch;// current branch
    String commit_file = "commit.txt";// commit file
    String main = "Main Tree.txt";// main tree file
};
class command
{
private:
    Repo* Repo_names = new Repo[100];// names of repositories
    int repo_count;//count of repositories
    AVL* avl = new AVL[100];// AVL trees
    int avl_count;// count of AVL trees
    RedBlack rb[100];// RedBlack trees
    int rb_count;// count of RedBlack trees
    bTree btree[100];// B trees
    int btree_count;// count of B trees
    int count = 1;// for columns
    int tree_choice;// for tree choice
    String* columns = new String[100];// for columns
    Repo current_repo;// current repository
    String curr_column;// current column
    filesystem::path projectRoot;// project root
    bool flag; // true for SHA, flase for inst
public:
    command()
    {
        repo_count = 0;
        avl_count = 0;
        rb_count = 0;
        btree_count = 0;
        projectRoot = filesystem::current_path();// project root
        show();
    }
    void show()
    {
        cout << BLUE;
        cout << "=============================================" << endl;
        cout << "||                                          ||" << endl;
        cout << "||                 Commands                 ||" << endl;
        cout << "||                                          ||" << endl;
        cout << "=============================================" << endl;
        cout << RESET;
        cout << RED;
        cout << "1.Initialize a new repository" << endl;
        cout << "2.Create a new branch" << endl;
        cout << "3.Switch to a branch" << endl;
        cout << "4.Commit changes" << endl;
        cout << "5.Display all branches" << endl;
        cout << "6.Delete a branch" << endl;
        cout << "7.Merge branches" << endl;
        cout << "8.Visualize the tree" << endl;
        cout << "9.Display the commit history" << endl;
        cout << "10.Display current branch" << endl;
        cout << "11.Save the repository" << endl;
        cout << "12.Load the repository" << endl;
        cout << "13.Search Files" << endl;
        cout << "14.Exit" << endl;
        int n;
        cout << "Enter your choice : ";
        cin >> n;
        cout << RESET;
        while (n < 1 && n > 14)
        {
            cout << "Teri MKS, invalid mat dal" << endl;
            cout << "Enter your choice : ";
            cin >> n;
        }
        cin.ignore();
        play(n);
    }
    void play(int n)
    {
        if (n == 1)
        {
            filesystem::current_path(projectRoot);// goes back to project root 
            cout << "Enter the name of new repository : ";
            String name;
            cin >> name;
            Repo_names[repo_count].Name = name;// adds the name of repository
            current_repo = Repo_names[repo_count];// current repository
            repo_count++;// increments the count of repositories
            filesystem::create_directory(name.data);// creates the repository
            filesystem::current_path(name.data);// goes to the repository
            cout << "Repository created successfully." << endl;
            cout << "Enter branch name : ";
            String branch;
            cin >> branch;
            filesystem::create_directory(branch.data);// creates the branch
            current_repo.add(branch);// adds the branch
            filesystem::current_path(branch.data);// goes to the branch
            cout << "Branch created successfully." << endl;// branch created
            current_repo.current_branch = branch;
            fstream file(current_repo.main.data, ios::out);// creates the main tree file
            file << "The main tree is in branch " << branch << endl;
            file.close();
            make_tree();// makes the tree
        }
        else if (n == 2)
        {
            cout << "Enter the name of the branch : ";
            String branch;
            cin >> branch;
            filesystem::path source = filesystem::current_path();// current path
            filesystem::current_path(current_repo.Name.data);// goes to the repository
            filesystem::create_directory(branch.data);// creates the branch
            cout << "Branch created successfully." << endl;
            filesystem::current_path(branch.data);// goes to the branch
            filesystem::path dest = filesystem::current_path();// current path
            cout << "Branch created successfully." << endl;
            current_repo.current_branch = branch;
            current_repo.add(branch);// adds the branch
            for (const auto& entry : filesystem::directory_iterator(source)) // iterates through the directory
            {
                String fileName = entry.path().filename().string().c_str(); // gets the file name
                filesystem::path destinationPath = dest / entry.path().filename();// destination path
                filesystem::copy(entry, destinationPath, filesystem::copy_options::overwrite_existing);// copies the file
            }
        }
        else if (n == 3)
        {
            Switch();// switches the branch
        }
        else if (n == 4)
        {
            cout << "Do you want to delete a file or add a file (whole file) ? (y/n) : ";
            char ch;
            cin >> ch;
            cin.ignore();
            filesystem::path source = filesystem::current_path();// current path
            cout << "Enter the name of new branch : ";
            String branch;
            cin >> branch;
            filesystem::current_path(filesystem::current_path().parent_path());// goes to the repository
            filesystem::create_directory(branch.data);// creates the branch
            current_repo.add(branch);// adds the branch
            filesystem::current_path(branch.data);// goes to the branch
            filesystem::path dest = filesystem::current_path();// current path
            cout << "Branch created successfully." << endl;
            current_repo.current_branch = branch;
            for (const auto& entry : filesystem::directory_iterator(source))// iterates through the directory
            {
                String fileName = entry.path().filename().string().c_str();// gets the file name
                if (fileName("hash") == -1)// store files other than hash files
                {
                    filesystem::path destinationPath = dest / entry.path().filename();// destination path
                    filesystem::copy(entry, destinationPath, filesystem::copy_options::overwrite_existing);// copies the file
                }
            }
            if (ch == 'y' || ch == 'Y')
            {
                cout << "Do you want to delete or add a file? (d/a) : ";
                char ch;
                cin >> ch;
                cin.ignore();
                cout << "Keep in mind the file name is a " << curr_column.data << endl;// reminder
                cout << "Enter the name of the file : ";
                String a;
                cin >> a;
                a + ".txt";
                if (ch == 'd' || ch == 'D')
                {
                    whole_file_delete(a);// deletes the file
                }
                else if (ch == 'a' || ch == 'A')
                {
                    whole_file_add(a);// adds the file
                }
                fstream file1;
                file1.open("root.txt", ios::app);// opens the file
                if (n == 1)
                {
                    file1 << "avl\n";
                    file1 << avl[avl_count].Root << endl;
                    file1 << avl[avl_count].count << endl;// writes the count
                    file1 << curr_column << endl;// writes the column
                    for (int i = 0; i < count; i++)
                    {
                        file1 << columns[i] << ",";// writes the columns
                    }
                    file1 << endl;
                    file1 << flag;// writes the flag
                    file1.close();
                }
                else if (n == 2)
                {
                    //
                    file1 << btree[btree_count].count << endl;
                    file1 << curr_column << endl;
                    for (int i = 0; i < count; i++)
                    {
                        file1 << columns[i] << ",";
                    }
                    file1 << endl;
                    file1 << flag;
                    file1.close();
                    //btree[btree_count].preorder();
                }
                else
                {
                    file1 << "rb\n";
                    file1 << rb[rb_count].Root << endl;
                    file1 << rb[rb_count].count << endl;
                    file1 << curr_column << endl;
                    for (int i = 0; i < count; i++)
                    {
                        file1 << columns[i] << ",";
                    }
                    file1 << endl;
                    file1 << flag;
                    file1.close();
                }
            }
            else
            {
                cout << "Do you want to add, update or delete a record? (a/u/d) : ";
                char ch;
                cin >> ch;
                cin.ignore();
                cout << "Keep in mind the file name is a " << curr_column.data << endl;
                cout << "Enter the name of the file : ";
                String a;
                cin >> a;
                a + ".txt";
                if (filesystem::exists(a.data))
                {
                    if (ch == 'u' || ch == 'U')
                    {
                        part_file_update(a);// updates the file
                    }
                    else if (ch == 'd' || ch == 'D')
                    {
                        part_file_delete(a);// deletes the file
                    }
                    else
                    {
                        part_file_add(a);// adds the file
                    }
                }
                else
                {
                    cout << "Error: File does not exist." << endl;
                    return;
                }
            }
            filesystem::path current = filesystem::current_path();
            filesystem::current_path(filesystem::path(".."));//goes one back
            fstream file;
            file.open(current_repo.commit_file.data, ios::app);
            auto end = chrono::system_clock::now();// time
            time_t end_time = chrono::system_clock::to_time_t(end);
            cout << "Write a message for the commit : ";
            String message;// message
            cin >> message;
            //cin.ignore();
            char buffer[26];
            ctime_s(buffer, sizeof buffer, &end_time);
            file << buffer << " : " << message << " in branch " << current_repo.current_branch.data << endl;
            file.close();
            filesystem::current_path(current);
            merkle m;
            fstream f;
            f.open("root.txt", ios::in);
            String a, b;
            int  c;
            f >> a >> b >> c;
            f.close();
            bool f1 = false;
            if (a == "rb")
            {
                f1 = true;// first line is different
            }
            m.makeMerkle(b, c, f1, flag);
        }
        else if (n == 5)
        {
            display_branches();// displays the branches
        }
        else if (n == 6)
        {
            cout << "Enter name of branch you want to delete : ";
            String branchName;
            cin >> branchName;
            filesystem::current_path("..");
            filesystem::path branchPath = filesystem::current_path() / branchName.data;// path of branch
            if (filesystem::exists(branchPath))
            {
                filesystem::remove_all(branchPath);// deletes the branch
                std::cout << "Branch '" << branchName << "' deleted successfully." << std::endl;
            }
            else
            {
                std::cout << "Branch '" << branchName << "' does not exist." << std::endl;
            }
            Switch();
        }
        else if (n == 7)
        {
            filesystem::current_path("..");
            display_branches();
            cout << "Enter name of branch you want to merge : \n";
            cout << "Branch 1: ";
            String branchName;
            cin >> branchName;
            cout << "Branch 2: ";
            String branchName2;
            cin >> branchName2;
            if (checkcorruption(branchName, branchName2))// checks for corruption
            {
                merge(branchName, branchName2);// merges the branches
            }
            else
            {
                cout << "No changes/corruption detected between branches.";//very clean
            }
        }
        else if (n == 8)
        {
            fstream file;
            file.open("root.txt", ios::in);
            String type, root, column, cl, dummy;
            int count1;
            file >> type >> root >> count1 >> dummy >> column >> cl;
            file.close();
            if (type == "avl")
            {
                tree_choice = 1;
            }
            else if (type == "btree")
            {
                tree_choice = 2;
            }
            else
            {
                tree_choice = 3;
            }
            if (tree_choice == 1)
            {
                cout << GREEN;
                avl[avl_count].Root = root;
                avl[avl_count].display(avl[avl_count].Root, count1);// displays the AVL tree
                cout << RESET;
            }
            else if (tree_choice == 2)
            {
                btree[btree_count - 1].printTree();
            }
            else
            {
                //rb[rb_count].display(rb[rb_count].Root);
            }
        }
        else if (n == 9)
        {
            cout << "The commit history is : " << endl;
            filesystem::path current = filesystem::current_path();// current path
            filesystem::current_path(filesystem::path(".."));
            fstream file(current_repo.commit_file.data, ios::in);// opens the commit file
            while (!file.eof())
            {
                String a;
                file >> a;
                cout << a << endl;
            }
            file.close();
        }
        else if (n == 10)
        {
            cout << "The contents of current branch are : " << endl;// displays the contents of current branch
            for (const auto& entry : filesystem::directory_iterator(filesystem::current_path()))// iterates through the directory
            {
                String fileName = entry.path().filename().string().c_str();
                cout << fileName << endl;
            }
        }
        else if (n == 11)
        {
            fstream file;
            filesystem::path current = filesystem::current_path();// current path
            filesystem::current_path(projectRoot);// goes to project root
            file.open("Repo names.txt", ios::app);// opens the file
            if (file.tellp() != 0)
            {
                file << endl;
            }
            file << current_repo.Name;// writes the name of repository
            file.close();
            filesystem::current_path(current);
            cout << "Repositry Saved in file" << endl;
        }
        else if (n == 12)
        {
            fstream file;
            filesystem::current_path(projectRoot);// goes to project root
            file.open("Repo names.txt", ios::in);// opens the file
            if (file.peek() == EOF)
            {
                cout << "Error: No repositry saved." << endl;
                return;
            }
            else
            {
                String arr[100];
                int count1 = 0;
                while (!file.eof())
                {
                    String a;
                    file >> a;
                    arr[count1++] = a;
                    cout << count1 << "." << a << endl;
                }
                file.close();
                cout << "Enter choice of repositry you want to load (number) : ";
                int c;
                cin >> c;
                while (c < 0 && c > count1)
                {
                    cout << "Invalid, enter again : ";
                    cin >> c;
                }
                cout << "You chose the repositry : " << arr[c - 1].data << endl;// chose the repository
                filesystem::current_path(arr[c - 1].data);// goes to the repository
                Repo_names[repo_count++].Name = arr[c - 1].data;// adds the repository
                current_repo.Name = arr[c - 1].data;// current repository
                display_branches();// displays the branches
                cin.ignore();
                Switch();// switches the branch
                fstream file;
                file.open("root.txt", ios::in);// opens the file
                String type, root, column, cl, dummy;
                int count2;
                file >> type >> root >> count2 >> dummy >> column >> cl >> flag;
                file.close();
                curr_column = column;// current column
                char* context = nullptr;
                char* token = strtok_s(cl.data, ",", &context);
                count = 1;
                while (token)// tokenizes the string
                {
                    columns[count - 1] = token;// stores the columns
                    token = strtok_s(nullptr, ",", &context);
                    count++;
                }
            }
        }
        else if (n == 13)
        {
            cout << "Give me the range you want to search from";
            String arr[2];
            for (int i = 0; i < 2; i++)
            {
                cin >> arr[i];
            }
            String* ptr = new String[10];
            cout << "Is the range in the file name? : ";
            char ch;
            cin >> ch;
            cin.ignore();
            int c;
            if (ch == 'y' || ch == 'Y')
            {
                c = store(ptr, arr, 2, true);
            }
            else
            {
                c = store(ptr, arr, 2, false);
            }
            for (int i = 0; i < c; i++)
            {
                cout << ptr[i] << " ";
            }
            cout << endl;
        }
        else if (n == 14)
        {
            return;
        }
        show();
    }
    int store(String*& ptr, String ptr1[], int n, bool flag)
    {
        fstream file;
        int c = 0;
        int count1 = 10;
        for (const auto& entry : filesystem::directory_iterator(filesystem::current_path()))
        {
            String fileName = entry.path().filename().string().c_str();
            if (flag)
            {
                String b = fileName;
                b - ".txt";
                if (b.check(b, ptr1, 2))
                {
                    ptr[c++] = fileName;
                    if (count1 == c)
                    {
                        increase(ptr, count);
                    }
                }
            }
            else
            {
                file.open(fileName.data, ios::in);
                if (file.is_open())
                {
                    String line;
                    while (!file.eof())
                    {
                        String A;
                        file >> A;
                        if (file.peek() != EOF)
                        {
                            A = A + '\n';
                        }
                        line + A;
                    }
                    file.close();
                    if (line.check(line, ptr1, n))
                    {
                        ptr[c++] = fileName;
                        if (count1 == c)
                        {
                            increase(ptr, count);
                        }
                    }
                }
            }
        }
        return c;
    }
    void increase(String*& ptr, int& count)
    {
        String* a = new String[count * 2];
        for (int i = 0; i < count; i++)
        {
            a[i] = ptr[i];
        }
        count *= 2;
        ptr = a;
    }
    void Switch()
    {
        cout << "Enter the name of the branch you want to switch to : ";
        String branch;
        cin >> branch;
        int i;
        for (i = 0; i < current_repo.branch_count; i++)// iterates through the branches
        {
            if (current_repo.Branches[i] == branch)// checks if branch exists
            {
                break;
            }
        }
        if (i == current_repo.branch_count)// branch does not exist
        {
            cout << "Error: Branch does not exist." << endl;
            return;
        }
        filesystem::current_path(branch.data);// goes to the branch
        cout << "Switched to branch " << branch << endl;
        current_repo.current_branch = branch;// current branch
    }
    void display_branches()
    {
        cout << "The branches in repository " << current_repo.Name << " are: " << endl;// displays the branches
        for (const auto& entry : filesystem::directory_iterator(filesystem::current_path()))
        {
            if (filesystem::is_directory(entry))// checks if directory
            {
                String folderName = entry.path().filename().string().c_str();
                cout << folderName << " ";
                current_repo.add(folderName);// adds the branch
            }
        }
        cout << endl;
    }
    void make_tree()
    {
        //cin.ignore();
        cout << "Enter the name of the CSV file: ";
        String fileName;// file name
        cin >> fileName;
        fileName + ".csv";
        filesystem::path filePath = projectRoot / fileName.data;
        ifstream file(filePath);// opens the file
        if (!file.is_open())
        {
            cout << "Error: File does not exist." << endl;
            return;
        }
        String line;
        count = 1;
        if (file.getline(line.data, 200))// reads the first line
        {
            cout << "First row contents:" << endl;
            char arr[100];
            int c = 0;
            int j = 1;
            for (int i = 0; line.data[i] != '\0'; i++)
            {
                arr[c++] = line.data[i];
                if (line.data[i] == ',')
                {
                    arr[--c] = '\0';
                    columns[count - 1] = arr;
                    count++;
                    cout << "Option " << j++ << " : " << arr << endl;
                    c = 0;
                }
            }
            arr[c] = '\0';
            columns[count - 1] = arr;// stores the columns
            cout << "Option " << j++ << " : " << arr << endl;
        }
        else
        {
            cout << "Error: File is empty." << endl;// file is empty
            return;
        }
        int choice;
        cout << "Enter your choice : ";
        cin >> choice;
        while (choice < 1 || choice > count)
        {
            cout << "MKS, invalid mat dal" << endl;// invalid choice
            cin >> choice;
        }
        cout << "You chose the column of " << columns[choice - 1] << endl;
        curr_column = columns[choice - 1];// current column
        cout << "1.AVL Tree" << endl;
        cout << "2.B Tree" << endl;
        cout << "3.Red Black Tree" << endl;
        cout << "Enter the type of tree you want to make : ";
        int n;
        cin >> n;
        while (n < 1 && n > 3)
        {
            cout << "MKS, invalid mat dal" << endl;//my kind sir
            cout << "Enter the type of tree you want to make : ";
            cin >> n;
        }
        tree_choice = n;// tree choice
        int order;
        if (n == 1)
        {
            avl[avl_count].Root = "nullptr";
        }
        else if (n == 2)
        {
            cout << "Enter the order of B-tree : ";
            cin >> order;
            bTree t(order);
            btree[btree_count] = t;
            //btree[btree_count].root->data = "nullptr";
        }
        else
        {
            rb[rb_count].Root = "nullptr";
        }
        const int size = 200;
        char l[size];
        int num = 0;
        while (file.getline(l, size))// reads the file
        {
            String d = fileName;
            l + ',';
            String b = l;
            char* context = nullptr;
            char* token = strtok_s(l, ",", &context);
            int currentColumn = 1;
            while (token)
            {
                if (currentColumn == choice)// checks the column
                {
                    String a = token;
                    a + ".txt";
                    if (n == 1)
                    {
                        avl[avl_count].insert(a, fileName, b);// inserts in AVL tree
                    }
                    else if (n == 2)
                    {
                        d + " ";
                        d + b;
                        btree[btree_count].insert(a, d);// inserts in B tree
                    }
                    else
                    {
                        rb[rb_count].insert(a, fileName, b);// inserts in RedBlack tree
                    }
                    num++;
                    break;
                }
                token = strtok_s(nullptr, ",", &context);
                currentColumn++;
            }
        }

        fstream file1;
        file1.open("root.txt", ios::app);// opens the file
        if (n == 1)
        {
            file1 << "avl\n";
            file1 << avl[avl_count].Root << endl;
            file1 << avl[avl_count].count << endl;// writes the count
            file1 << curr_column << endl;// writes the column
            for (int i = 0; i < count; i++)
            {
                file1 << columns[i] << ",";// writes the columns
            }
            file1 << endl;
            file1 << flag;// writes the flag
            file1.close();
            avl[avl_count].Leaf.write_to_file();
            cout << "You have two options" << endl;
            cout << "1.SHA 256 HASH" << endl;// SHA 256 HASH
            cout << "2.Instructor HASH" << endl;// Instructor HASH
            cout << "Enter your choice" << endl;
            int c;
            cin >> c;
            while (c < 1 && c > 2)
            {
                cout << "Invalid,enter again : ";
                cin >> n;
            }
            if (n == 1)
            {
                flag = true;// true for SHA
            }
            else
            {
                flag = false;// false for Instructor
            }
            merkle m;
            m.makeMerkle(avl[avl_count].Root, avl[avl_count].count, false, flag);// makes the merkle tree
            avl_count++;
        }
        else if (n == 2)
        {
            file1 << "btree\n";
            file1 << order << endl;
            file1 << "Node1.txt" << endl;
            file1 << btree[btree_count].count << endl;
            file1 << curr_column << endl;
            for (int i = 0; i < count; i++)
            {
                file1 << columns[i] << ",";
            }
            file1 << endl;
            file1 << flag;
            file1.close();
            //btree[btree_count].preorder();
            btree_count++;
        }
        else
        {
            file1 << rb[rb_count].Root << endl;
            file1 << rb[rb_count].count << endl;
            file1 << curr_column << endl;
            for (int i = 0; i < count; i++)
            {
                file1 << columns[i] << ",";
            }
            file1 << endl;
            file1 << flag;
            file1.close();
            cout << "You have two options" << endl;
            cout << "1.SHA 256 HASH" << endl;// SHA 256 HASH
            cout << "2.Instructor HASH" << endl;// Instructor HASH
            cout << "Enter your choice" << endl;
            int c;
            cin >> c;
            while (c < 1 && c > 2)
            {
                cout << "Invalid,enter again : ";
                cin >> n;
            }
            if (n == 1)
            {
                flag = true;// true for SHA
            }
            else
            {
                flag = false;// false for Instructor
            }
            merkle m;
            m.makeMerkle(rb[rb_count].Root, avl[avl_count].count, true, flag);// makes the merkle tree
            rb_count++;
        }
        file1.close();
        cout << "Tree created successfully." << endl;
    }
    void file_display(String& a)
    {
        fstream file(a.data, ios::in);// opens the file
        while (!file.eof())
        {
            String a;
            file >> a;
            cout << a << endl;
        }
    }
    void whole_file_delete(String& a)
    {
        fstream file1;
        file1.open("root.txt", ios::app);// opens the file
        if (tree_choice == 1)
        {
            avl[avl_count - 1].delete_node(a);
            file1 << avl[avl_count - 1].Root;// writes the root
        }
        else if (tree_choice == 2)
        {
            btree[btree_count-1].Delete(a);
            file1 << btree[btree_count-1].root;// writes the root
        }
        else
        {
            rb[rb_count].delete_node(a);
            file1 << rb[rb_count-1].Root;// writes the root
        }
        file1.close();
    }
    void whole_file_add(String& a)
    {
        cout << "Enter other data you want to write in the file : ";
        cout << "The data should be like (do keep the order same please) : ";
        for (int i = 0; i < count; i++)
        {
            cout << columns[i] << ",";// displays the columns
        }
        String b;
        cin >> b;
        String new_data = "User:";
        if (tree_choice == 1)
        {
            avl[avl_count - 1].insert(a, new_data, b);// inserts in AVL tree
        }
        else if (tree_choice == 2)
        {
            new_data + " ";
            new_data + b;
            btree[btree_count - 1].insert(a, new_data);;// inserts in B tree
        }
        else
        {
            rb[rb_count - 1].insert(a, new_data, b);// inserts in RedBlack tree
        }
    }
    void part_file_add(String& a)
    {
        cout << "Enter the data you want to add : ";
        cout << "The data should be like (do keep the order same please) : " << endl;
        for (int i = 0; i < count; i++)
        {
            cout << columns[i] << ",";// displays the columns
        }
        cout << endl;
        String b;
        cin >> b;
        String new_data = "User: ";
        fstream file;
        file.open(a.data, ios::app);// opens the file
        file << endl << new_data << " " << b;// adds the data
        file.close();
    }
    void part_file_update(String& a)
    {
        fstream file;
        file.open(a.data, ios::in);// opens the file
        String line;
        while (!file.eof())
        {
            String a;
            file >> a;
            if (file.peek() != EOF)
            {
                a = a + '\n';
            }
            line + a;
        }
        file.close();// closes the file
        cout << "What do u want to update?" << endl;
        String s;
        cin >> s;
        cout << "Enter the new data : ";// new data
        String new_data;
        cin >> new_data;
        line.update(line, s, new_data);// updates the line
        file.open(a.data, ios::out);
        file << line;// writes the line
        file.close();
    }
    void part_file_delete(String& a)
    {
        fstream file;
        file.open(a.data, ios::in);// opens the file
        String line;
        while (!file.eof())
        {
            String a;
            file >> a;
            if (file.peek() != EOF)
            {
                a = a + '\n';
            }
            line + a;
        }
        file.close();// closes the file
        cout << "Enter number of parameters you want to include to help in deletion : ";
        int n;
        cin >> n;// number of parameters
        String* arr = new String[n];//array of strings
        for (int i = 0; i < n; i++)
        {
            cout << "Enter parameter " << i + 1 << " : ";
            cin >> arr[i];
        }
        cout << "Do you want to add a limit of deletion? (y/n) : ";
        char ch;
        cin >> ch;
        if (ch == 'y' || ch == 'Y')
        {
            cout << "Enter the limit : ";// limit
            int limit;
            cin >> limit;
            line.remove(arr, n, limit);// removes with a limit
        }
        else
        {
            line.remove(arr, n);//removes without limit
        }
        file.open(a.data, ios::out);
        file << line;
        file.close();
    }
};
int main()
{
    command c;
    return 0;
}