#ifndef LIST_4_RESULTSAVER_H
#define LIST_4_RESULTSAVER_H

#include "Result.h"
#include "Tree.h"
#include "Error.h"
#include <fstream>
#include <string>
#include <vector>

template <typename T>
class ResultSaver {
public:
    static Result<void, Error> save(const Result<T, Error>& result, const std::string& filename);
};

template <>
class ResultSaver<Tree*> {
public:
    static Result<void, Error> save(const Result<Tree*, Error>& result, const std::string& filename);
};

#include "ResultSaver.tpp"

#endif