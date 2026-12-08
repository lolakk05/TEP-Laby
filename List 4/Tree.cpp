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

bool isNumber(const std::string& token);

Tree::Tree(Node *rootNode): root(rootNode) {}

std::string Tree::toString() const {
    return root != NULL ? root->toString() : "";
}

bool Tree::isOperator(const std::string &token) {
    return token == "+" || token == "-" || token == "*" || token == "/" || token == "sin" || token == "cos";
}

int Tree::getCount(const std::string &op) {
    return (op == "sin" || op == "cos") ? 1 : 2;
}

bool Tree::isValidVar(const std::string &token) {
    if (token.empty()) return false;
    bool hasLetter = false;
    for (int i = 0; i < token.length(); i++) {
        if (!std::isalnum(token[i])) return false;
        if (std::isalpha(token[i])) hasLetter = true;
    }
    return hasLetter;
}

Result<Node *, Error> Tree::parse(std::vector<std::string> &tokens) {
    if (tokens.empty()) {
        return Result<Node*, Error>::fail(new Error(MISSING_ARGS));
    }

    std::string token = tokens[0];
    tokens.erase(tokens.begin());

    if (isOperator(token)) {
        Node* node = new Node(token);
        int count = getCount(token);

        for (int i = 0; i < count; i++) {
            Result<Node*, Error> childRes = parse(tokens);
            if (!childRes.isSuccess()) {
                delete node;
                return Result<Node*, Error>::fail(childRes.getErrors());
            }
            node->addChild(childRes.getValue());
        }
        return Result<Node*, Error>::ok(node);
    }

    if (isNumber(token) || isValidVar(token)) {
        return Result<Node*, Error>::ok(new Node(token));
    }

    return Result<Node*, Error>::fail(new Error(INVALID_TOKEN + token));
}

Result<Tree*, Error> Tree::enterResult(const std::string& formula) {
    std::vector<std::string> tokens = splitFormula(formula);

    if (tokens.empty()) {
        return Result<Tree*, Error>::fail(new Error(EMPTY_FORMULA));
    }

    Result<Node*, Error> parsedResult = parse(tokens);

    if (parsedResult.isSuccess()) {
        if (!tokens.empty()) {
            delete parsedResult.getValue();
            return Result<Tree*, Error>::fail(new Error(TOO_MANY_ARGS));
        }
        return Result<Tree*, Error>::ok(new Tree(parsedResult.getValue()));
    }
    return Result<Tree*, Error>::fail(parsedResult.getErrors());
}
