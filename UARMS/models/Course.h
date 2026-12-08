// Course.h
// A course, e.g. CS 313. Has one lecturer and a list of prerequisite course codes.
// Courses are never deleted once students have taken them: they are marked inactive instead.

#pragma once
#include <string>
#include <vector>
#include "../data/Database.h"

class Course {
public:
    Course() = default;

    // From the class diagram: "CS 313 - Intermediate Computer Programming (3 credits)"
    std::string getDetails() const;

    // Loading
    static std::vector<Course> findAll(bool includeInactive = true);
    static std::vector<Course> findByLecturer(const std::string& staffId);   // courses one lecturer teaches
    static std::vector<Course> findByProgramme(int programmeId);
    static bool findById(const std::string& courseCode, Course& result);

    // Saving. Each throws std::invalid_argument with a clear message when something is wrong.
    void insert() const;    // the course and its prerequisites
    void update() const;    // the course, and replaces its prerequisites
    // Deletes a course nobody has ever enrolled in. If students have enrolled, it throws
    // std::invalid_argument: mark the course inactive instead, so old transcripts stay correct.
    // (The database refuses it too: enrollment.course_code is ON DELETE RESTRICT.)
    void remove() const;
    static bool hasEnrollments(const std::string& courseCode);

    // Which programmes offer this course (programme_course table)
    std::vector<int> getProgrammeIds() const;
    void setProgrammes(const std::vector<int>& programmeIds) const;   // replaces the whole list

    // Getters
    std::string getCourseCode() const { return courseCode; }
    std::string getTitle() const { return title; }
    int getCreditHours() const { return creditHours; }
    int getLevel() const { return level; }
    std::string getLecturerId() const { return lecturerId; }
    std::vector<std::string> getPrerequisites() const { return prerequisites; }
    bool getIsActive() const { return isActive; }

    // Setters
    void setCourseCode(const std::string& value) { courseCode = value; }
    void setTitle(const std::string& value) { title = value; }
    void setCreditHours(int value) { creditHours = value; }
    void setLevel(int value) { level = value; }
    void setLecturerId(const std::string& value) { lecturerId = value; }
    void setPrerequisites(const std::vector<std::string>& value) { prerequisites = value; }
    void setIsActive(bool value) { isActive = value; }

private:
    std::string courseCode;
    std::string title;
    int creditHours = 3;
    int level = 100;
    std::string lecturerId;                  // a Faculty staffId
    std::vector<std::string> prerequisites;  // course codes
    bool isActive = true;

    void validate() const;
    void savePrerequisites() const;
    static std::string selectSql();
    static Course fromRow(const Row& row);
};
