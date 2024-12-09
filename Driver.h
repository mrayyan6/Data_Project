#pragma once
#include <iostream>
#include "Btree.h"
#include "String.h"
#include "AVL.h"
#include <filesystem>
#include <fstream>
#include <cstring>
#include "RedBlack.h"
#include "Merkle.h"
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
	void add(String &branch)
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
				fstream file;
				file.open("root.txt", ios::out);
				if (tree_choice == 1)
				{
					file << avl[avl_count - 1].Root << endl;// writes the root
				}
				else if (tree_choice == 2)
				{
					file << btree[btree_count].root << endl;// writes the root
				}
				else
				{
					file << rb[rb_count].Root << endl;// writes the root
				}
				file.close();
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
				//btree[btree_count].display(btree[btree_count].Root);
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
				while (c < 0 && c > count1 )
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
	void whole_file_delete(String &a)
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
			btree[btree_count].Delete(a);
			file1 << btree[btree_count].root;// writes the root
		}
		else
		{
			rb[rb_count].delete_node(a);
			file1 << rb[rb_count].Root;// writes the root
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
			btree[btree_count].insert(a, new_data);// inserts in B tree
		}
		else
		{
			rb[rb_count].insert(a, new_data, b);// inserts in RedBlack tree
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