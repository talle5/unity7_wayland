

#ifndef VALIDATOR_H
#define VALIDATOR_H

#include <pcre2.h>
#include <string>

namespace nux
{

class Validator
{
    public:
    enum State { Invalid = 0, Intermediate, Acceptable };

    Validator();
    virtual ~Validator();

    [[nodiscard]] virtual Validator *Clone() const = 0;

    virtual Validator::State Validate(const char *str) const;
    virtual void Alternative(const char * ) {}

    protected:
    bool InitRegExp();
    std::string _regexp_str;
    pcre2_code; *_regexp;
};
}

#endif
