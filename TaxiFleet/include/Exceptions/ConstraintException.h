#ifndef CONSTRAINT_EXCEPTION_H
#define CONSTRAINT_EXCEPTION_H

#include "BaseException.h"

class ConstraintException : public BaseException {
public:
    ConstraintException(const string& msg) : BaseException(msg) {}
};

#endif