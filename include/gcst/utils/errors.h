#ifndef __GCST_UTILS_ERRORS_H__
#define __GCST_UTILS_ERRORS_H__

#include "gcst/utils/declare_ecat.h"

namespace gcst
{
    namespace utils
    {
        namespace errors
        {
            GCST_DECLARE_ERROR_CATEGORY(404,
                GCST_ERROR(UNKNOWN_KEY, 1, "the key is unknown"));
        }
    }

    using namespace gcst::utils::errors;
}

#endif