#include "include/core.hpp"
#include <iostream>

int main() {
    RBContainer<int> tree;

    tree.insert(10);
    tree.insert(5);
    tree.insert(15);
    tree.insert(3);
    tree.insert(7);

    tree.saveToFile("tree_data.txt");
    std::cout << "Data saved to file" << std::endl;

    RBContainer<int> newTree;
    newTree.loadFromFile("tree_data.txt");
    std::cout << "Data loaded from file" << std::endl;

    tree.remove(5);
    std::cout << "Element 5 removed" << std::endl;
    
    return 0;
}