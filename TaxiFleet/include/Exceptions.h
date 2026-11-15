#ifndef EXCEPTIONS_H
#define EXCEPTIONS_H

#include <exception>
#include <string>

using namespace std;

class InvalidDataException : public exception {
private:
    string message;
public:
    InvalidDataException(const string& msg) : message(msg) {}
    const char* what() const noexcept override { return message.c_str(); }
};

class NotFoundException : public exception {
private:
    string message;
public:
    NotFoundException(const string& msg) : message(msg) {}
    const char* what() const noexcept override { return message.c_str(); }
};

class DuplicateException : public exception {
private:
    string message;
public:
    DuplicateException(const string& msg) : message(msg) {}
    const char* what() const noexcept override { return message.c_str(); }
};

class ConstraintException : public exception {
private:
    string message;
public:
    ConstraintException(const string& msg) : message(msg) {}
    const char* what() const noexcept override { return message.c_str(); }
};

class OutOfRangeException : public exception {
private:
    string message;
public:
    OutOfRangeException(const string& msg) : message(msg) {}
    const char* what() const noexcept override { return message.c_str(); }
};

#endif