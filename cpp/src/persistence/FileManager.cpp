#include "persistence/FileManager.hpp"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <fstream>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

#include "entities/Bootcamp.hpp"
#include "entities/Course.hpp"
#include "entities/Diploma.hpp"

namespace sga::persistence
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

        std::string toLowerCopy(const std::string &value)
        {
            std::string result = value;
            for (char &ch : result)
            {
                ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
            }
            return result;
        }

        std::vector<std::string> splitCsvLine(const std::string &line)
        {
            std::vector<std::string> parts;
            std::stringstream stream(line);
            std::string token;
            while (std::getline(stream, token, ','))
            {
                parts.push_back(token);
            }
            return parts;
        }

        std::unique_ptr<sga::entities::AcademicProgram> createProgramInstance(const std::string &programName)
        {
            const std::string cleanName = toLowerCopy(trimCopy(programName));
            if (cleanName == "curso" || cleanName == "course")
            {
                return std::make_unique<sga::entities::Course>();
            }
            if (cleanName == "diplomado" || cleanName == "diploma")
            {
                return std::make_unique<sga::entities::Diploma>();
            }
            if (cleanName == "bootcamp")
            {
                return std::make_unique<sga::entities::Bootcamp>();
            }
            throw std::invalid_argument("Tipo de programa academico no reconocido: " + programName);
        }

        std::optional<double> parseGradeToken(const std::string &token)
        {
            const std::string clean = trimCopy(token);
            const std::string lower = toLowerCopy(clean);
            if (clean.empty() || clean == "0" || lower == "null")
            {
                return std::nullopt;
            }

            std::size_t processed = 0;
            const double value = std::stod(clean, &processed);
            if (processed != clean.size() || std::isnan(value) || std::isinf(value))
            {
                throw std::invalid_argument("Calificacion invalida: " + token);
            }
            return value;
        }

        std::string formatGrade(const std::optional<double> &grade)
        {
            if (!grade.has_value())
            {
                return "0";
            }
            const double val = grade.value();
            if (val == 0.0)
            {
                return "0.0";
            }
            if (std::fabs(val - std::rint(val)) < 1e-9)
            {
                return std::to_string(static_cast<int>(std::rint(val)));
            }
            std::ostringstream oss;
            oss << val;
            return oss.str();
        }

        sga::entities::Student parseStudentLine(
            const std::string &line,
            std::vector<std::unique_ptr<sga::entities::AcademicProgram>> &programOwners)
        {
            const std::vector<std::string> parts = splitCsvLine(trimCopy(line));
            if (parts.size() < 4)
            {
                throw std::invalid_argument("Linea de alumno incompleta: '" + line + "'");
            }

            const std::string nationalId = trimCopy(parts[0]);
            const std::string fullName = trimCopy(parts[1]);
            const std::string email = trimCopy(parts[2]);
            const std::string programStr = trimCopy(parts[3]);

            std::unique_ptr<sga::entities::AcademicProgram> programInstance = createProgramInstance(programStr);
            const sga::entities::AcademicProgram &programRef = *programInstance;
            programOwners.push_back(std::move(programInstance));

            std::vector<std::optional<double>> grades;
            grades.reserve(3);
            for (std::size_t i = 4; i < 7; ++i)
            {
                if (i < parts.size())
                {
                    grades.push_back(parseGradeToken(parts[i]));
                }
                else
                {
                    grades.push_back(std::nullopt);
                }
            }

            return sga::entities::Student(nationalId, fullName, email, programRef, grades);
        }

        std::string formatStudentLine(const sga::entities::Student &student)
        {
            const std::string programName = student.getProgramName();
            const std::vector<std::optional<double>> &grades = student.getGradesList();

            const std::optional<double> g0 = (grades.size() > 0) ? grades[0] : std::nullopt;
            const std::optional<double> g1 = (grades.size() > 1) ? grades[1] : std::nullopt;
            const std::optional<double> g2 = (grades.size() > 2) ? grades[2] : std::nullopt;

            std::ostringstream oss;
            oss << student.getNationalId() << ", "
                << student.getFullName() << ", "
                << student.getEmail() << ", "
                << programName << ", "
                << formatGrade(g0) << ", "
                << formatGrade(g1) << ", "
                << formatGrade(g2);
            return oss.str();
        }

        sga::entities::Professor parseProfessorLine(const std::string &line)
        {
            const std::vector<std::string> parts = splitCsvLine(trimCopy(line));
            if (parts.size() < 5)
            {
                throw std::invalid_argument("Linea de profesor incompleta: '" + line + "'");
            }
            return sga::entities::Professor(
                trimCopy(parts[0]),
                trimCopy(parts[1]),
                trimCopy(parts[2]),
                trimCopy(parts[3]),
                trimCopy(parts[4]));
        }

        std::string formatProfessorLine(const sga::entities::Professor &professor)
        {
            std::ostringstream oss;
            oss << professor.getNationalId() << ", "
                << professor.getFullName() << ", "
                << professor.getEmail() << ", "
                << professor.getSpecialty() << ", "
                << professor.getAssignedSubject();
            return oss.str();
        }

        double roundOneDecimal(double value)
        {
            return std::round(value * 10.0) / 10.0;
        }

        std::string formatCertificateReport(const std::vector<sga::entities::Student> &graduates)
        {
            std::ostringstream sb;
            sb << "=== REPORTE DE CERTIFICADOS PENDIENTES ===\n";
            sb << "Total de graduandos en cola: " << graduates.size() << "\n\n";

            for (std::size_t i = 0; i < graduates.size(); ++i)
            {
                const sga::entities::Student &s = graduates[i];
                const double avg = roundOneDecimal(s.calculateAverage());
                sb << (i + 1) << ". [" << s.getNationalId() << "] " << s.getFullName() << "\n";
                sb << "   - Programa: " << s.getProgramName() << "\n";
                sb << "   - Promedio final: " << avg << "\n";
                sb << "   / Estatus: APROBADO\n\n";
            }

            sb << "=========================================\n";
            sb << "* Fin del reporte - Generado por SGA-DO *\n";
            return sb.str();
        }

    } // namespace

    FileManager::FileManager(const std::string &dataFolder)
    {
        const std::filesystem::path basePath(dataFolder);
        studentsFile_ = basePath / "alumnos.txt";
        professorsFile_ = basePath / "profesores.txt";
        certificatesFile_ = basePath / "certificados_pendientes.txt";
        ensureFilesExist();
    }

    void FileManager::ensureFilesExist() const
    {
        try
        {
            if (studentsFile_.has_parent_path())
            {
                std::filesystem::create_directories(studentsFile_.parent_path());
            }
            if (!std::filesystem::exists(studentsFile_))
            {
                std::ofstream createStudents(studentsFile_);
            }
            if (!std::filesystem::exists(professorsFile_))
            {
                std::ofstream createProfessors(professorsFile_);
            }
        }
        catch (const std::exception &e)
        {
            throw std::runtime_error(
                std::string("No se pudieron inicializar los archivos de datos: ") + e.what());
        }
    }

    std::vector<sga::entities::Student> FileManager::readStudents() const
    {
        std::vector<sga::entities::Student> students;
        if (!std::filesystem::exists(studentsFile_))
        {
            return students;
        }

        std::ifstream reader(studentsFile_);
        if (!reader.is_open())
        {
            throw std::runtime_error("Error al leer alumnos desde: " + studentsFile_.string());
        }

        // Mantenemos vivo el ciclo de vida de las instancias de AcademicProgram referenciadas por Student
        static std::vector<std::unique_ptr<sga::entities::AcademicProgram>> programLifetimePool;

        std::string line;
        while (std::getline(reader, line))
        {
            if (!line.empty() && line.back() == '\r')
            {
                line.pop_back();
            }
            if (!trimCopy(line).empty())
            {
                try
                {
                    students.push_back(parseStudentLine(line, programLifetimePool));
                }
                catch (const std::invalid_argument &)
                {
                    // Omite lineas corruptas para no detener la carga.
                }
            }
        }

        return students;
    }

    void FileManager::saveAllStudents(const std::vector<sga::entities::Student> &students) const
    {
        std::ofstream writer(studentsFile_, std::ios::trunc);
        if (!writer.is_open())
        {
            throw std::runtime_error("Error al guardar alumnos en: " + studentsFile_.string());
        }

        for (const sga::entities::Student &student : students)
        {
            writer << formatStudentLine(student) << "\n";
        }
        writer.flush();
    }

    std::vector<sga::entities::Professor> FileManager::readProfessors() const
    {
        std::vector<sga::entities::Professor> professors;
        if (!std::filesystem::exists(professorsFile_))
        {
            return professors;
        }

        std::ifstream reader(professorsFile_);
        if (!reader.is_open())
        {
            throw std::runtime_error("Error al leer profesores desde: " + professorsFile_.string());
        }

        std::string line;
        while (std::getline(reader, line))
        {
            if (!line.empty() && line.back() == '\r')
            {
                line.pop_back();
            }
            if (!trimCopy(line).empty())
            {
                try
                {
                    professors.push_back(parseProfessorLine(line));
                }
                catch (const std::invalid_argument &)
                {
                    // Omite lineas corruptas para no detener la carga.
                }
            }
        }

        return professors;
    }

    void FileManager::saveAllProfessors(const std::vector<sga::entities::Professor> &professors) const
    {
        std::ofstream writer(professorsFile_, std::ios::trunc);
        if (!writer.is_open())
        {
            throw std::runtime_error("Error al guardar profesores en: " + professorsFile_.string());
        }

        for (const sga::entities::Professor &professor : professors)
        {
            writer << formatProfessorLine(professor) << "\n";
        }
        writer.flush();
    }

    void FileManager::savePendingCertificates(const std::vector<sga::entities::Student> &graduates) const
    {
        std::ofstream writer(certificatesFile_, std::ios::trunc);
        if (!writer.is_open())
        {
            throw std::runtime_error(
                std::string("Error al guardar certificados pendientes en: ") + certificatesFile_.string());
        }

        writer << formatCertificateReport(graduates);
        writer.flush();
    }

} // namespace sga::persistence