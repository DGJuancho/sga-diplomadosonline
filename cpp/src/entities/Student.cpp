#include "entities/Student.hpp"

#include <cmath>

namespace sga::entities
{

    Student::Student(
        const std::string &nationalId,
        const std::string &fullName,
        const std::string &email,
        const AcademicProgram &program)
        : Student(nationalId, fullName, email, program, {}) {}

    Student::Student(
        const std::string &nationalId,
        const std::string &fullName,
        const std::string &email,
        const AcademicProgram &program,
        const std::vector<std::optional<double>> &gradesList)
        : Person(nationalId, fullName, email),
          program_(program),
          gradesList_(MAX_GRADES, std::nullopt)
    {
        const std::size_t limit = gradesList.size() < MAX_GRADES ? gradesList.size() : MAX_GRADES;
        for (std::size_t i = 0; i < limit; ++i)
        {
            if (gradesList[i].has_value())
            {
                const double val = gradesList[i].value();
                if (!std::isnan(val) && val >= MIN_GRADE && val <= MAX_GRADE)
                {
                    gradesList_[i] = val;
                }
            }
        }
    }

    std::string Student::getRole() const
    {
        return "Estudiante";
    }

    std::string Student::getProgramName() const
    {
        return program_.getProgramName();
    }

    const std::vector<std::optional<double>> &Student::getGradesList() const
    {
        return gradesList_;
    }

    bool Student::addGrade(double grade)
    {
        if (std::isnan(grade) || grade < MIN_GRADE || grade > MAX_GRADE)
        {
            return false;
        }
        for (std::size_t i = 0; i < gradesList_.size(); ++i)
        {
            if (!gradesList_[i].has_value())
            {
                gradesList_[i] = grade;
                return true;
            }
        }
        return false;
    }

    bool Student::removeLastGrade()
    {
        for (std::size_t i = gradesList_.size(); i > 0; --i)
        {
            const std::size_t idx = i - 1;
            if (gradesList_[idx].has_value())
            {
                gradesList_[idx] = std::nullopt;
                return true;
            }
        }
        return false;
    }

    bool Student::hasAvailableGradeSlot() const
    {
        for (const auto &grade : gradesList_)
        {
            if (!grade.has_value())
            {
                return true;
            }
        }
        return false;
    }

    double Student::calculateAverage() const
    {
        double sum = 0.0;
        int count = 0;
        for (const auto &grade : gradesList_)
        {
            if (grade.has_value())
            {
                sum += grade.value();
                ++count;
            }
        }
        return count == 0 ? 0.0 : sum / static_cast<double>(count);
    }

    bool Student::isApproved() const
    {
        return program_.isApproved(gradesList_);
    }

} // namespace sga::entities