#pragma once
#include <iostream>
#include <filesystem>
#include <fstream>
#include "String.h"
using namespace std;
// hello lpc musa
class AVL
{
public:
	String Root;
	AVL()
	{
		Root = "nullptr";
	}
	void insert(String& data,String& File, String& line)
	{
		String a = File;
		a + ' ';
		a + line;
		String pr = "nullptr";
		fstream f(data.data, ios::in);
		if (!f.is_open())
		{
			f.close();
			insert_helper(Root, data, a, pr);
			return;
		}
		else
		{
			fstream f(data.data, ios::app);
			f << endl << a;
			f.close();
			return;
		}
	}
	void insert_helper(String& root, String& data, String& folder, String& parent)
	{
		if (root == "nullptr")
		{
			root = data;
			fstream file;
			file.open(root.data, ios::out);
			file << parent.data << endl << "nullptr\n" << "nullptr\n" << "0\n" << folder;
			file.close();
			return;
		}
		if (root == data)
		{
			ofstream outfile(root.data, ios::app);
			if (!outfile)
			{
				cout << "Error opening file!" << endl;
				return;
			}
			outfile << endl << folder;
			outfile.close();

			return;
		}
		fstream file;
		file.open(root.data, ios::in);
		String pr, lc, rc, dummy, places;
		int h;
		file >> pr >> lc >> rc >> h >> dummy;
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
			insert_helper(lc, data, folder,root);
		}
		else
		{
			insert_helper(rc, data, folder, root);
		}
		file.open(root.data, ios::out);
		file << pr << endl << lc << endl << rc << endl << h << endl;
		file << places;
		file.close();
		int balance = balance_Factor(root);
		int left = balance_Factor(lc);
		int right = balance_Factor(rc);
		if (balance < -1 && left <=0 )
		{
			right_rotate(root);
		}
		else if (balance > 1 && right>=0)
		{
			left_rotate(root);
		}
		else if (balance < -1 && left > 0)
		{
			left_rotate(lc);
			right_rotate(root);
		}
		else if (balance > 1 && right < 0 )
		{
			right_rotate(rc);
			left_rotate(root);
		}
	}
	/*void setheight(String& root)
	{
		if (root == "nullptr")
		{
			return;
		}
		fstream file;
		file.open(root.data, ios::in | ios::out);
		String pr, lc, rc, dummy, places;
		file >> pr >> lc >> rc;
		int a = 1 + max(height(lc), height(rc));
		file.seekp(0, ios::cur);
		file << a;
		file.close();
		setheight(lc);
		setheight(rc);
	}*/
	void delete_node(String& data)
	{
		
		delete_helper(Root, data);
	}
	void delete_helper(String& root, String& data)
	{
		if (root == "nullptr")
		{
			return;
		}
		fstream file;
		file.open(root.data, ios::in | ios::out);
		String pr, lc, rc, dummy, places;
		int h;
		file >> pr >> lc >> rc >> h >> dummy;
		while (!file.eof())
		{
			String A;
			file >> A;
			if (file.peek() != EOF)
			{
				A = A + '\n';
			}
			places = places + A;
		}
		file.close();
		if (root > data)
		{
			delete_helper(lc, data);
		}
		else if (root < data)
		{
			delete_helper(rc, data);
		}
		else
		{
			if (lc == "nullptr" && rc == "nullptr")
			{
				filesystem::remove(data.data);
				root = "nullptr";
			}
			else if (lc == "nullptr")
			{
				filesystem::remove(root.data);
				root = rc;
			}
			else if (rc == "nullptr")
			{
				filesystem::remove(root.data);
				root = lc;
			}
			else
			{
				String temp = rc;
				while (!(temp == "nullptr"))
				{
					fstream file;
					file.open(temp.data, ios::in);
					String pr, lc, rc, dummy, places;
					int h;
					file >> pr >> lc >> rc >> h >> dummy;
					while (!file.eof())
					{
						String A;
						file >> A;
						if (file.peek() != EOF)
						{
							A = A + '\n';
						}
						places = places + A;
					}
					file.close();
					if (lc == "nullptr")
					{
						break;
					}
					temp = lc;
				}
				root = temp;
				delete_helper(rc, temp);
			}
		}	
		file << pr << endl << lc << endl << rc << endl << h << endl;
		file << places;
		file.close();
		rebalance(root);
	}
	void rebalance(String& root)
	{
		if (root == "nullptr")
		{
			return;
		}
		fstream file;
		file.open(root.data, ios::in);
		String pr, lc, rc;
		int balance = balance_Factor(root);
		int left = balance_Factor(lc);
		int right = balance_Factor(rc);
		if (balance < -1 && left <= 0)
		{
			right_rotate(root);
		}
		else if (balance > 1 && right >= 0)
		{
			left_rotate(root);
		}
		else if (balance < -1 && left > 0)
		{
			left_rotate(lc);
			right_rotate(root);
		}
		else if (balance > 1 && right < 0)
		{
			right_rotate(rc);
			left_rotate(root);
		}
		rebalance(lc);
		rebalance(rc);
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
		file >> pr >> lc >> rc ;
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
		int h, c = 0;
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
		String pr, lc, rc, dummy, places;
		int h;
		file1 >> pr >> lc >> rc >> h >> dummy;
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

		file2.open(lc.data, ios::in | ios::out); // left child reading
		String lpr, llc, lrc, lplaces;
		int lh;
		file2 >> lpr >> llc >> lrc >> lh >> dummy;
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

		file3.open(pr.data, ios::in | ios::out); // parent reading
		String ppr, plc, prc, pplaces;
		int ph;
		file3 >> ppr >> plc >> prc >> ph >> dummy;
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

		file4.open(lrc.data, ios::in | ios::out); // left ka right ki reading
		String lrpr, lrlc, lrrc, lrplaces;
		int lrh;
		file4 >> lrpr >> lrlc >> lrrc >> lrh >> dummy;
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

		file1.clear();
		file1.seekp(0, std::ios::beg); // root assign
		file1 << "";
		file1.flush();
		file1 << lc << endl << lrc << endl << rc << endl << h << endl;
		file1 << places;

		file2.clear();
		file2.seekp(0, std::ios::beg); // left child assign
		file2 << pr << endl << llc << endl << root << endl << lh << endl;
		file2 << lplaces;

		if (!(lrc == "nullptr"))
		{
			file4.clear();
			file4.seekp(0, std::ios::beg); // left ka right child assign
			file4 << root << endl << lrlc << endl << lrrc << endl << lrh << endl;
			file4 << lrplaces;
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
			file3.clear();
			file3.seekp(0, std::ios::beg);
			file3 << ppr << endl << plc << endl << prc << endl << ph << endl;
			file3 << pplaces;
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
		String pr, lc, rc, dummy, places;
		int h;
		file1 >> pr >> lc >> rc >> h >> dummy;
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
		int rh;
		file2 >> rpr >> rlc >> rrc >> rh >> dummy;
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
		int ph;
		file3 >> ppr >> plc >> prc >> ph >> dummy;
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
		int rlh;
		file4 >> rlpr >> rllc >> rlrc >> rlh >> dummy;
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
		file1 << rc << endl << lc << endl << rlc << endl << h << endl;
		file1 << places;

		file2.open(rc.data,ios::out);
		file2 << pr << endl << root << endl << rrc << endl << rh << endl;
		file2 << rplaces;

		if (!(rlc == "nullptr"))
		{
			file4.open(rlc.data, ios::out);
			file4 << root << endl << rllc << endl << rlrc << endl << rlh << endl;
			file4 << rlplaces;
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
			file3 << ppr << endl << plc << endl << prc << endl << ph << endl;
			file3 << pplaces;
		}

		file1.close();
		file2.close();
		file3.close();
		file4.close();
		root = rc;
	}
	void inorder(String& root)
	{
		if (root == "nullptr")
		{
			return;
		}
		fstream file;
		file.open(root.data, ios::in);
		String pr, lc, rc, dummy;
		int h, c = 0;
		file >> pr >> lc >> rc >> h >> dummy;
		file.close();
		inorder(lc);
		cout << root.data << endl;
		inorder(rc);
	}
	String search(String& data)
	{
		return search_helper(Root, data);
	}
	String search_helper(String& root, String& data)
	{
		if (root == "nullptr")
		{
			return "nullptr";
		}
		if (root == data)
		{
			return root;
		}
		if (root > data)
		{
			return search_helper(root, data);
		}
		else
		{
			return search_helper(root, data);
		}
	}
};