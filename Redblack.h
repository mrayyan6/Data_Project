#pragma once
#include <iostream>
#include <filesystem>
#include <fstream>
#include "String.h"
using namespace std;

class RedBlack
{
public:
	String Root;
	String black = "black";
	String red = "red  ";
	RedBlack()
	{
		Root = "nullptr";
	}
	void insert(String &key, String &fileName, String &line)
	{
		String a = fileName;
		a + ' ';
		a + line;
		String pr = "nullptr";
		insert_helper(Root, key, a, pr);
		fstream file;
		file.open(Root.data, ios::in | ios::out);
		file.seekp(0, ios::beg);
		file << black;
		file.close();
	}
	void insert_helper(String & root, String& key, String &line,String & parent)
	{
		if (root == "nullptr")
		{
			root = key;
			fstream file;
			file.open(root.data, ios::out);
			file << red << endl << parent.data << endl << "nullptr\n" << "nullptr\n" <<  line;
			file.close();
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
		file.open(root.data, ios::in | ios::out);
		String pr, lc, rc, color, places;
		file >> color >> pr >> lc >> rc;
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
		bool flag;
		if (root > key)
		{
			flag = true;
			if (lc == "nullptr")
			{
				file.open(root.data, ios::out);
				file << color << endl << pr << endl << key << endl << rc << endl;
				file << places;
				file.close();
			}
			insert_helper(lc, key, line, root);
		}
		else
		{
			flag = false;
			if (rc == "nullptr")
			{
				file.open(root.data, ios::out);
				file << color << endl << pr << endl << lc << endl << key << endl;
				file << places;
				file.close();
			}
			insert_helper(rc, key, line, root);
		}
		file.open(root.data, ios::in);
		file >> color;
		file.close();
		String child;
		if (flag)
		{
			child = lc;
		}
		else
		{
			child = rc;
		}
		file.open(child.data, ios::in);
		String cc;
		file >> cc;
		file.close();
		if (color == red && cc == red)
		{
			red_red(root, parent, child);
		}
	}
	void red_red(String& root, String& parent, String& child)
	{
		fstream file1, file2, file3;
		file1.open(parent.data, ios::in | ios::out);
		String ppr, plc, prc, pcolor;
		file1 >> pcolor >> ppr >> plc >> prc;
		file2.open(root.data, ios::in | ios::out);
		String pr, lc, rc, color;
		file2 >> color >> pr >> lc >> rc;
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
		file3 >> color2;
		if (uncle == "nullptr" || color2 == black)
		{
			if (root == plc && child == lc)
			{

				right_rotate(parent);
			}
			else if (root == prc && child == rc)
			{
				left_rotate(parent);
			}
			else if (root == plc && child == rc)
			{
				left_rotate(root);
				right_rotate(parent);

			}
			else if (root == rc && child == lc)
			{
				right_rotate(root);
				left_rotate(parent);
			}


		}
		else
		{
			file1.clear();
			file1.seekp(0, ios::beg);
			if (pcolor == black)
			{
				file1 << red << endl << ppr << endl << plc << endl << prc;
			}
			else
			{
				file1 << black << endl << ppr << endl << plc << endl << prc;
			}
			file1.close();
			file2.clear();
			file2.seekp(0, ios::beg);
			file2 << black << endl << pr << endl << lc << endl << rc;
			file2.close();
			file3.clear();
			file3.seekp(0, ios::beg);
			file3 << black;
			file3.close();
		}
	}
	void rebalance(String& root)
	{
		if (root == "nullptr")
		{
			return;
		}
		fstream file1,file2;
		file1.open(root.data, ios::in);
		String pr, lc, rc, c;
		file1 >> c >> pr >> lc >> rc;
		file1.close();
		file2.open(pr.data, ios::in);
		String pc, ppr, plc, prc;
		file2 >> pc >> ppr >> plc >> prc;
		file2.close();
		if (c == red && pc == red)
		{
			red_red(pr, ppr, root);
		}
		rebalance(lc);
		rebalance(rc);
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
			file3.seekp(0, std::ios::beg);
			file3 << pcolor << endl << ppr << endl << plc << endl << prc << endl;
			file3 << pplaces;
			file3.close();
		}
		root = rc;
	}
};