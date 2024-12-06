#pragma once
#include <iostream>
#include <fstream>
#include "Driver.h"
#include <sstream>
#include <filesystem>
#include "String.h"
#include"Btree.h"
using namespace std;

void insert(string & a, char  data[])
{
	
	if (filesystem::exists(a))
	{
		ofstream f;
		f.open(a, ios::app);
		f << endl << data;
		f.close();
		return;
	}
	else
	{
		fstream file;
		file.open(a, ios::out);
		file << data << endl;
		file.close();
		
	}

}
int main() 
{
	Driver d;
	/*string* arr = new string[10];
	arr[0] = "a.txt"; arr[1] = "b.txt"; arr[2] = "c.txt"; arr[3] = "d.txt"; arr[4] = "e.txt"; arr[5] = "f.txt"; arr[6] = "g.txt"; arr[7] = "h.txt"; arr[8] = "i.txt"; arr[9] = "j.txt";
	ifstream f("a.csv", ios::in);
	if (!f.is_open()) 
	{
		cout << "Error: Unable to open a.csv" << endl;
		return 1; 
	}
	int num = 1, count = 0;
	filesystem::create_directory("Btree");
	filesystem::current_path("Btree");
	const int size = 200;
	char line[size];
	while (f.getline(line, size))
	{
		insert(arr[count],line);
		count++;
		count = count % 8;
		if (num % 1000 == 0)
		{
			cout << num <<endl;
		}
		num++;
	}*/
	return 0;
}
