#pragma once
#include <iostream>
#include <filesystem>
#include <fstream>
#include "String.h"
#include "LinkList.h"
using namespace std;

class AVL
{
public:
	String Root;
	LL Leaf;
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
		if (Root == "nullptr")
		{
			Root = data;
			fstream file;
			file.open(data.data, ios::out);
			file << pr.data << endl << "nullptr\n" << "nullptr\n" << a;
			file.close();
			Leaf.insert(data);
			return;
		}	
		if (filesystem::exists(data.data))
		{
			ofstream f;
			f.open(data.data, ios::app);
			f << endl << a;
			f.close();
			return;	
		}
		else
		{
			String* ptr = Leaf.find(data);
			String right = ptr[1], left = ptr[0];
			insert_at_leaf(data, a, right, left);
			set(data);
		}
	}
	bool child(String &pr, String& ch)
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
	bool isleft(String& data, String right, String left,String& folder)
	{
		fstream file;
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
		else if (pr > data && pr1 > data) 
		{
			insert_helper(right, data, folder, pr);
			flag = true;
			return flag;
		}
		else if (pr < data && pr1 < data)
		{
			insert_helper(left, data, folder, pr1);
			flag = true;
			return flag;
		}
		return flag;
	}
	void insert_at_leaf(String& data, String& folder, String &right, String &left)
	{
		if (right == "nullptr")
		{
			insert_helper(left, data, folder, right);
			return;
		}
		if (child(right, left))
		{
			insert_helper(right, data, folder, right);
			return;
		}
		else if (child(left, right))
		{
			insert_helper(left, data, folder, left);
			return;
		}
		else
		{
			while (isleft(data, right, left, folder) == false)
			{
				fstream file;
				file.open(right.data, ios::in);
				file >> right;
				file.close();
				file.open(left.data, ios::in);
				file >> left;
				file.close();
			}
		}
	}
	void insert_helper(String& root, String& data, String& folder, String &parent)
	{
		if (root == "nullptr")
		{
			root = data;
			fstream file;
			file.open(root.data, ios::out);
			file << parent.data << endl << "nullptr\n" << "nullptr\n"  << folder;
			file.close();
			Leaf.insert(root);
			return;
		}
		fstream file;
		file.open(root.data, ios::in);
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
			insert_helper(lc, data, folder,root);
		}
		else
		{
			insert_helper(rc, data, folder, root);
		}
		file.open(root.data, ios::out);
		file << pr << endl << lc << endl << rc << endl ;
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
		file1 >> pr >> lc >> rc ;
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
		file4 >> rlpr >> rllc >> rlrc ;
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
			file3 << ppr << endl << plc << endl << prc << endl ;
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
		set(pr);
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