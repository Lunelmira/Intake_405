#include "UniversityError.hpp"

UniversityError::UniversityError(const std::string& msg) : message(msg) {
}

std::string UniversityError::getMessage() const {
    return message;
}

const char* UniversityError::what() const {
    return message.c_str();
}