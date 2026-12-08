#ifndef STUDENT_HPP
#define STUDENT_HPP

#include <iosfwd>
#include <string>

enum class Gender {
    M,
    F
};

enum class Status {
    Registered,
    Confirmed,
    Rejected
};

class Student {
private:
    std::string nationalId;
    std::string fullName;
    Gender gender;
    std::string phone;
    int rank;
    int majorCode;
    Status status;
    std::string studentId;

public:
    Student();
    Student(const std::string& natId,
            const std::string& name,
            Gender gen,
            const std::string& phoneNum,
            int examRank,
            int majCode);

    std::string getNationalId() const;
    std::string getFullName() const;
    Gender getGender() const;
    std::string getPhone() const;
    int getRank() const;
    int getMajorCode() const;
    Status getStatus() const;
    std::string getStudentId() const;

    void setFullName(const std::string& name);
    void setPhone(const std::string& phoneNum);
    void setRank(int examRank);
    void setStatus(Status newStatus);
    void setStudentId(const std::string& id);

    std::string genderToString() const;
    std::string statusToString() const;

    bool operator==(const Student& other) const;
    // رتبه کنکور کمتر به معنای رتبه بهتر است؛ '<' true برمی‌گرداند اگر این دانشجو رتبه عددی کمتر (بهتر) داشته باشد
    bool operator<(const Student& other) const;
};

std::ostream& operator<<(std::ostream& os, const Student& student);

#endif