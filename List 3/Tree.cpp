//
// Created by kstol on 10.11.2026.
//

#include "Tree.h"

#include <iostream>
#include <sstream>

#include "constants.h"

std::vector<std::string> splitFormula(const std::string& formula) {
    std::vector<std::string> tokens;
    std::string currentToken;


    for (int i = 0; i < formula.length(); i++) {
        if (formula[i] != ' ') {
            currentToken += formula[i];
        } else {
            if (!currentToken.empty()) {
                tokens.push_back(currentToken);
                currentToken = "";
            }
        }
    }

    if (!currentToken.empty()) {
        tokens.push_back(currentToken);
    }

    return tokens;
}

Tree::Tree() {
    root = new Node("1");
}
Tree::~Tree() {
    delete root;
}

Tree::Tree(const Tree &other) {
    if (other.root != NULL) {
        root = new Node(*other.root);
    } else {
        root = NULL;
    }
}

Tree& Tree::operator=(Tree other) {
    std::swap(root, other.root);
    return *this;
}

Tree Tree::operator+(const Tree &other) const {
    Tree result(*this);
    if (result.root->isLeaf()) {
        delete result.root;
        result.root = new Node(*other.root);
    } else {
        result.root->joinNode(other.root);
    }
    return result;
}

void Tree::enter(const std::string &formula) {
    std::vector<std::string> tokens = splitFormula(formula);

    delete root;
    root = new Node();

    int offset = 0;
    bool corrected = false;
    bool missing = false;

    root->build(tokens, offset, corrected, missing);

    if (missing) {
        std::cout << MISSING_FILLED << std::endl;
    }

    if (offset < tokens.size()) {
        std::cout << TOO_MANY_SKIPPED << std::endl;
    }

    if (corrected || offset < tokens.size()) {
        print();
    }
}

void Tree::print() {
    if (root != NULL) {
        std::cout << root->toString() << std::endl;
    }
}

std::vector<std::string> Tree::vars() {
    std::vector<std::string> vars;
    if (root != NULL) {
        root->vars(vars);
    }
    return vars;
}

void Tree::comp(const std::string& formula, std::vector<std::string> vars) {
    std::vector<std::string> tokens = splitFormula(formula);

    if (vars.size() != tokens.size()) {
        std::cout << EXPECTED <<  vars.size() << std::endl;
        std::cout << GIVEN << tokens.size() << std::endl;
        return;
    }

    double value;

    std::map<std::string, double> varsMap;
    for (int i = 0; i < tokens.size(); i++) {
        std::istringstream number(tokens[i]);
        if (number >> value && number.eof()) {
            varsMap[vars[i]] = value;
        } else {
            std::cout << INVALID_ARGUMENT << std::endl;
            return;
        }
    }

    if (root != NULL) {
        try {
            double result = root->comp(varsMap);
            std::cout << result << std::endl;
        } catch (const std::runtime_error& e) {
            std::cout << e.what() << std::endl;
        }
    }
}

void Tree::join(const std::string& formula) {
    Tree otherTree;
    otherTree.enter(formula);
    *this = *this + otherTree;
}
