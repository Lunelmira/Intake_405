#ifndef UNIVERSITY_ERROR_HPP
#define UNIVERSITY_ERROR_HPP

#include <string>

class UniversityError {
private:
    std::string message;

public:
    explicit UniversityError(const std::string& msg);

    std::string getMessage() const;
    const char* what() const;
};

#endif