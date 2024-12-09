#pragma once
#pragma once
#include<iostream>
#include <fstream>
#include <filesystem>
#include "sha.h"
#include "String.h"
using namespace std;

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
        f << lc  << endl;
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