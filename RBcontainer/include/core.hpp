#pragma once
#include <memory>
#include <fstream>

template <typename T>
class RBContainer {
private:
    enum Color { RED, BLACK };
    
    struct Node {
        T data;
        Color color;
        std::shared_ptr<Node> left, right, parent;
        
        Node(const T& value);
    };
    
    std::shared_ptr<Node> root;
    
    void rotateLeft(std::shared_ptr<Node> node);
    void rotateRight(std::shared_ptr<Node> node);
    void fixInsert(std::shared_ptr<Node> node);
    void fixDelete(std::shared_ptr<Node> node);
    std::shared_ptr<Node> minimum(std::shared_ptr<Node> node);
    void transplant(std::shared_ptr<Node> nodeU, std::shared_ptr<Node> nodeV);
    void saveHelper(std::shared_ptr<Node> node, std::ofstream& file) const;
    
public:
    RBContainer();
    void insert(const T& data);
    bool remove(const T& data);
    void saveToFile(const char* filename) const;
    void loadFromFile(const char* filename);
};

#include "../src/core.tpp"