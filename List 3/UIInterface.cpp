//
// Created by kstol on 15.11.2026.
//

#include "UIInterface.h"
#include <iostream>
#include <map>

#include "constants.h"
#include "Tree.h"

std::string buildVarsString(std::vector<std::string>& vars) {
    std::string varsString = "";
    for (int i = 0; i < vars.size(); i++) {
        varsString += vars[i] + " ";
    }
    return varsString;
}

void UIInterface::run() {
    Tree tree;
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
        command = command.substr(0, firstSpace);

        if (command == EXIT) {
            if (formula.empty()) {
                break;
            }
            std::cout << COMMAND_ARGUEMNTS << std::endl;
        }
        else if (command == ENTER) {
            tree.enter(formula);
            vars = tree.vars();
            varsString = buildVarsString(vars);
        } else if (command == PRINT) {
            if (formula.empty()) {
                tree.print();
            } else {
                std::cout << COMMAND_ARGUEMNTS << std::endl;
            }
        } else if (command == VARS) {
            if (formula.empty()) {
                std::cout << varsString << std::endl;
            } else {
                std::cout << COMMAND_ARGUEMNTS << std::endl;
            }
        } else if (command == COMP) {
            tree.comp(formula, vars);
        } else if (command == JOIN) {
            tree.join(formula);
            tree.print();
            vars = tree.vars();
            varsString = buildVarsString(vars);
        }
        else {
            std::cout << UNKNOWN_COMMAND << std::endl;
        }
    }
}
