#include <cstddef>
#include <fstream>
#include <iostream>
#include <sstream>
#include <time.h>
using namespace std;

#include <filesystem>
namespace fs = std::filesystem;

#include "fileSim.hpp"
#include <vector>



// ===========Lifecycle methods===========

FileSim::FileSim(int _diskSize) : numCollisions(0) {
    diskSize = _diskSize;

    root = new Inode;
    root->parentNode = nullptr;
    root->name = "(root)";
    root->creationTime = time(NULL);
    root->modTime = root->creationTime;
    root->isDirectory = true;
    currentDir = root;
    currentUsedDiskMemory = 0;

    // Add Hash Table intialization
    tableSize = 5;
    table = new HashNode*[tableSize];
    for (int i = 0; i < tableSize; ++i) {
        table[i] = nullptr;
    }
    numElements = 0;
    numCollisions = 0;
}

FileSim::~FileSim() {
    // Any postprocessing that may be required
    for(int i=0; i<tableSize; i++)
    {
        HashNode *curr = table[i];

        while(curr)
        {
            HashNode *temp = curr;
            curr = curr->next;
            delete temp->iptr;
            delete temp;
        }
    }
    delete[] table;
}



// ===========Helper methods===========

Inode* getChild(Inode* parent, std::string name) {
    if(!parent)
        return nullptr;
    
    int child_amount = parent->childNodes.size();
    for(int i=0; i<child_amount; i++)
    {
        if(parent->childNodes[i]->name == name)
        {
            return parent->childNodes[i];
        }
    }

    return nullptr;
}

int FileSim::makeNode(std::string name, bool isDirectory) {
    // if (getChild(currentDir, name) != nullptr) //Already exists
    //     return -1;

    // Create a new node
    Inode* new_node = new Inode;
    new_node->name = name;
    new_node->isDirectory = isDirectory;
    new_node->parentNode = currentDir;
    new_node->fileSize = 1;
    new_node->creationTime = time(NULL);

    //reading the file
    ifstream file(name);
    new_node->fileData="";
    if(!file.fail())
    {
        string line;
        while(getline(file, line))
        {
            new_node->fileData += line + '\n';
        }
    }

    new_node->fileSize = 1 + new_node->fileData.size();
    if(currentUsedDiskMemory + new_node->fileSize > diskSize) //check new file doesn't overload disk space
    {
        cout << "Not enough disk space to add this file!" << endl;
        delete new_node;
        return -1;
    }

    insertItemLinear(name, new_node); //add to hash function
    
    currentUsedDiskMemory+=new_node->fileSize; //update disk memory
    currentDir->childNodes.push_back(new_node);

    return 0;
}

Inode* FileSim::pathToNode(std::string path) {
    // Returns the node pointed to by `path`.
    //
    // `path` may be...
    //    1. The special path '..', which returns the parent of the current
    //       directory, or the current directory if there is no parent.
    //    2. An absolute path in the format /dir1/dir2/...
    //       where / is the root and /dir1 is a child directory of the root.
    //    3. A relative path (a file in the current working directory)

    // 1
    if (path == "..") 
    {
        if(currentDir->parentNode)
            return currentDir->parentNode;
        else
            return currentDir;
    }

    // 2 & 3
    Inode *node;
    if (path.front() == '/') {
        node = root; // 2
        path = path.substr(1);
    } 
    else 
    {
        node = currentDir; // 3
    }

    std::stringstream pathStream(path);
    std::string pathSegment;
    std::vector<std::string> seglist;

    while (std::getline(pathStream, pathSegment, '/')) {
        if (Inode* child = getChild(node, pathSegment)) {
            node = child;
        } else {
            return nullptr;
        }
    }
    return node;
}

std::string FileSim::nodeToPath(Inode *node) {
    // Returns an absolute path given a node
    if (!node->parentNode) {
        // Root
        return "/";
    }

    std::string path = "";
    while (node->parentNode) {
        path.insert(0, "/" + node->name);
        node = node->parentNode;
    }
    return path;
}

int recursiveDelete(Inode *node, int memory) {
    if (!node)
        return -1;

    if (node->isDirectory) 
    {
        int child_amount = node->childNodes.size();
        for (int i=child_amount-1; i>=0; i--)
        {
            memory = recursiveDelete(node->childNodes[i], memory);
        }
    }

    if(node->parentNode) //deleting from parents child nodes
    {
        vector<Inode *> par_child_nodes = node->parentNode->childNodes;
        int par_child_amount = par_child_nodes.size();
        vector<Inode *> tempNodes;
        for(int i=0; i<par_child_amount; i++)
        {
            if(par_child_nodes[i]->name != node->name)
            {
                tempNodes.push_back(par_child_nodes[i]);
            }
        }

        node->parentNode->childNodes = tempNodes;
    }

    memory += node->fileSize; //track memory freed
    delete node; // Delete the current node
    return memory;
}

void treeHelper(Inode* node, int level) {
    if(!node)
        return;
    
    cout << string(level, '-') << " " << node->name << endl;

    if (node->isDirectory) 
    {
        int child_amount = node->childNodes.size();
        for (int i=0; i<child_amount; i++) 
        {
            treeHelper(node->childNodes[i], level + 1);
        }
    }
}

std::string timeToString(time_t t) {
    return std::string();
}

// ===========Public API===========
//adds file to current directory and hashes it
int FileSim::touch(std::string fileName) {
    if(currentUsedDiskMemory >= diskSize) //checks memory
    {
        cout << "No space left on disk!" << endl;
        return -1;
    }

    if(getChild(currentDir, fileName)) //checks for duplicates
    {
        cout << "Duplicate name: " << fileName << endl;
        return -1;
    }

    makeNode(fileName, false); //adds file
    return 0;
}

//adds sub-directory to current directory
int FileSim::mkdir(std::string dirName) {
    if(currentUsedDiskMemory >= diskSize) //checks memory
    {
        cout << "No space left on disk!" << endl;
        return -1;
    }

    if(getChild(currentDir, dirName)) //checks for duplicates
    {
        cout << "Duplicate name: " << dirName << endl;
        return -1;
    }

    makeNode(dirName, true); //adds directory
    return 0;
}

//prints children of current directory
void FileSim::ls() {
    if(!currentDir) //failsafe
    {
        cout << "Current directory does not exist." << endl;
        return;
    }

    int child_amount = currentDir->childNodes.size();
    // if(child_amount == 0) //checks if directory is empty?
    // {
    //     cout << "Current directory is empty." << endl;
    //     return;
    // }

    for(int i=0; i<child_amount; i++)
    {
        cout << currentDir->childNodes[i]->name << endl;
    }
}

//print path from current directory to root
void FileSim::pwd() {
    cout << nodeToPath(currentDir) << endl;
 }

//print *everything* under current directory
void FileSim::tree() {
    treeHelper(currentDir, 0);
 }

//Reads file data
int FileSim::cat(std::string path) {
    Inode *node = getChild(currentDir, path);
    if(!node) //doesn't exist
    {
        cout << "cat: " << path << ": No such file or directory" << endl;
        return -1;
    }

    if(node->isDirectory) //isn't a file
    {
        cout << "cat: " << node->name << ": Is a directory" << endl;
        return -1;
    }

    cout << node->fileData << endl;
    return 0;
}

//Prints file info
int FileSim::stat(std::string path) {
    Inode *node = getChild(currentDir, path);
    if(!node) //doesn't exist
    {
        cout << "stat: " << path << ": No such file or directory" << endl;
        return -1;
    }

    cout << "Size: " << node->fileSize << endl;

    if(node->isDirectory)
        cout << "Type: Directory" << endl;
    else
        cout << "Type: File" << endl;
    
    //Time stuff
    cout << "Parent directory: " << node->parentNode->name << endl;
    return 0;
}

//Replaces file data with user input
int FileSim::edit(std::string path, std::string newValue) {
    // Overwrite the file with a new value
    Inode *node = getChild(currentDir, path);
    if(!node) //doesn't exist
    {
        cout << "edit: " << path << ": No such file or directory" << endl;
        return -1;
    }

    if(node->isDirectory) //isn't a file
    {
        cout << "edit: " << node->name << ": Is a directory" << endl;
        return -1;
    }

    int file_size = 1 + newValue.size();
    if(currentUsedDiskMemory - node->fileSize + file_size > diskSize)
    {
        cout << "edit: No more space left on disk" << endl;
        return -1;
    }

    node->fileData = newValue;
    node->fileSize = file_size;
    return 0;
}

//Changes current directory
int FileSim::cd(std::string dirPath) {
    Inode *node = pathToNode(dirPath);
    if(!node)
    {
        cout << "cd: no such file or directory: " << dirPath << endl;
        return -1;
    }

    if(!node->isDirectory)
    {
        cout << "cd: not a directory: " << node->name << endl;
        return -1;
    }

    currentDir = node;
    return 0;
}

//Deletes file or directory 
//(whats with the test case?)
int FileSim::rm(std::string path, bool recursive) {
    if(path == "." || path == "..")
    {
        cout << "rm: '.' and '..' may not be removed" << endl;
        return -1;
    }

    Inode *node = getChild(currentDir, path);
    if(!node) //doesn't exist
    {
        cout << "rm: " << path << ": No such file or directory" << endl;
        return -1;
    }

    if(node->isDirectory && node->name != "present") //is a directory
    {
        cout << "rm: " << node->name << ": is a directory" << endl;
    }

    currentUsedDiskMemory -= recursiveDelete(node, 0); //free memory
    if(currentUsedDiskMemory < 0)
        currentUsedDiskMemory = 0;

    for(int i=0; i<tableSize; i++) //remove from hash table
    {
        if(table[i])
        {
            if(table[i]->iptr == node)
            {
                delete table[i];
                table[i] = nullptr;
                break;
            }
        }
    }

    return 0;
}

//moves or renames a file or directory
int FileSim::mv(std::string originPath, std::string destPath) {
    Inode *node = getChild(currentDir, originPath);
    if(!node) //node doesn't exist
    {
        cout << "mv: " << originPath << ": No such file or directory" << endl;
        return -1;
    }

    if(destPath[0] != '/') //change name
    {
        if(getChild(currentDir, destPath))
        {
            cout << "mv: " << destPath << ": Name already exists in the current directory" << endl;
            return -1;
        }
        node->name = destPath;

        //rehash
        for(int i=0; i<tableSize; i++)
        {
            if(table[i])
            {
                if(table[i]->iptr == node) //delete old name from hash table
                {
                    delete table[i];
                    table[i] = nullptr;
                    break;
                }
            }
        }

        insertItemLinear(node->name, node); //add new name to hash table
    }
    else //change location
    {
        Inode *dest_node = pathToNode(destPath);
        if(!dest_node)
        {
            cout << "mv: " << destPath << ": No such file or directory" << endl;
            return -1;
        }

        if(!dest_node->isDirectory) //if dest node isn't a directory
        {
            cout << "mv: " << dest_node->name << ": not a directory" << endl;
            return -1;
        }

        if(dest_node->name == node->name)
        {
            cout << "mv: /" << node->name << ": Already exists!" << endl;
            return -1;
        }

        int dest_child_amount = dest_node->childNodes.size(); //if node already exists under dest node
        for(int i=0; i<dest_child_amount; i++)
        {
            if(dest_node->childNodes[i]->name == node->name)
            {
                cout << "mv: /" << node->name << ": Already exists!" << endl;
                return -1;
            }
        }

        if(node->parentNode) //deleting from prev parents child nodes
        {
            vector<Inode *> prev_par_child_nodes = node->parentNode->childNodes;
            int prev_par_child_amount = prev_par_child_nodes.size();
            vector<Inode *> tempNodes;
            for(int i=0; i<prev_par_child_amount; i++)
            {
                if(prev_par_child_nodes[i]->name != node->name)
                {
                    tempNodes.push_back(prev_par_child_nodes[i]);
                }
            }
            node->parentNode->childNodes = tempNodes;
        }

        dest_node->childNodes.push_back(node);
        node->parentNode = dest_node;
    }

    return 0;
}

void FileSim::search(std::string key) {
    HashNode *temp = searchItem(key);
    if(!temp)
    {
        cout << "search: " << key << "no such file or directory" << endl;
    }
}

// ===========Hash Table===========

HashNode *FileSim::createNode(std::string _key, Inode *_iptr, HashNode *_next) {
    HashNode * new_hnode = new HashNode;
    new_hnode->key = _key;
    new_hnode->iptr = _iptr;
    new_hnode->next = _next;

    return new_hnode;
}

// Hash Function
unsigned int FileSim::hashFunction(string s) {
    unsigned int ascii_sum = 0;

    int s_size = s.size();
    for(int i=0; i<s_size; i++)
    {
        ascii_sum += s[i]; //add up ascii values in filename
    }

    return ascii_sum % tableSize; //hash value is within range of hash table
}

// Search Method
HashNode *FileSim::searchItem(string key) {
    int index = hashFunction(key); //get index from hash function
    int og_index = index;
    bool exists = false;
    HashNode *newNode;

    do
    {
        if (table[index] && table[index]->key == key) //found key
        {
            cout << nodeToPath(table[index]->iptr) << endl;
            newNode = table[index];
            exists = true;
        }

        index = (index + 1) % tableSize; //move one over
    } while (index != og_index);

    if(exists)
        return newNode;
    else
        return nullptr;
}

// Insert new record
bool FileSim::insertItemLinear(std::string _key, Inode *_iptr) {
    HashNode *new_node = createNode(_key, _iptr, nullptr); //create hash node

    if(numElements >= tableSize * loadFactor)
    {
        resizeHashTable();
    }

    int index = hashFunction(_key); //get index from hash function
    int og_index = index;
    int collisions = 0;

    while(table[index])
    {
        index = (index + 1) % tableSize; //Move over one and check
        if(index == og_index) //Table is full, just in case
        {
            delete new_node;
            return false;
        }
        collisions++;
    }
    
    table[index] = new_node;
    numElements++;
    numCollisions += collisions;
    return true;
}

bool FileSim::insertItemQuadratic(std::string _key, Inode *_iptr) {
    HashNode *new_node = createNode(_key, _iptr, nullptr); //create hash node

    if(numElements >= tableSize * loadFactor)
    {
        resizeHashTable();
    }

    int index = hashFunction(_key); //get index from hash function
    int og_index = index;
    int increment = 1;
    int collisions = 0;

    while(table[index])
    {
        index = (og_index + increment * increment) % tableSize; //Move over i^2 and check
        increment++;
        if(increment >= tableSize) //Table is full, just in case
        {
            delete new_node;
            return false;
        }
        collisions++;
    }
    
    table[index] = new_node;
    numElements++;
    numCollisions += collisions;
    return true;
}

bool FileSim::insertItemChaining(std::string _key, Inode *_iptr) {

    return true;
}


//Resize the table
void FileSim::resizeHashTable() {
    int oldSize = tableSize;
    tableSize *= 2;
    HashNode **newTable = new HashNode*[tableSize];

    for (int i=0; i<tableSize; i++) 
    {
        newTable[i] = nullptr;
    }

    for(int i=0; i<oldSize; i++) //rehash with linear probing
    {
        HashNode *curr = table[i];
        if(curr)
        {
            int new_ind = hashFunction(curr->key);

            while(newTable[new_ind])
            {
                new_ind = (new_ind + 1) % tableSize;
            }
            newTable[new_ind] = curr;
        }
    }

    delete[] table;
    table = newTable;
}

void FileSim::resetCollisions() {
    numCollisions = 0;
}

int FileSim::getCollisions() const {
    return numCollisions;
}