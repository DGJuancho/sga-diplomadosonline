#pragma once

#include <optional>
#include <vector>

#include "entities/AcademicProgram.hpp"

namespace sga::entities
{

    class Diploma : public AcademicProgram
    {
    public:
        static constexpr double MIN_APPROVAL_AVERAGE = 14.0;

        Diploma();

        bool isApproved(const std::vector<std::optional<double>> &grades) const override;
    };

} // namespace sga::entities