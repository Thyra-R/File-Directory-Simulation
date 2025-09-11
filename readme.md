**Disclaimer: I did not write all of the code in this project, some of it was written by my school's CS department. I wrote the entire fileSim.cpp, which is the bulk of the project, and the testHashTable function in the main_1.cpp file. 

This program's purpose is to simulate a file system where you can store and organize files and directories. There is a maxium amount of memory that the file system will be able to store. Files and directories (even empty directories) take up a certain amount disk space. If you reach the memory limit, you will be unable to store anything more. 

When the program is launched, it will start out with one root directory that files and directories can be added in. If you type help in the command line you will be shown a list of 13 valid commands that perform different helpful functions within your file system:

quit: Exit out of the simulator.

touch: This command requires 1 argument. It will add a file with the name of that argument under the directory you are currently in. 

edit: Edits a file's data. This command requires 2 arguments. The first argument should be the name of the file. The second argument should be the data that you want in the file.

mkdir: This command requires 1 argument. It will add a directory with the name of that argument under the directory you are currently in.

ls: Print every file and directory that is directly under the directory you are currently in. 

tree: Prints every file and directory under the directory you are currently in. Including everything under any subdirectories that may exist. The level that the file/directory is at will be indicated by a number of dashes in front of it, starting at the current directory with 0 dashes.

rm: This command requires a file/directory name as an argument. It will delete that file/directory. If the argument is a subdirectory, it will delete everything under it.

cd: Change the current directory. This command requires a directory name as an argument. It will set the that directory as the current directory. If you wish to go to a directory that is not directly under your current directory, type the full path to it. If you wish to go to the root, type cd .. or cd /.

mv: Change the name or location of a file/directory. This command requires 2 arguments. The first argument will be the name of the file/directory you want to change. If you're changing its name, the second argument will be the name you want it to be changed to. If you're changing its location, the second argument will be the path to that location. Start the path with / and end it with the name of the directory you want it to go under.

pwd: This command prints the path from the root to the current directory.

stat: This command requires a file name as an argument. It will print the information of the file.

cat: This command requires a file name as an argument. It will print the data stored in the file.

search: Finds the path for any file/directory. This command requires a file/directory name as an argument.

This program utilizes a data structure known as a hash table. It will store each file and directory's location in an open adressed hash table using a basic division function. Then, when search is called, it will be able use the hash to find the file/directory needed within the hash table. 

**Thyra Rockwood**. 
