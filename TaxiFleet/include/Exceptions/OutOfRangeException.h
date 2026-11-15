#ifndef OUT_OF_RANGE_EXCEPTION_H
#define OUT_OF_RANGE_EXCEPTION_H

#include "BaseException.h"

class OutOfRangeException : public BaseException {
public:
    OutOfRangeException(const string& msg) : BaseException(msg) {}
};

#endif