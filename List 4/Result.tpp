#include <stdlib.h>
#include "Result.h"

template<typename T, typename E>
Result<T, E>::Result(const T &value): value(new T(value)) {}

template<typename T, typename E>
Result<T, E>::Result(E *error): value(NULL) {
    if (error != NULL) {
        errors.push_back(error);
    }
}

template<typename T, typename E>
Result<T, E>::Result(const std::vector<E *> &errors): value(NULL) {
   copyErrors(errors);
}

template<typename T, typename E>
Result<T, E>::Result(const Result &other) {
    value = other.value != NULL ? new T(*other.value) : NULL;
    copyErrors(other.errors);
}

template<typename T, typename E>
Result<T, E>::~Result() {
    delete value;
    deleteErrors();
}

template<typename T, typename E>
Result<T, E> Result<T, E>::ok(const T &value) {
    return Result(value);
}

template<typename T, typename E>
Result<T, E> Result<T, E>::fail(E *error) {
    return Result(error);
}

template<typename T, typename E>
Result<T, E> Result<T, E>::fail(const std::vector<E *> &errors) {
    return Result(errors);
}

template<typename T, typename E>
Result<T, E> &Result<T, E>::operator=(const Result &other) {
    if (this != &other) {
        delete value;
        deleteErrors();

        value = other.value != NULL ? new T(*other.value) : NULL;
        copyErrors(other.errors);

    }
    return *this;
}

template<typename T, typename E>
bool Result<T, E>::isSuccess() const {
    return value != NULL && errors.empty();
}

template<typename T, typename E>
T Result<T, E>::getValue() const {
    return value != NULL ? *value : T();
}

template<typename T, typename E>
const std::vector<E *> &Result<T, E>::getErrors() const {
    return errors;
}

template<typename T, typename E>
void Result<T, E>::copyErrors(const std::vector<E *> &errors) {
    for (int i = 0; i < errors.size(); i++) {
        if (errors[i] != NULL) {
            this->errors.push_back(new E(*errors[i]));
        }
    }
}

template<typename T, typename E>
void Result<T, E>::deleteErrors() {
    for (size_t i = 0; i < errors.size(); i++) {
        delete errors[i];
    }
    errors.clear();
}

template<typename E>
Result<void, E>::Result() {}

template<typename E>
Result<void, E>::Result(E *error) {
    if (error != NULL) {
        errors.push_back(error);
    }
}

template<typename E>
Result<void, E>::Result(const std::vector<E *> &errors) {
    copyErrors(errors);
}

template<typename E>
Result<void, E>::Result(const Result &other) {
    copyErrors(other.errors);
}

template<typename E>
Result<void, E>::~Result() {
    deleteErrors();
}

template<typename E>
Result<void, E> Result<void, E>::ok() {
    return Result();
}

template<typename E>
Result<void, E> Result<void, E>::fail(E *error) {
    return Result(error);
}

template<typename E>
Result<void, E> Result<void, E>::fail(const std::vector<E *> &errors) {
    return Result(errors);
}

template<typename E>
Result<void, E> &Result<void, E>::operator=(const Result &other) {
    if (this != &other) {
        deleteErrors();
        copyErrors(other.errors);
    }
    return *this;
}

template<typename E>
bool Result<void, E>::isSuccess() const {
    return errors.empty();
}

template<typename E>
const std::vector<E *> &Result<void, E>::getErrors() const {
    return errors;
}

template<typename E>
void Result<void, E>::copyErrors(const std::vector<E*>& errors) {
    for (int i = 0; i < errors.size(); i++) {
        if (errors[i] != NULL) {
            this->errors.push_back(new E(*errors[i]));
        }
    }
}

template<typename E>
void Result<void, E>::deleteErrors() {
    for (size_t i = 0; i < errors.size(); i++) {
        delete errors[i];
    }
    errors.clear();
}
