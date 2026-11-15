#ifndef DUPLICATE_EXCEPTION_H
#define DUPLICATE_EXCEPTION_H

#include "BaseException.h"

class DuplicateException : public BaseException {
public:
    DuplicateException(const string& msg) : BaseException(msg) {}
};

#endif