#ifndef __GCST_UTILS_DECLARE_ECAT_H__
#define __GCST_UTILS_DECLARE_ECAT_H__

#include <string>
#include <type_traits>
#include <system_error>

#include "gcst/utils/macro.h"

namespace gcst::utils::errors::detail
{
    class kind_category : public std::error_category
    {
        private:
            const char* _name;
            std::string (*_message)(int);
            
        public:
            kind_category(const char* lname, std::string (*lmessage)(int))
                : _name(lname), _message(lmessage) {}

            const char* name() const noexcept override { return this->_name; }
            std::string message(int ev) const override { return this->_message(ev); }
    };

    template <class E>
    concept error_code_enum = std::is_enum_v <E> && requires (E e) {gcst_error_code_enum_tag(e); };
}

template <gcst::utils::errors::detail::error_code_enum E>
struct std::is_error_code_enum <E> : std::true_type {};

#define GCST_ERROR(name, value, text) (name, value, text)
#define GCST_ECAT_ENUM_ITEM_(name, value, text) name = value
#define GCST_ECAT_CASE_(name, value, text) case gcst_enum_::name: return text;

#define GCST_DECLARE_ERROR_CATEGORY(Code, ...) \
    enum class E##Code : int { GCST_FOR_EACH_(GCST_ECAT_ENUM_ITEM_, __VA_ARGS__) }; \
    void gcst_error_code_enum_tag(E##Code); \
    \
    inline std::string e##Code##_message(int ev) \
    { \
        using gcst_enum_ = E##Code; \
        switch (static_cast <gcst_enum_> (ev)) \
        { \
            GCST_FOR_EACH_(GCST_ECAT_CASE_, __VA_ARGS__) \
        } \
        return "unknown gcst." #Code " error"; \
    } \
    \
    inline const std::error_category& e##Code##_category() \
    { \
        static const ::gcst::utils::errors::detail::kind_category \
            instance("gcst." #Code, e##Code##_message); \
        return instance; \
    } \
    \
    inline std::error_code make_error_code(E##Code e) \
    { \
        return {static_cast <int> (e), e##Code##_category()};\
    } \
    \
    static_assert(std::is_error_code_enum_v <E##Code>)

#endif