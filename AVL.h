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
			//file.close();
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
		//file.close();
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
			// storing the places 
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
			// storing the places 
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

			// Open file to read node data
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