#pragma once

#include <deque>
#include <queue>
#include <string>
#include <unordered_map>
#include <vector>

#include "entities/Person.hpp"
#include "entities/Professor.hpp"
#include "entities/Student.hpp"
#include "persistence/FileManager.hpp"

namespace sga::controller
{

    struct GradeRecord
    {
        sga::entities::Student *student;
        double grade;
    };

    class SgaController
    {
    public:
        explicit SgaController(sga::persistence::FileManager &fileManager);
        ~SgaController();

        SgaController(const SgaController &) = delete;
        SgaController &operator=(const SgaController &) = delete;

        void loadInitialData();

        const sga::entities::Person *findPersonById(const std::string &nationalId) const;
        sga::entities::Person *findPersonById(const std::string &nationalId);

        bool registerStudent(const sga::entities::Student &student);
        bool registerProfessor(const sga::entities::Professor &professor);

        bool addGradeToStudent(const std::string &nationalId, double grade);
        bool undoLastGrade(GradeRecord &outRemovedRecord);

        std::vector<sga::entities::Student> generateCertificateQueue();

        std::vector<sga::entities::Student> getAllStudents() const;
        std::vector<sga::entities::Professor> getAllProfessors() const;

    private:
        sga::persistence::FileManager &fileManager_;

        std::vector<std::string> studentOrder_;
        std::unordered_map<std::string, sga::entities::Student *> students_;

        std::vector<std::string> professorOrder_;
        std::unordered_map<std::string, sga::entities::Professor> professors_;

        std::deque<GradeRecord *> gradeHistory_;
        std::queue<sga::entities::Student *> pendingCertificates_;

        static std::string normalizeId(const std::string &nationalId);
        void clearGradeHistory();
        void clearStudents();
        void persistStudents() const;
        void persistProfessors() const;
    };

} // namespace sga::controller