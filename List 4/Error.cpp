//
// Created by kstol on 7.12.2026.
//

#include "Error.h"

Error::Error(std::string text): description(text) {}

std::string Error::getDescription() {
    return this->description;
}
