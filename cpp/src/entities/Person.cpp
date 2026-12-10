#include "entities/Person.hpp"

#include <algorithm>
#include <cctype>

namespace sga::entities
{

    namespace
    {

        std::string trimCopy(const std::string &value)
        {
            const auto first = std::find_if_not(value.begin(), value.end(), [](unsigned char ch)
                                                { return std::isspace(ch) != 0; });
            if (first == value.end())
            {
                return "";
            }
            const auto last = std::find_if_not(value.rbegin(), value.rend(), [](unsigned char ch)
                                               { return std::isspace(ch) != 0; })
                                  .base();
            return std::string(first, last);
        }

        std::string toUpperCopy(const std::string &value)
        {
            std::string result = value;
            for (char &ch : result)
            {
                ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
            }
            return result;
        }

        std::string toLowerCopy(const std::string &value)
        {
            std::string result = value;
            for (char &ch : result)
            {
                ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
            }
            return result;
        }

    } // namespace

    Person::Person(const std::string &nationalId, const std::string &fullName, const std::string &email)
        : nationalId_(toUpperCopy(trimCopy(nationalId))),
          fullName_(trimCopy(fullName)),
          email_(toLowerCopy(trimCopy(email))) {}

    const std::string &Person::getNationalId() const
    {
        return nationalId_;
    }

    const std::string &Person::getFullName() const
    {
        return fullName_;
    }

    const std::string &Person::getEmail() const
    {
        return email_;
    }

} // namespace sga::entities