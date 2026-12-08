#ifndef MAJOR_HPP
#define MAJOR_HPP

#include <string>

class Major {
private:
    int code;
    std::string name;
    int capacity;
    int enrolledCount;

public:
    Major();
    Major(int majorCode, const std::string& majorName, int majorCapacity);

    int getCode() const;
    std::string getName() const;
    int getCapacity() const;
    int getEnrolledCount() const;

    bool hasCapacity() const;
    void reserveSeat();
    void releaseSeat();
};

#endif