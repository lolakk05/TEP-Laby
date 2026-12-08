//
// Created by kstol on 10.11.2026.
//

#ifndef LIST_4__NODE_H
#define LIST_4__NODE_H
#include <map>
#include <string>
#include <vector>

enum Type {
    op,
    num,
    var,
};

class Node {
private:
    std::string value;
    std::vector<Node*> children;
    Type type;

    void determine(const std::string& token);
    double getNumericValue();
public:
    Node();
    Node(const std::string& value);
    ~Node();
    Node(const Node& other);

    bool isLeaf() const;

    Node& operator=(Node other);

    void build(const std::vector<std::string>& tokens, int& counter, bool& corrected, bool& missing);
    std::string toString();
    void vars(std::vector<std::string>& vars);
    double comp(std::map<std::string, double>& varsMap);

    bool joinNode(Node* otherNode);
    void addChild(Node* child);
};


#endif //LIST_4__NODE_H
