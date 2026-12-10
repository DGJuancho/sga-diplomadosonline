#pragma once

#include <optional>
#include <string>
#include <vector>

#include "entities/ProgramType.hpp"

namespace sga::entities
{

    class AcademicProgram
    {
    public:
        virtual ~AcademicProgram() = default;

        ProgramType getProgramType() const;
        std::string getProgramName() const;

        virtual bool isApproved(const std::vector<std::optional<double>> &grades) const = 0;

    protected:
        explicit AcademicProgram(ProgramType programType);
        bool hasAllThreeGrades(const std::vector<std::optional<double>> &grades) const;

    private:
        ProgramType programType_;
    };

} // namespace sga::entities