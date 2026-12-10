#include <algorithm>
#include <cctype>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <limits>
#include <optional>
#include <sstream>
#include <string>
#include <vector>

#include "controller/SgaController.hpp"
#include "entities/AcademicProgram.hpp"
#include "entities/Bootcamp.hpp"
#include "entities/Course.hpp"
#include "entities/Diploma.hpp"
#include "entities/Person.hpp"
#include "entities/Professor.hpp"
#include "entities/Student.hpp"
#include "persistence/FileManager.hpp"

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

    std::string readLineTrimmed()
    {
        std::string line;
        if (!std::getline(std::cin, line))
        {
            std::cin.clear();
            return "";
        }
        return trimCopy(line);
    }

    bool tryParseDouble(const std::string &text, double &outValue)
    {
        const std::string clean = trimCopy(text);
        if (clean.empty())
        {
            return false;
        }
        try
        {
            std::size_t processed = 0;
            const double value = std::stod(clean, &processed);
            if (processed != clean.size() || std::isnan(value) || std::isinf(value))
            {
                return false;
            }
            outValue = value;
            return true;
        }
        catch (...)
        {
            return false;
        }
    }

    sga::entities::AcademicProgram *selectProgram(
        sga::entities::Course &course,
        sga::entities::Diploma &diploma,
        sga::entities::Bootcamp &bootcamp)
    {
        while (true)
        {
            std::cout << "\nSeleccione el tipo de programa:\n";
            std::cout << "1. Curso\n";
            std::cout << "2. Diplomado\n";
            std::cout << "3. Bootcamp\n";
            std::cout << "Opción (1-3): ";

            const std::string progOption = readLineTrimmed();
            if (progOption == "1")
            {
                return &course;
            }
            if (progOption == "2")
            {
                return &diploma;
            }
            if (progOption == "3")
            {
                return &bootcamp;
            }
            std::cout << "Opción invalida. Debe seleccionar 1, 2 o 3.\n";
        }
    }

    void registerStudentFlow(
        sga::controller::SgaController &sga,
        sga::entities::Course &course,
        sga::entities::Diploma &diploma,
        sga::entities::Bootcamp &bootcamp)
    {
        std::cout << "Ingrese la cédula (Ej: V-101): ";
        const std::string nationalId = toUpperCopy(readLineTrimmed());

        if (nationalId.empty())
        {
            std::cout << "\nError: La cédula no puede estar vacía.\n";
            return;
        }

        if (sga.findPersonById(nationalId) != nullptr)
        {
            std::cout << "\nError: La cédula '" << nationalId
                      << "' ya se encuentra registrada en el sistema.\n";
            return;
        }

        std::cout << "Ingrese el nombre completo: ";
        const std::string fullName = readLineTrimmed();

        std::cout << "Ingrese el correo electrónico: ";
        const std::string email = readLineTrimmed();

        sga::entities::AcademicProgram *program = selectProgram(course, diploma, bootcamp);
        sga::entities::Student *newStudent = new sga::entities::Student(
            nationalId,
            fullName,
            email,
            *program);

        const bool registered = sga.registerStudent(*newStudent);
        delete newStudent;
        newStudent = nullptr;

        if (registered)
        {
            std::cout << "\nEstudiante registrado exitosamente!\n";
        }
        else
        {
            std::cout << "\nError: No se pudo registrar el estudiante.\n";
        }
    }

    void registerProfessorFlow(sga::controller::SgaController &sga)
    {
        std::cout << "Ingrese la cédula (Ej. V-101): ";
        const std::string nationalId = toUpperCopy(readLineTrimmed());

        if (nationalId.empty())
        {
            std::cout << "\nError: La cédula no puede estar vacía.\n";
            return;
        }

        if (sga.findPersonById(nationalId) != nullptr)
        {
            std::cout << "\nError: La cédula '" << nationalId
                      << "' ya se encuentra registrada en el sistema.\n";
            return;
        }

        std::cout << "Ingrese el nombre completo: ";
        const std::string fullName = readLineTrimmed();

        std::cout << "Ingrese el correo electrónico: ";
        const std::string email = readLineTrimmed();

        std::cout << "Ingrese el nombre de su especialidad: ";
        const std::string specialty = readLineTrimmed();

        std::cout << "Ingrese el nombre de la materia: ";
        const std::string assignedSubject = readLineTrimmed();

        sga::entities::Professor *newProfessor = new sga::entities::Professor(
            nationalId,
            fullName,
            email,
            specialty,
            assignedSubject);

        const bool registered = sga.registerProfessor(*newProfessor);
        delete newProfessor;
        newProfessor = nullptr;

        if (registered)
        {
            std::cout << "\nProfesor agregado exitosamente!\n";
        }
        else
        {
            std::cout << "\nError: No se pudo agregar el profesor.\n";
        }
    }

    void addGradeFlow(sga::controller::SgaController &sga)
    {
        std::cout << "Ingrese la cédula (Ej: V-101): ";
        const std::string nationalId = toUpperCopy(readLineTrimmed());

        sga::entities::Person *person = sga.findPersonById(nationalId);
        if (person == nullptr)
        {
            std::cout << "\nError: La cédula: '" << nationalId
                      << "' no se encuentra registrada en el sistema.\n";
            return;
        }

        if (const auto *prof = dynamic_cast<const sga::entities::Professor *>(person))
        {
            std::cout << "\nError: La cédula: '" << nationalId
                      << "' pertenece al profesor: '" << prof->getFullName() << "'.\n";
            return;
        }

        if (const auto *student = dynamic_cast<const sga::entities::Student *>(person))
        {
            if (!student->hasAvailableGradeSlot())
            {
                std::cout << "\nAviso: El alumno '" << student->getFullName()
                          << "' ya alcanzo el limite máximo de 3 notas.\n";
                return;
            }

            std::cout << "\nSe agregara la nota al alumno: '" << student->getFullName() << "'\n";
            std::cout << "Ingrese la nota del estudiante (0.0 - 20.0): ";
            const std::string gradeInput = readLineTrimmed();

            double grade = 0.0;
            if (!tryParseDouble(gradeInput, grade))
            {
                std::cout << "\nError: Ingrese un valor numérico valido\n";
                return;
            }

            if (grade < sga::entities::Student::MIN_GRADE ||
                grade > sga::entities::Student::MAX_GRADE)
            {
                std::cout << "\nError: La nota debe estar comprendida entre 0.0 y 20.0.\n";
                return;
            }

            if (sga.addGradeToStudent(nationalId, grade))
            {
                std::cout << "\nNota " << grade << " registrada exitosamente para "
                          << student->getFullName() << ".\n";
            }
            else
            {
                std::cout << "\nError: No se pudo agregar la nota. Verifique si el alumno "
                          << "ya alcanzo el limite máximo de notas.\n";
            }
        }
    }

    void undoGradeFlow(sga::controller::SgaController &sga)
    {
        std::cout << "\n--- DESHACER ULTIMO REGISTRO DE NOTA (PILAS LIFO) ---\n";
        sga::controller::GradeRecord removed{nullptr, 0.0};
        if (!sga.undoLastGrade(removed) || removed.student == nullptr)
        {
            std::cout << "\nError: El historial de notas esta vacío. No hay acciones para deshacer.\n";
        }
        else
        {
            std::cout << "\nÉxito: Se ha deshecho la ultima nota (" << removed.grade
                      << ") registrada para el alumno: " << removed.student->getFullName() << ".\n";
        }
    }

    void generateCertificatesFlow(sga::controller::SgaController &sga)
    {
        std::cout << "\n--- GENERAR COLA DE CERTIFICADOS (FIFO) ---\n";
        const std::vector<sga::entities::Student> graduates = sga.generateCertificateQueue();
        if (!graduates.empty())
        {
            std::cout << "\nÉxito: Se ha generado el archivo 'certificados_pendientes.txt'\n";
        }
        else
        {
            std::cout << "\nAviso: No se encontraron estudiantes aprobados para generar "
                      << "certificados en este momento.\n";
        }
    }

    void showGeneralReportFlow(const sga::controller::SgaController &sga)
    {
        std::cout << "\n==================================================\n";
        std::cout << "        SGA-DO: REPORTE GENERAL DE LA ACADEMIA     \n";
        std::cout << "==================================================\n";

        const std::vector<sga::entities::Student> students = sga.getAllStudents();
        const std::vector<sga::entities::Professor> professors = sga.getAllProfessors();

        std::cout << "\n--- ALUMNOS REGISTRADOS ---\n";
        if (students.empty())
        {
            std::cout << "No hay alumnos registrados.\n";
        }
        else
        {
            for (const sga::entities::Student &student : students)
            {
                const std::string status = student.isApproved() ? "APROBADO" : "REPROBADO";

                std::ostringstream gradesStream;
                bool firstGrade = true;
                for (const std::optional<double> &g : student.getGradesList())
                {
                    if (g.has_value())
                    {
                        if (!firstGrade)
                        {
                            gradesStream << ", ";
                        }
                        gradesStream << std::fixed << std::setprecision(1) << g.value();
                        firstGrade = false;
                    }
                }
                std::string gradesStr = gradesStream.str();
                if (gradesStr.empty())
                {
                    gradesStr = "Sin notas";
                }

                const double avg = student.calculateAverage();
                std::cout << "* [" << student.getNationalId() << "] " << student.getFullName() << "\n";
                std::cout << "  Programa: " << student.getProgramName()
                          << " | Notas: [" << gradesStr << "]"
                          << " | Promedio: " << std::fixed << std::setprecision(1) << avg
                          << " | Estatus: " << status << "\n";
            }
        }

        std::cout << "\n--- PROFESORES ACTIVOS ---\n";
        if (professors.empty())
        {
            std::cout << "No hay profesores registrados.\n";
        }
        else
        {
            for (const sga::entities::Professor &prof : professors)
            {
                std::cout << "* [" << prof.getNationalId() << "] " << prof.getFullName()
                          << " | Especialidad: " << prof.getSpecialty()
                          << " | Materia: " << prof.getAssignedSubject() << "\n";
            }
        }
    }

} // namespace

int main()
{
    sga::persistence::FileManager *fileManager = new sga::persistence::FileManager("data");
    sga::controller::SgaController *sga = new sga::controller::SgaController(*fileManager);

    sga::entities::Course course;
    sga::entities::Diploma diploma;
    sga::entities::Bootcamp bootcamp;

    while (true)
    {
        std::cout << "\n=== SGA-DO: SISTEMA DIPLOMADOSONLINE ===\n";
        std::cout << "1. Registrar Alumno\n";
        std::cout << "2. Registrar Profesor\n";
        std::cout << "3. Registrar Notas a un Alumno\n";
        std::cout << "4. Deshacer Ultimo Registro de Nota\n";
        std::cout << "5. Generar Cola de Certificados\n";
        std::cout << "6. Mostrar Reporte General\n";
        std::cout << "7. Salir\n";
        std::cout << "========================================\n";
        std::cout << "Seleccione una opción (1-7): ";

        const std::string option = readLineTrimmed();

        if (option == "1")
        {
            registerStudentFlow(*sga, course, diploma, bootcamp);
        }
        else if (option == "2")
        {
            registerProfessorFlow(*sga);
        }
        else if (option == "3")
        {
            addGradeFlow(*sga);
        }
        else if (option == "4")
        {
            undoGradeFlow(*sga);
        }
        else if (option == "5")
        {
            generateCertificatesFlow(*sga);
        }
        else if (option == "6")
        {
            showGeneralReportFlow(*sga);
        }
        else if (option == "7")
        {
            std::cout << "Gracias por usar el sistema SGA-DO!\n";
            break;
        }
        else
        {
            std::cout << "Error: Ingrese un valor numérico valido (1-7).\n";
        }
    }

    delete sga;
    sga = nullptr;
    delete fileManager;
    fileManager = nullptr;

    return 0;
}