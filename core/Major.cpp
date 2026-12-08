#include "Major.hpp"
#include "UniversityError.hpp"

Major::Major() : code(0), name(""), capacity(0), enrolledCount(0) {
}

Major::Major(int majorCode, const std::string& majorName, int majorCapacity)
    : code(majorCode), name(majorName), capacity(majorCapacity), enrolledCount(0) {
    if (majorCode != 11 && majorCode != 12 && majorCode != 13) {
        throw UniversityError("Invalid major code. Allowed codes: 11, 12, 13.");
    }
    if (majorName.empty()) {
        throw UniversityError("Major name cannot be empty.");
    }
    if (majorCapacity <= 0) {
        throw UniversityError("Major capacity must be a positive integer.");
    }
}

int Major::getCode() const {
    return code;
}

std::string Major::getName() const {
    return name;
}

int Major::getCapacity() const {
    return capacity;
}

int Major::getEnrolledCount() const {
    return enrolledCount;
}

bool Major::hasCapacity() const {
    return enrolledCount < capacity;
}

void Major::reserveSeat() {
    if (!hasCapacity()) {
        throw UniversityError("Major capacity is full.");
    }
    ++enrolledCount;
}

void Major::releaseSeat() {
    if (enrolledCount > 0) {
        --enrolledCount;
    }
}