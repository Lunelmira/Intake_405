#include "Student.hpp"
#include "UniversityError.hpp"

#include <cctype>
#include <ostream>

namespace {

bool isAllDigits(const std::string& value) {
    if (value.empty()) {
        return false;
    }
    for (std::size_t i = 0; i < value.size(); ++i) {
        if (!std::isdigit(static_cast<unsigned char>(value[i]))) {
            return false;
        }
    }
    return true;
}

bool isValidNationalIdFormat(const std::string& id) {
    return id.size() == 10 && isAllDigits(id);
}

bool isValidFullName(const std::string& name) {
    if (name.empty() || name.find(',') != std::string::npos) {
        return false;
    }
    for (std::size_t i = 0; i < name.size(); ++i) {
        if (!std::isspace(static_cast<unsigned char>(name[i]))) {
            return true;
        }
    }
    return false;
}

bool isValidGender(Gender gender) {
    return gender == Gender::M || gender == Gender::F;
}

bool isValidPhoneFormat(const std::string& phone) {
    return phone.size() == 11 &&
           isAllDigits(phone) &&
           phone[0] == '0' &&
           phone[1] == '9';
}

bool isValidMajorCode(int code) {
    return code == 11 || code == 12 || code == 13;
}

} // namespace

Student::Student()
    : nationalId(""),
      fullName(""),
      gender(Gender::M),
      phone(""),
      rank(0),
      majorCode(0),
      status(Status::Registered),
      studentId("") {
}

Student::Student(const std::string& natId,
                 const std::string& name,
                 Gender gen,
                 const std::string& phoneNum,
                 int examRank,
                 int majCode)
    : nationalId(""),
      fullName(""),
      gender(gen),
      phone(""),
      rank(0),
      majorCode(0),
      status(Status::Registered),
      studentId("") {
    if (!isValidNationalIdFormat(natId)) {
        throw UniversityError("National ID must be exactly 10 digits.");
    }
    if (!isValidFullName(name)) {
        throw UniversityError("Full name cannot be empty or contain a comma.");
    }
    if (!isValidGender(gen)) {
        throw UniversityError("Invalid gender. Allowed values: M or F.");
    }
    if (!isValidPhoneFormat(phoneNum)) {
        throw UniversityError("Phone number must be 11 digits starting with 09.");
    }
    if (examRank <= 0) {
        throw UniversityError("Rank must be a positive integer.");
    }
    if (!isValidMajorCode(majCode)) {
        throw UniversityError("Invalid major code. Allowed codes: 11, 12, 13.");
    }

    nationalId = natId;
    fullName = name;
    phone = phoneNum;
    rank = examRank;
    majorCode = majCode;
    status = Status::Registered;
    studentId = "";
}

std::string Student::getNationalId() const {
    return nationalId;
}

std::string Student::getFullName() const {
    return fullName;
}

Gender Student::getGender() const {
    return gender;
}

std::string Student::getPhone() const {
    return phone;
}

int Student::getRank() const {
    return rank;
}

int Student::getMajorCode() const {
    return majorCode;
}

Status Student::getStatus() const {
    return status;
}

std::string Student::getStudentId() const {
    return studentId;
}

void Student::setFullName(const std::string& name) {
    if (!isValidFullName(name)) {
        throw UniversityError("Full name cannot be empty or contain a comma.");
    }
    fullName = name;
}

void Student::setPhone(const std::string& phoneNum) {
    if (!isValidPhoneFormat(phoneNum)) {
        throw UniversityError("Phone number must be 11 digits starting with 09.");
    }
    phone = phoneNum;
}

void Student::setRank(int examRank) {
    if (examRank <= 0) {
        throw UniversityError("Rank must be a positive integer.");
    }
    rank = examRank;
}

void Student::setStatus(Status newStatus) {
    status = newStatus;
}

void Student::setStudentId(const std::string& id) {
    studentId = id;
}

std::string Student::genderToString() const {
    return (gender == Gender::M) ? "M" : "F";
}

std::string Student::statusToString() const {
    switch (status) {
        case Status::Registered:
            return "Registered";
        case Status::Confirmed:
            return "Confirmed";
        case Status::Rejected:
            return "Rejected";
    }
    return "Unknown";
}

bool Student::operator==(const Student& other) const {
    return nationalId == other.nationalId;
}

bool Student::operator<(const Student& other) const {
    return rank < other.rank;
}

std::ostream& operator<<(std::ostream& os, const Student& student) {
    std::string displayedId = student.getStudentId().empty()
                                  ? "--------"
                                  : student.getStudentId();
    os << "[" << displayedId << "] "
       << student.getFullName()
       << " (" << student.genderToString() << ")"
       << " | Major: " << student.getMajorCode()
       << " | Rank: " << student.getRank()
       << " | " << student.statusToString();
    return os;
}