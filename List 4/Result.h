//
// Created by kstol on 7.12.2026.
//

#ifndef LIST_4_RESULT_H
#define LIST_4_RESULT_H

#include <vector>

template <typename T, typename E>
class Result {
public:
    Result(const T& value);
    Result(E* error);
    Result(std::vector<E*>& errors);
    Result(const Result& other);

    ~Result();

    static Result ok(const T& value);
    static Result fail(E* error);
    static Result fail(std::vector<E*>& errors);

    Result& operator=(const Result& other);

    bool isSuccess();

    T getValue();
    std::vector<E*>& getErrors();
private:
    T* value;
    std::vector<E*> errors;

    void copyErrors(const std::vector<E*>& errors);
    void deleteErrors();
};

template <typename E>
class Result<void, E>
{
public:
    Result();
    Result(E *error);
    Result(std::vector<E*>& errors);
    Result(const Result& other);
    ~Result();
    static Result ok();
    static Result fail(E* error);
    static Result fail(std::vector<E*>& errors);
    Result& operator=(const Result& other);
    bool isSuccess();

    std::vector<E*>& getErrors();
private:
    std::vector<E*> errors;
};



#endif //LIST_4_RESULT_H
