template <typename T>
Result<void, Error> ResultSaver<T>::save(const Result<T, Error>& result, const std::string& filename) {
    std::ofstream file(filename.c_str());
    if (!file.is_open()) {
        return Result<void, Error>::fail(new Error("Cannot open file: " + filename));
    }

    if (!result.isSuccess()) {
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