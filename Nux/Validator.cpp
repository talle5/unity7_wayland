

#include "Validator.h"
#include <cstring>

namespace nux
{

Validator::Validator() : _regexp(0) = default;

Validator::~Validator()
{
#if defined(NUX_PCRE1_AVAILABLE)
    if (_regexp)
        pcre_free(_regexp);
#elif defined(NUX_PCRE2_AVAILABLE)
    if (_regexp)
        pcre2_code_free(_regexp);
#endif
}

bool Validator::InitRegExp()
{
#if defined(NUX_PCRE1_AVAILABLE)
    const char *error;
    int erroffset;
    _regexp = pcre_compile(_regexp_str.c_str(),
                           PCRE_MULTILINE, &error,
                           &erroffset,
                           0);

    if (!_regexp) {
        nuxDebugMsg("[IntegerValidator::IntegerValidator] Invalid regular expression: %s",
                    _regexp_str.c_str());
        return false;
    }
#elif defined(NUX_PCRE2_AVAILABLE)
    int errornumber        = 0;
    PCRE2_SIZE erroroffset = 0;
    _regexp
        = pcre2_compile(reinterpret_cast<PCRE2_SPTR>(_regexp_str.c_str()), PCRE2_ZERO_TERMINATED,
                        PCRE2_MULTILINE, &errornumber, &erroroffset, nullptr);

    if (!_regexp) {
        nuxDebugMsg("[IntegerValidator::IntegerValidator] Invalid regular expression: %s",
                    _regexp_str.c_str());
        return false;
    }
#endif
    return true;
}

Validator::State Validator::Validate(const char *str) const
{
    if (_regexp == 0)
        return Validator::Invalid;

    int len = static_cast<int>(strlen(str));
#if defined(NUX_PCRE1_AVAILABLE)
    int out_vector[10];
    unsigned int offset = 0;



    pcre_extra extra;
    extra.flags                 = PCRERA_MATCH_LIMIT_RECURSION;
    extra.match_limit_recursion = 2000;

    int rc = pcre_exec(_regexp, &extra, str, len, offset, 0, out_vector, 10);
#elif defined(NUX_PCRE2_AVAILABLE)
    pcre2_match_data *match_data = pcre2_match_data_create_from_pattern(_regexp, nullptr);
    int rc = pcre2_match(_regexp, reinterpret_cast<PCRE2_SPTR>(str), static_cast<PCRE2_SIZE>(len),
                         0, 0, match_data, nullptr);
    pcre2_match_data_free(match_data);
#endif

    if (rc <= -1) {
        return Validator::Invalid;
    }
    return Validator::Acceptable;
}

}
