#pragma once

#include <filesystem>
#include <optional>
#include <string>
#include <vector>

#include "entities/AcademicProgram.hpp"
#include "entities/Professor.hpp"
#include "entities/Student.hpp"

namespace sga::persistence
{

    class FileManager
    {
    public:
        explicit FileManager(const std::string &dataFolder);

        std::vector<sga::entities::Student> readStudents() const;
        void saveAllStudents(const std::vector<sga::entities::Student> &students) const;

        std::vector<sga::entities::Professor> readProfessors() const;
        void saveAllProfessors(const std::vector<sga::entities::Professor> &professors) const;

        void savePendingCertificates(const std::vector<sga::entities::Student> &graduates) const;

    private:
        std::filesystem::path studentsFile_;
        std::filesystem::path professorsFile_;
        std::filesystem::path certificatesFile_;

        void ensureFilesExist() const;
    };

} // namespace sga::persistence