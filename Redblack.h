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
	// Public delete function
	void delete_node(String& key)
	{
		delete_helper(Root, key);
		fstream file;
		file.open(Root.data, ios::in | ios::out);
		file.seekp(0, ios::beg);
		file << black;// root is re-initiailized who black
		file.close();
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
				// Case 2: One child (right)
				String child = rc;
				fstream child_file(child.data, ios::in);
				String child_color, child_pr, child_lc, child_rc;
				child_file >> child_color >> child_pr >> child_lc >> child_rc;
				child_file.close();

				// Update child parent to root parent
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
				// Case 2: One child (left)
				String child = lc;

				fstream child_file(child.data, ios::in);
				String child_color, child_pr, child_lc, child_rc;
				child_file >> child_color >> child_pr >> child_lc >> child_rc;
				child_file.close();

				// Update child’s parent to root’s parent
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