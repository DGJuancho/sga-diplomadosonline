#include "controller/SgaController.hpp"

#include <algorithm>
#include <cctype>
#include <string>
#include <utility>
#include <vector>

namespace sga::controller
{

    namespace
    {

        std::string trimCopy(const std::string &value)
        {
            const auto first = std::find_if_not(value.begin(), value.end(), [](unsigned char ch)
                                                { return std::isspace(ch) != 0; });
            if (first == value.end())
            {
                return "";
            }
            const auto last = std::find_if_not(value.rbegin(), value.rend(), [](unsigned char ch)
                                               { return std::isspace(ch) != 0; })
                                  .base();
            return std::string(first, last);
        }

        std::string toUpperCopy(const std::string &value)
        {
            std::string result = value;
            for (char &ch : result)
            {
                ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
            }
            return result;
        }

    } // namespace

    SgaController::SgaController(sga::persistence::FileManager &fileManager)
        : fileManager_(fileManager)
    {
        loadInitialData();
    }

    SgaController::~SgaController()
    {
        clearGradeHistory();
        clearStudents();
    }

    std::string SgaController::normalizeId(const std::string &nationalId)
    {
        return toUpperCopy(trimCopy(nationalId));
    }

    void SgaController::clearGradeHistory()
    {
        while (!gradeHistory_.empty())
        {
            GradeRecord *record = gradeHistory_.back();
            gradeHistory_.pop_back();
            delete record;
        }
    }

    void SgaController::clearStudents()
    {
        for (auto &pair : students_)
        {
            delete pair.second;
            pair.second = nullptr;
        }
        students_.clear();
        studentOrder_.clear();
    }

    void SgaController::persistStudents() const
    {
        fileManager_.saveAllStudents(getAllStudents());
    }

    void SgaController::persistProfessors() const
    {
        fileManager_.saveAllProfessors(getAllProfessors());
    }

    void SgaController::loadInitialData()
    {
        clearGradeHistory();
        while (!pendingCertificates_.empty())
        {
            pendingCertificates_.pop();
        }
        clearStudents();

        professorOrder_.clear();
        professors_.clear();

        const std::vector<sga::entities::Student> loadedStudents = fileManager_.readStudents();
        for (const sga::entities::Student &student : loadedStudents)
        {
            const std::string key = normalizeId(student.getNationalId());
            if (key.empty())
            {
                continue;
            }
            auto existing = students_.find(key);
            if (existing == students_.end())
            {
                studentOrder_.push_back(key);
                students_[key] = new sga::entities::Student(student);
            }
            else
            {
                delete existing->second;
                existing->second = new sga::entities::Student(student);
            }
        }

        const std::vector<sga::entities::Professor> loadedProfessors = fileManager_.readProfessors();
        for (const sga::entities::Professor &professor : loadedProfessors)
        {
            const std::string key = normalizeId(professor.getNationalId());
            if (professors_.find(key) == professors_.end())
            {
                professorOrder_.push_back(key);
            }
            professors_.insert_or_assign(key, professor);
        }
    }

    const sga::entities::Person *SgaController::findPersonById(const std::string &nationalId) const
    {
        const std::string cleanId = normalizeId(nationalId);
        const auto studentIt = students_.find(cleanId);
        if (studentIt != students_.end())
        {
            return studentIt->second;
        }
        const auto professorIt = professors_.find(cleanId);
        if (professorIt != professors_.end())
        {
            return &(professorIt->second);
        }
        return nullptr;
    }

    sga::entities::Person *SgaController::findPersonById(const std::string &nationalId)
    {
        const std::string cleanId = normalizeId(nationalId);
        const auto studentIt = students_.find(cleanId);
        if (studentIt != students_.end())
        {
            return studentIt->second;
        }
        const auto professorIt = professors_.find(cleanId);
        if (professorIt != professors_.end())
        {
            return &(professorIt->second);
        }
        return nullptr;
    }

    bool SgaController::registerStudent(const sga::entities::Student &student)
    {
        const std::string key = normalizeId(student.getNationalId());
        if (key.empty())
        {
            return false;
        }
        auto existing = students_.find(key);
        if (existing == students_.end())
        {
            studentOrder_.push_back(key);
            students_[key] = new sga::entities::Student(student);
        }
        else
        {
            delete existing->second;
            existing->second = new sga::entities::Student(student);
        }
        persistStudents();
        return true;
    }

    bool SgaController::registerProfessor(const sga::entities::Professor &professor)
    {
        const std::string key = normalizeId(professor.getNationalId());
        if (key.empty())
        {
            return false;
        }
        if (professors_.find(key) == professors_.end())
        {
            professorOrder_.push_back(key);
        }
        professors_.insert_or_assign(key, professor);
        persistProfessors();
        return true;
    }

    bool SgaController::addGradeToStudent(const std::string &nationalId, double grade)
    {
        const std::string key = normalizeId(nationalId);
        const auto it = students_.find(key);
        if (it == students_.end() || it->second == nullptr)
        {
            return false;
        }

        sga::entities::Student *student = it->second;
        if (!student->addGrade(grade))
        {
            return false;
        }

        GradeRecord *record = new GradeRecord{student, grade};
        gradeHistory_.push_back(record);
        persistStudents();
        return true;
    }

    bool SgaController::undoLastGrade(GradeRecord &outRemovedRecord)
    {
        if (gradeHistory_.empty())
        {
            return false;
        }

        GradeRecord *record = gradeHistory_.back();
        gradeHistory_.pop_back();

        outRemovedRecord = *record;
        if (outRemovedRecord.student != nullptr)
        {
            outRemovedRecord.student->removeLastGrade();
        }

        delete record;
        persistStudents();
        return true;
    }

    std::vector<sga::entities::Student> SgaController::generateCertificateQueue()
    {
        while (!pendingCertificates_.empty())
        {
            pendingCertificates_.pop();
        }

        for (const std::string &key : studentOrder_)
        {
            const auto it = students_.find(key);
            if (it != students_.end() && it->second != nullptr && it->second->isApproved())
            {
                pendingCertificates_.push(it->second);
            }
        }

        std::vector<sga::entities::Student> graduates;
        while (!pendingCertificates_.empty())
        {
            sga::entities::Student *approvedStudent = pendingCertificates_.front();
            pendingCertificates_.pop();
            if (approvedStudent != nullptr)
            {
                graduates.push_back(*approvedStudent);
            }
        }

        fileManager_.savePendingCertificates(graduates);
        return graduates;
    }

    std::vector<sga::entities::Student> SgaController::getAllStudents() const
    {
        std::vector<sga::entities::Student> result;
        result.reserve(studentOrder_.size());
        for (const std::string &key : studentOrder_)
        {
            const auto it = students_.find(key);
            if (it != students_.end() && it->second != nullptr)
            {
                result.push_back(*(it->second));
            }
        }
        return result;
    }

    std::vector<sga::entities::Professor> SgaController::getAllProfessors() const
    {
        std::vector<sga::entities::Professor> result;
        result.reserve(professorOrder_.size());
        for (const std::string &key : professorOrder_)
        {
            const auto it = professors_.find(key);
            if (it != professors_.end())
            {
                result.push_back(it->second);
            }
        }
        return result;
    }

} // namespace sga::controller