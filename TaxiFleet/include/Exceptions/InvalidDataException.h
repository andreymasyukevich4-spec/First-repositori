#ifndef INVALID_DATA_EXCEPTION_H
#define INVALID_DATA_EXCEPTION_H

#include "BaseException.h"

class InvalidDataException : public BaseException {
public:
    InvalidDataException(const string& msg) : BaseException(msg) {}
};

#endif