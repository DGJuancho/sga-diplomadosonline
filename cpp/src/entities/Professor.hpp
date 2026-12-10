#pragma once

#include <string>

#include "entities/Person.hpp"

namespace sga::entities
{

    class Professor : public Person
    {
    public:
        Professor(
            const std::string &nationalId,
            const std::string &fullName,
            const std::string &email,
            const std::string &specialty,
            const std::string &assignedSubject);

        std::string getRole() const override;
        const std::string &getSpecialty() const;
        const std::string &getAssignedSubject() const;

    private:
        std::string specialty_;
        std::string assignedSubject_;
    };

} // namespace sga::entities