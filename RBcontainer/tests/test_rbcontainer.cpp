#include <gtest/gtest.h>
#include "../include/core.hpp"
#include <fstream>
#include <vector>

TEST(InsertTest, BasicInsert) {
    RBContainer<int> container;
    container.insert(10);
    container.insert(5);
    container.insert(15);
}

TEST(InsertTest, DifferentTypes) {
    RBContainer<std::string> stringContainer;
    stringContainer.insert("hello");
    stringContainer.insert("world");
    
    RBContainer<double> doubleContainer;
    doubleContainer.insert(3.14);
    doubleContainer.insert(2.71);
}

TEST(RemoveTest, BasicRemove) {
    RBContainer<int> container;
    container.insert(10);
    EXPECT_TRUE(container.remove(10));
    EXPECT_FALSE(container.remove(99));
}

TEST(RemoveTest, RemoveFromEmpty) {
    RBContainer<int> container;
    EXPECT_FALSE(container.remove(10));
    EXPECT_FALSE(container.remove(0));
    EXPECT_FALSE(container.remove(-5));
}

TEST(FileTest, FileOperations) {
    RBContainer<int> container;
    container.insert(10);
    container.insert(5);
    container.insert(15);
    
    container.saveToFile("test.txt");
    
    RBContainer<int> newContainer;
    newContainer.loadFromFile("test.txt");
}

TEST(FileTest, SaveEmptyContainer) {
    RBContainer<int> container;
    container.saveToFile("empty.txt");
    
    std::ifstream file("empty.txt");
    EXPECT_TRUE(file.is_open());
    file.close();
}

TEST(FileTest, LoadNonexistentFile) {
    RBContainer<int> container;
    container.loadFromFile("nonexistent.txt");
}