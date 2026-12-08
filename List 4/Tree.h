//
// Created by kstol on 10.11.2026.
//

#ifndef LIST_4__TREE_H
#define LIST_4__TREE_H

#include <map>

#include "Node.h"
#include "Result.h"
#include "Error.h"

class Tree {
private:
    Node *root;

    static Result<Node*, Error> parse(std::vector<std::string>& tokens);
    static bool isOperator(const std::string& token);
    static int getCount(const std::string& op);
    static bool isValidVar(const std::string& token);
public:
    Tree();
    ~Tree();
    Tree(const Tree& other);
    Tree(Node* rootNode);

    Tree& operator=(Tree other);
    Tree operator+(const Tree& other) const;

    void enter(const std::string& formula);
    void print();
    std::vector<std::string> vars();
    void comp(const std::string& formula, std::vector<std::string> vars);

    void join(const std::string& formula);

    static Result<Tree*, Error> enterResult(const std::string& formula);
    std::string toString() const;
};


#endif //LIST_3__TREE_H
