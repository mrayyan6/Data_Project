# Data_Project

A mini Git written from scratch in C++ for CSV files. It keeps versions of a dataset the way Git keeps versions of code, and every data structure behind it is hand built: no STL containers for the core logic.

Built for the Data Structures course at FAST NUCES.

## What it does

A menu driven console program. You load a CSV file and then work with it like a repository:

- Initialize a new repository
- Create, switch, display and delete branches
- Commit changes and see the commit history
- Merge branches
- Add, update or delete records and whole files
- Search files, save and load repositories
- Visualize the tree

## Data structures

- AVL tree
- B-tree (you choose the order)
- Red-black tree
- A custom `String` class
- Hashing for commits: SHA-256, or a simple instructor supplied hash (selectable)

You pick which tree type backs the repository when you start.

## Sample data

`a.csv` and `b.csv` are healthcare style records (name, age, blood type, condition, doctor, hospital, billing amount and more) used to test commits and merges.

## Build and run

Open `Project.sln` in Visual Studio (C++17 or newer, for `<filesystem>`) and run. Enter a CSV file name without the extension when asked.

## Author

Muhammad Rayyan Masroor, rayyanmasroor8@gmail.com, https://rayyan-masroor-portfolio.vercel.app
