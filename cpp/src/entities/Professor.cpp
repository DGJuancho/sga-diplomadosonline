#include "entities/Professor.hpp"

#include <algorithm>
#include <cctype>

namespace sga::entities
{

    namespace
    {

        std::string stripCopy(const std::string &value)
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

    } // namespace

    Professor::Professor(
        const std::string &nationalId,
        const std::string &fullName,
        const std::string &email,
        const std::string &specialty,
        const std::string &assignedSubject)
        : Person(nationalId, fullName, email),
          specialty_(stripCopy(specialty)),
          assignedSubject_(stripCopy(assignedSubject)) {}

    std::string Professor::getRole() const
    {
        return "Profesor";
    }

    const std::string &Professor::getSpecialty() const
    {
        return specialty_;
    }

    const std::string &Professor::getAssignedSubject() const
    {
        return assignedSubject_;
    }

} // namespace sga::entities