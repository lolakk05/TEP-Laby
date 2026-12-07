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
Result<T, E>::Result(std::vector<E *> &errors): value(NULL) {
   copyErrors(errors);
}

template<typename T, typename E>
Result<T, E>::Result(const Result &other) {
    value = other.value;
    copyErrors(other);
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
Result<T, E> Result<T, E>::fail(std::vector<E *> &errors) {
    return Result(errors);
}

template<typename T, typename E>
Result<T, E> &Result<T, E>::operator=(const Result &other) {
    if (this != other) {
        delete value;
        deleteErrors();

        value = other.value;

    }
    return *this;
}

template<typename T, typename E>
bool Result<T, E>::isSuccess() {
    return value != NULL && errors != NULL;
}

template<typename T, typename E>
T Result<T, E>::getValue() {
    return value != NULL ? *value : new T();
}

template<typename T, typename E>
std::vector<E *> &Result<T, E>::getErrors() {
    return errors;
}

template<typename T, typename E>
void Result<T, E>::copyErrors(const std::vector<E *> &errors) {
    for (int i = 0; i < errors.size(); i++) {
        if (errors[i] != NULL) {
            this->errors.push_back(errors[i]);
        }
    }
}

template<typename T, typename E>
void Result<T, E>::deleteErrors() {
    for (size_t i = 0; i < errors.size(); i++) {
        delete errors[i];
    }
}

template<typename E>
Result<void, E>::Result() {}

template<typename E>
Result<void, E>::Result(E *pcError) {

}

