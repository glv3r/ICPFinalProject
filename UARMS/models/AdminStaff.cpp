// AdminStaff.cpp

#include "AdminStaff.h"
#include "UserAccount.h"
#include "Fee.h"
#include "../data/AppDb.h"
#include <sstream>
#include <stdexcept>
#include "Course.h"

bool AdminStaff::findByPersonId(int personId, AdminStaff& result) {
    std::vector<Row> rows = appDb().query(
        "SELECT " + personColumns() + ", a.staff_id, a.position, a.office, "
        "DATE_FORMAT(a.hire_date, '%Y-%m-%d') "
        "FROM admin_staff a JOIN person p ON p.person_id = a.person_id WHERE a.person_id = ?",
        { std::to_string(personId) });
    if (rows.empty()) return false;

    result.loadPersonColumns(rows[0]);   // columns 0-8
    result.staffId = rows[0][9];
    result.position = rows[0][10];
    result.office = rows[0][11];
    result.hireDate = rows[0][12];
    return true;
}

std::string AdminStaff::displayProfile() const {
    std::ostringstream text;
    text << "Administrator: " << getFullName() << "\n"
        << "Staff ID: " << staffId << "\n"
        << "Position: " << position << "\n"
        << "Office: " << office << "\n"
        << "Email: " << email;
    return text.str();
}

// Step 3 of "Admin staff capture a student's information" in the briefing:
// required fields are filled in, and the programme exists.
void AdminStaff::checkStudentFields(const Student& s) {
    if (s.getFirstName().empty() || s.getLastName().empty())
        throw std::invalid_argument("First name and last name are required.");
    if (s.getGuardianName().empty() || s.getGuardianPhone().empty())
        throw std::invalid_argument("Guardian name and guardian phone are required.");
    if (s.getYearGroup() < 2000)
        throw std::invalid_argument("Enter a valid year group, e.g. 2027.");

    bool programmeExists = !appDb().query(
        "SELECT 1 FROM programme WHERE programme_id = ?", { std::to_string(s.getProgrammeId()) }).empty();
    if (!programmeExists)
        throw std::invalid_argument("Choose a programme that exists.");
}

bool AdminStaff::addStudent(Student& student) {
    checkStudentFields(student);

    // 1. The shared person row (gives the student a personId)
    student.insertPersonRow();

    // 2. The student row. If it fails, remove the person row so nothing is left half-saved.
    if (student.getStudentId().empty()) {
        student.setStudentId(Student::generateId(student.getYearGroup()));
    }
    try {
        student.insertStudentRow();
    }
    catch (...) {
        student.deletePersonRow();
        throw;
    }

    // 3. The login account. Username and first password = the student ID.
    UserAccount::create(student.getStudentId(), student.getStudentId(), "STUDENT", student.getPersonId());
    return true;
}

bool AdminStaff::updateStudent(const Student& student) {
    checkStudentFields(student);
    student.updatePersonRow();
    student.updateStudentRow();
    return true;
}

bool AdminStaff::deleteStudent(const std::string& studentId) {
    Student student;
    if (!Student::findById(studentId, student)) {
        throw std::invalid_argument("No student with ID " + studentId + ".");
    }

    // Order matters: the student row first. MySQL refuses this if the student
    // has enrolment or fee records, so nothing else is touched.
    try {
        student.deleteStudentRow();
    }
    catch (const std::exception& ex) {
        if (std::string(ex.what()).find("foreign key") != std::string::npos) {
            throw std::invalid_argument(student.getFullName() +
                " cannot be deleted because they have course or fee records. "
                "Change their status to Withdrawn instead.");
        }
        throw;
    }

    UserAccount::deleteForPerson(student.getPersonId());
    student.deletePersonRow();
    return true;
}

bool AdminStaff::recordPayment(int feeId, double amount) {
    Fee fee;
    if (!Fee::findById(feeId, fee))
        throw std::invalid_argument("Fee record not found.");
    fee.addPayment(amount);   // checks the amount and saves it
    return true;
}

static void checkFacultyFields(const Faculty& f) {
    if (f.getFirstName().empty() || f.getLastName().empty())
        throw std::invalid_argument("First name and last name are required.");
    if (f.getDepartmentId() <= 0)
        throw std::invalid_argument("Choose a department.");
    if (f.getRank().empty())
        throw std::invalid_argument("Choose a rank.");
}

bool AdminStaff::addFaculty(Faculty& lecturer) {
    checkFacultyFields(lecturer);
    lecturer.insertPersonRow();
    if (lecturer.getStaffId().empty()) lecturer.setStaffId(Faculty::generateId());
    try {
        lecturer.insertFacultyRow();
    }
    catch (...) {
        lecturer.deletePersonRow();
        throw;
    }
    // Username and first password = the staff ID
    UserAccount::create(lecturer.getStaffId(), lecturer.getStaffId(), "FACULTY", lecturer.getPersonId());
    return true;
}

bool AdminStaff::updateFaculty(const Faculty& lecturer) {
    checkFacultyFields(lecturer);
    lecturer.updatePersonRow();
    lecturer.updateFacultyRow();
    return true;
}

bool AdminStaff::deleteFaculty(const std::string& staffId) {
    Faculty lecturer;
    if (!Faculty::findById(staffId, lecturer))
        throw std::invalid_argument("No faculty member with ID " + staffId + ".");
    if (!Course::findByLecturer(staffId).empty())
        throw std::invalid_argument(lecturer.getFullName() +
            " still teaches courses. Give those courses another lecturer first.");
    lecturer.deleteFacultyRow();
    UserAccount::deleteForPerson(lecturer.getPersonId());
    lecturer.deletePersonRow();
    return true;
}