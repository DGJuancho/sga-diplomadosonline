#include "entities/Course.hpp"

namespace sga::entities
{

    Course::Course()
        : AcademicProgram(ProgramType::Course) {}

    bool Course::isApproved(const std::vector<std::optional<double>> &grades) const
    {
        if (!hasAllThreeGrades(grades))
        {
            return false;
        }

        const double sum = grades[0].value() + grades[1].value() + grades[2].value();
        const double average = sum / 3.0;
        return average >= MIN_APPROVAL_AVERAGE;
    }

} // namespace sga::entities