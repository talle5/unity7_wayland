

#ifndef NPROCESS_H
#define NPROCESS_H

#include "Object.h"

namespace nux
{

class NProcess : public GlobalObject<NProcess>
{
    public:
    unsigned int GetProcessID();
    unsigned int GetMainThreadID();
    unsigned int GetCurrentThreadID();

    private:
};

}

#endif
