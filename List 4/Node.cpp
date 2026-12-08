//
// Created by kstol on 10.11.2026.
//

#include "Node.h"

#include <cmath>
#include <cstdlib>
#include <iostream>
#include <sstream>

#include "constants.h"

bool isNumber(const std::string& token) {
    if (token.empty()) {
        return false;
    }
    for (int i = 0; i < token.size(); i++) {
        if (!isdigit(token[i])) {
            return false;
        }
    }
    return true;
}

Node::Node(): value("1") {
    determine(value);
}

Node::Node(const std::string& token): value(token) {
    determine(value);
}

Node::~Node() {
    for (int i = 0; i < children.size(); i++) {
        delete children[i];
    }
    children.clear();
}

Node::Node(const Node &other):
    value(other.value),
    type(other.type) {
    for (int i = 0; i < other.children.size(); i++) {
        children.push_back(new Node(*other.children[i]));
    }
}

bool Node::isLeaf() const {
    return children.empty();
}

Node& Node::operator=(Node other) {
    std::swap(value, other.value);
    std::swap(type, other.type);
    std::swap(children, other.children);
    return *this;
}

void Node::determine(const std::string& token) {
    if (token == "+" || token == "-" || token == "*" || token == "/" || token == "sin" || token == "cos") {
        type = op;
    } else if (isNumber(token)) {
        type = num;
    } else {
        type = var;
    }
}

double Node::getNumericValue() {
    double result = 0.0;
    for (int i = 0; i < value.size(); i++) {
        result = result * 10.0 + (value[i] - '0');
    }
    return result;
}

void Node::build(const std::vector<std::string>& tokens, int& counter, bool& corrected, bool& missing) {
    if (counter >= tokens.size()) {
        corrected = true;
        missing = true;
        value = "1";
        determine(value);
        return;
    }

    value = tokens[counter];
    counter++;
    determine(value);

    if (type != op) {
        std::string cleaned;
        for (int i = 0; i < value.size(); i++) {
            if (std::isalnum(value[i])) {
                cleaned += value[i];
            }
        }

        if (cleaned != value) {
            std::cout << INVALID_REMOVED << value << std::endl;
            corrected = true;
        }

        if (cleaned.empty()) {
            std::cout << value << REPLACED << std::endl;
            cleaned = "1";
            corrected = true;
        }

        value = cleaned;
        type = isNumber(value) ? num : var;
    }

    int needed = 0;
    if (type == op) {
        if (value == "sin" || value == "cos") {
            needed = 1;
        } else {
            needed = 2;
        }
    }

    for (int i = 0; i < needed; i++) {
        Node* child = new Node();
        child->build(tokens, counter, corrected, missing);
        children.push_back(child);
    }
}

std::string Node::toString() {
    std::string result = value;
    for (int i = 0; i < children.size(); i++) {
        result += " " + children[i]->toString();
    }
    return result;
}

void Node::vars(std::vector<std::string>& vars) {
    if (type == var) {
        bool alreadyIn = false;
        for (int i = 0; i < vars.size(); i++) {
            if (vars[i] == value) {
                alreadyIn = true;
            }
        }
        if (!alreadyIn) {
            vars.push_back(value);
        }
    }

    for (int i = 0; i < children.size(); i++) {
        children[i]->vars(vars);
    }
}

double Node::comp(std::map<std::string, double> &varsMap) {
    if (type == num) {
        return getNumericValue();
    }

    if (type == var) {
        return varsMap[value];
    }

    if (value == "+") {
        return children[0]->comp(varsMap) + children[1]->comp(varsMap);
    }

    if (value == "-") {
        return children[0]->comp(varsMap) - children[1]->comp(varsMap);
    }

    if (value == "*") {
        return children[0]->comp(varsMap) * children[1]->comp(varsMap);
    }

    if (value == "/") {
        double div = children[1]->comp(varsMap);
        if (div == 0) {
            throw std::runtime_error(ZERO_DIVISION);
        }
        return children[0]->comp(varsMap) / div;
    }

    if (value == "sin") {
        return std::sin(children[0]->comp(varsMap));
    }

    if (value == "cos") {
        return std::cos(children[0]->comp(varsMap));
    }

    return 0.0;
}

bool Node::joinNode(Node* otherRoot) {
    for (int i = 0; i < children.size(); i++) {
        if (children[i]->children.empty()) {
            delete children[i];
            children[i] = new Node(*otherRoot);
            return true;
        }
        if (children[i]->joinNode(otherRoot)) {
            return true;
        }
    }
    return false;
}

void Node::addChild(Node *child) {
    children.push_back(child);
}
