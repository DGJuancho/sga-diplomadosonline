#pragma once

#include <string>

namespace sga::entities
{

    class Person
    {
    public:
        virtual ~Person() = default;

        const std::string &getNationalId() const;
        const std::string &getFullName() const;
        const std::string &getEmail() const;

        virtual std::string getRole() const = 0;

    protected:
        Person(const std::string &nationalId, const std::string &fullName, const std::string &email);

    private:
        std::string nationalId_;
        std::string fullName_;
        std::string email_;
    };

} // namespace sga::entities