#pragma once

#include <optional>
#include <vector>

#include "entities/AcademicProgram.hpp"

namespace sga::entities
{

    class Bootcamp : public AcademicProgram
    {
    public:
        static constexpr double MIN_GRADE_APPROVAL = 14.0;

        Bootcamp();

        bool isApproved(const std::vector<std::optional<double>> &grades) const override;
    };

} // namespace sga::entities