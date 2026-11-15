#ifndef NOT_FOUND_EXCEPTION_H
#define NOT_FOUND_EXCEPTION_H

#include "BaseException.h"

class NotFoundException : public BaseException {
public:
    NotFoundException(const string& msg) : BaseException(msg) {}
};

#endif