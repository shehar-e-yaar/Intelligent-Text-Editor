#ifndef COMMON_H
#define COMMON_H
#include <iostream>
#include<string>

class Node {
public:
    char data;
    Node* next;
    Node* prev;
    Node() : next(nullptr), prev(nullptr), data('\0') {}
    Node(char c) : next(nullptr), prev(nullptr), data(c) {}
};

class ActionNode {
public:
    //tells what type of action the user takes
    std::string type;
    // Makes a copy of the characters the user types for Undo/deletion later
    char charData;
    ActionNode* next;
    ActionNode() : next(nullptr), charData('\0'), type("") {}
    ActionNode(std::string t, char c) : next(nullptr), charData(c), type(t){}
};
#endif