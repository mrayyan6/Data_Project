#pragma once
#include <iostream>
#include "Btree.h"
#include "String.h"
#include "AVL.h"
#include <filesystem>
#include <fstream>
#include <sstream>
#include "RedBlack.h"
#include"RBT.h"
using namespace std;

class Driver
{
public:
    Driver()
    { 
        cout << "Enter the name of the CSV file: ";
        String fileName;
        cin >> fileName;
        fileName + ".csv";
        ifstream file(fileName.data);
        if (!file.is_open())
        {
            cout << "Error: File does not exist." << endl;
            return ;
        }
        String line(1000);
        int count = 1;
        String* columns = new String[100];
        if (file.getline(line.data, 1000)) 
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
                    cout<<"Option "<<j++<<" : " << arr << endl;
                    c = 0;
                }            
            }
            arr[c] = '\0';
            columns[count - 1] = arr;
            cout << "Option " << j++ << " : " << arr << endl;
        }
        else
        {
            cout << "Error: File is empty." << endl;
        }
        int choice;
        cout << "Enter your choice : ";
        cin >> choice;
        while (choice < 1 || choice > count )
        {
            cout << "Teri MKS, invalid mat dal" << endl;
            cin >> choice;
        }
        cout << "You chose the column of " << columns[choice - 1] << endl;
        cout << "1.AVL Tree" << endl;
        cout << "2.B Tree" << endl;
        cout << "3.Red Black Tree" << endl;
        cout << "Enter the type of tree you want to make : ";
        int n;
        cin >> n;
        while (n < 1 && n > 3)
        {
            cout << "Teri MKS, invalid mat dal" << endl;
            cout << "Enter the type of tree you want to make : ";
            cin >> n;
        }
        String folderName = columns[choice - 1];
        filesystem::create_directory(folderName.data);
        filesystem::current_path(folderName.data);
        if (n == 1)//AVL
        {
            AVL tree;
            String file1 = "AVL";
            String A;
            filesystem::create_directory(file1.data);
			filesystem::current_path(file1.data);
            int num = 0;
            while (!file.eof())
            {
                String line(10000);
                if (!file.is_open())
                {
                    cout << "Error: File does not exist." << endl;
                    return;
                }
                int currentColumn = 1;
                if (file.getline(line.data, 10000)) 
                {
                    char arr[100];
                    int c = 0;
					line.data[line.getLength()] = ',';
					line.data[line.getLength() + 1] = '\0';
                    for (int i = 0; line.data[i] != '\0'; i++)
                    {
                        arr[c++] = line.data[i];
                        if (line.data[i] == ',')
                        {
                            arr[--c] = '\0';
							if (currentColumn == choice)
							{
                                String send = arr;
								send + ".txt";
								num++;
                                A = send;
                                //cout << num << " ";
                                tree.insert(send, fileName,line);
                                break;
							}
                            c = 0;
                            currentColumn++;
                        }
                    }
                    if (num % 1000 == 0)
                    {
                        cout << num << endl;
                    }
                }
            }
			//tree.setheight(tree.Root);
            tree.inorder(tree.Root);
        }
        else if (n == 2)//B tree
        {
            
        }
        else// red black
        {
            RedBlack tree;
            String file1 = "Red Black";
            String A;
            filesystem::create_directory(file1.data);
            filesystem::current_path(file1.data);
            int num = 0;
            while (!file.eof())
            {
                String line(10000);
                if (!file.is_open())
                {
                    cout << "Error: File does not exist." << endl;
                    return;
                }
                int currentColumn = 1;
                if (file.getline(line.data, 10000))
                {
                    char arr[100];
                    int c = 0;
                    line.data[line.getLength()] = ',';
                    line.data[line.getLength() + 1] = '\0';
                    for (int i = 0; line.data[i] != '\0'; i++)
                    {
                        arr[c++] = line.data[i];
                        if (line.data[i] == ',')
                        {
                            arr[--c] = '\0';
                            if (currentColumn == choice)
                            {
                                String send = arr;
                                send + ".txt";
                                num++;
                                //A = send;
                                tree.insert(send,fileName,line);
                                break;
                            }
                            c = 0;
                            currentColumn++;
                        }
                    }
                    if (num ==200)
                    {
                        break;
                    }
                }
            }
        }
    }
};