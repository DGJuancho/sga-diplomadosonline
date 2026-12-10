#include "entities/AcademicProgram.hpp"

namespace sga::entities
{

    AcademicProgram::AcademicProgram(ProgramType programType)
        : programType_(programType) {}

    ProgramType AcademicProgram::getProgramType() const
    {
        return programType_;
    }

    std::string AcademicProgram::getProgramName() const
    {
        return toDisplayName(programType_);
    }

    bool AcademicProgram::hasAllThreeGrades(const std::vector<std::optional<double>> &grades) const
    {
        if (grades.size() < 3)
        {
            return false;
        }
        for (std::size_t i = 0; i < 3; ++i)
        {
            if (!grades[i].has_value())
            {
                return false;
            }
        }
        return true;
    }

} // namespace sga::entities