//
// Created by kstol on 15.11.2026.
//

#include "UIInterface.h"
#include <iostream>
#include <map>
#include <vector>

#include "constants.h"
#include "ResultSaver.h"
#include "Tree.h"

std::string buildVarsString(std::vector<std::string>& vars) {
    std::string varsString = "";
    for (int i = 0; i < vars.size(); i++) {
        varsString += vars[i] + " ";
    }
    return varsString;
}

void UIInterface::run() {
    Tree* tree = NULL;
    Result<Tree*, Error> lastResult = Result<Tree*, Error>::fail(new Error(NO_TREE));

    std::string command;
    std::string formula;

    std::vector<std::string> vars;
    std::string varsString;

    while (true) {
        std::cout << ENTER_COMMAND << std::endl;
        if (!std::getline(std::cin, command)) {
            break;
        }
        int firstSpace = command.find(' ');
        formula = firstSpace == -1 ? "" : command.substr(firstSpace + 1);
        command = firstSpace == -1 ? command : command.substr(0, firstSpace);

        if (command == EXIT) {
            if (formula.empty()) {
                break;
            }
            std::cout << COMMAND_ARGUEMNTS << std::endl;
        }
        else if (command == ENTER) {
            lastResult = Tree::enterResult(formula);
            if (lastResult.isSuccess()) {
                delete tree;
                tree = lastResult.getValue();
                vars = tree->vars();
                varsString = buildVarsString(vars);
            } else {
                const std::vector<Error*>& errs = lastResult.getErrors();
                for (size_t i = 0; i < errs.size(); i++) {
                    std::cout << errs[i]->getDescription() << std::endl;
                }
            }
        }
        else if (command == SAVE) {
            if (!formula.empty()) {
                ResultSaver<Tree*>::save(lastResult, formula);
            } else {
                std::cout << COMMAND_ARGUEMNTS << std::endl;
            }
        }
        else if (command == PRINT) {
            if (formula.empty()) {
                if (tree != NULL) {
                    tree->print();
                } else {
                    std::cout << NO_TREE << std::endl;
                }
            } else {
                std::cout << COMMAND_ARGUEMNTS << std::endl;
            }
        }
        else if (command == VARS) {
            if (formula.empty()) {
                std::cout << varsString << std::endl;
            } else {
                std::cout << COMMAND_ARGUEMNTS << std::endl;
            }
        }
        else if (command == COMP) {
            if (tree != NULL) {
                tree->comp(formula, vars);
            } else {
                std::cout << NO_TREE << std::endl;
            }
        }
        else if (command == JOIN) {
            if (tree != NULL) {
                Result<Tree*, Error> joinRes = Tree::enterResult(formula);
                if (joinRes.isSuccess()) {
                    Tree* otherTree = joinRes.getValue();
                    *tree = *tree + *otherTree;
                    delete otherTree;

                    lastResult = Result<Tree*, Error>::ok(tree);
                    tree->print();
                    vars = tree->vars();
                    varsString = buildVarsString(vars);
                } else {
                    const std::vector<Error*>& errs = joinRes.getErrors();
                    for (size_t i = 0; i < errs.size(); i++) {
                        std::cout << errs[i]->getDescription() << std::endl;
                    }
                }
            } else {
                std::cout << NO_TREE << std::endl;
            }
        }
        else {
            std::cout << UNKNOWN_COMMAND << std::endl;
        }
    }

    delete tree;
}
