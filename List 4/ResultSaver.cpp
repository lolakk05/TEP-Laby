#include "ResultSaver.h"

Result<void, Error> ResultSaver<Tree*>::save(const Result<Tree*, Error>& result, const std::string& filename) {
    std::ofstream file(filename.c_str());
    if (!file.is_open()) {
        return Result<void, Error>::fail(new Error("Cannot open file: " + filename));
    }

    if (result.isSuccess()) {
        if (result.getValue() != NULL) {
            file << result.getValue()->toString() << std::endl;
        }
    } else {
        std::vector<Error*> errs = result.getErrors();
        for (size_t i = 0; i < errs.size(); ++i) {
            if (errs[i] != NULL) {
                file << "Error: " << errs[i]->getDescription() << std::endl;
            }
        }
    }

    file.close();
    return Result<void, Error>::ok();
}