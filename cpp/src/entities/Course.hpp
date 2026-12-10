#pragma once

#include <optional>
#include <vector>

#include "entities/AcademicProgram.hpp"

namespace sga::entities
{

    class Course : public AcademicProgram
    {
    public:
        static constexpr double MIN_APPROVAL_AVERAGE = 10.0;

        Course();

        bool isApproved(const std::vector<std::optional<double>> &grades) const override;
    };

} // namespace sga::entities