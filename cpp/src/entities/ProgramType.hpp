#pragma once

#include <string>

namespace sga::entities
{

    enum class ProgramType
    {
        Course,
        Diploma,
        Bootcamp
    };

    inline std::string toDisplayName(ProgramType type)
    {
        switch (type)
        {
        case ProgramType::Course:
            return "Curso";
        case ProgramType::Diploma:
            return "Diplomado";
        case ProgramType::Bootcamp:
            return "Bootcamp";
        }
        return "";
    }

} // namespace sga::entities