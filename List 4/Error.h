//
// Created by kstol on 7.12.2026.
//

#ifndef LIST_4_ERROR_H
#define LIST_4_ERROR_H
#include <string>


class Error {
private:
    std::string description;
public:
    Error(std::string text);
    std::string getDescription();
};


#endif //LIST_4_ERROR_H
