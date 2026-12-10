#include "entities/Bootcamp.hpp"

namespace sga::entities
{

    Bootcamp::Bootcamp()
        : AcademicProgram(ProgramType::Bootcamp) {}

    bool Bootcamp::isApproved(const std::vector<std::optional<double>> &grades) const
    {
        if (!hasAllThreeGrades(grades))
        {
            return false;
        }

        for (std::size_t i = 0; i < 3; ++i)
        {
            if (grades[i].value() < MIN_GRADE_APPROVAL)
            {
                return false;
            }
        }

        return true;
    }

} // namespace sga::entities