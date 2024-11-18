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
}

FileSim::~FileSim() {
    // Any postprocessing that may be required
 
}



// ===========Helper methods===========

int FileSim::makeNode(std::string name, bool isDirectory) {
    return 0;
}

Inode* getChild(Inode* parent, std::string name) {
    return nullptr;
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
    if (path == "..") {
        return currentDir->parentNode;
    }

    // 2 & 3
    Inode *node;
    if (path.front() == '/') {
        node = root; // 2
        path = path.substr(1);
        
    } else {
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

int recursiveDelete(Inode *node) {
 
    return 0;
}

void treeHelper(Inode* node, int level) {
    // Recursively print the node's contents
}

std::string timeToString(time_t t) {
    return std::string();
}

// ===========Public API===========

int FileSim::touch(std::string fileName) {

    return 0;
    //return makeNode(fileName, false);
}

int FileSim::mkdir(std::string dirName) {
    return makeNode(dirName, true);
}

void FileSim::ls() {
 
}

void FileSim::pwd() {
 }

void FileSim::tree() {
 }

int FileSim::cat(std::string path) {
 
    return 0;
}

int FileSim::stat(std::string path) {
 
    return 0;
}

int FileSim::edit(std::string path, std::string newValue) {
    // Overwrite the file with a new value
 
    return 0;
}

int FileSim::cd(std::string dirPath) {
 
    return 0;
}

int FileSim::rm(std::string path, bool recursive) {
   

    return 0;
    
}

int FileSim::mv(std::string originPath, std::string destPath) {
 

    return 0;
}

void FileSim::search(std::string key) {
    // comments
}

// ===========Hash Table===========

HashNode *FileSim::createNode(std::string _key, Inode *_iptr, HashNode *_next) {

}

// Hash Function
unsigned int FileSim::hashFunction(string s) {
    
    return 0;
}

// Search Method
HashNode *FileSim::searchItem(string key) {

    return 0;
}

    return nullptr; // Key not found
}

// Insert new record
bool FileSim::insertItemLinear(std::string _key, Inode *_iptr) {
    return true;
}

bool FileSim::insertItemQuadratic(std::string _key, Inode *_iptr) {

    return true;
}

bool FileSim::insertItemChaining(std::string _key, Inode *_iptr) {

    return true;
}


//Resize the table
void FileSim::resizeHashTable() {

}

void FileSim::resetCollisions() {
 
}

int FileSim::getCollisions() const {

}