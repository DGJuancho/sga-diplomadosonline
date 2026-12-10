#pragma once

#include <optional>
#include <string>
#include <vector>

#include "entities/AcademicProgram.hpp"
#include "entities/Person.hpp"

namespace sga::entities
{

    class Student : public Person
    {
    public:
        static constexpr std::size_t MAX_GRADES = 3;
        static constexpr double MIN_GRADE = 0.0;
        static constexpr double MAX_GRADE = 20.0;

        Student(
            const std::string &nationalId,
            const std::string &fullName,
            const std::string &email,
            const AcademicProgram &program);

        Student(
            const std::string &nationalId,
            const std::string &fullName,
            const std::string &email,
            const AcademicProgram &program,
            const std::vector<std::optional<double>> &gradesList);

        std::string getRole() const override;
        std::string getProgramName() const;
        const std::vector<std::optional<double>> &getGradesList() const;

        bool addGrade(double grade);
        bool removeLastGrade();
        bool hasAvailableGradeSlot() const;
        double calculateAverage() const;
        bool isApproved() const;

    private:
        const AcademicProgram &program_;
        std::vector<std::optional<double>> gradesList_;
    };

} // namespace sga::entities