#pragma once

#include <map>
#include <optional>
#include <string>

#include "course.h"
#include "exam.h"
#include "student.h"

namespace scheduling
{

enum class OperationStatus
{
    kSuccess,
    kAlreadyExists,
    kNotFound,
    kRejected
};

/// Owns every student, course and exam. Each course has at most one exam.
/// Keeps Course::get_student_ids() consistent with the students' registrations.
class University
{
public:
     const std::map<int, Student>& get_students() const;
     const std::map<std::string, Course>& get_courses() const;
     const std::map<int, Exam>& get_exams() const;

    /// Returns nullptr when nothing matches. The pointer stays valid until the entry is removed.
     Student* find_student(int student_id);
     const Student* find_student(int student_id) const;
     Course* find_course(const std::string& course_code);
     const Course* find_course(const std::string& course_code) const;
     Exam* find_exam(int exam_id);
     const Exam* find_exam(int exam_id) const;

     int get_next_exam_id() const;
    void set_next_exam_id(int next_exam_id);

     OperationStatus add_student(int student_id, const std::string& name);
     OperationStatus remove_student(int student_id);

     OperationStatus add_course(const std::string& course_code,
                                             const std::string& name);

    /// Also removes the course's exam and every registration for it.
     OperationStatus remove_course(const std::string& course_code);

    /// Returns the new exam id, or std::nullopt if the course is unknown or already has an exam.
     std::optional<int> add_exam(const std::string& course_code,
                                              int duration_minutes = kDefaultExamDurationMinutes);

    /// Inserts or replaces an exam keeping its id. Used when loading saved data.
    void restore_exam(const Exam& exam);

     OperationStatus remove_exam(int exam_id);

    /// An empty new_course_code or a non-positive new_duration_minutes keeps the current value.
    /// Returns kRejected, changing nothing, if the new course is unknown or already has an exam.
     OperationStatus edit_exam(int exam_id, const std::string& new_course_code,
                                            int new_duration_minutes);

     OperationStatus enroll(int student_id, const std::string& course_code);
     OperationStatus drop(int student_id, const std::string& course_code);

    void rebuild_enrollment();

private:
     bool
    has_exam_for_course(const std::string& course_code,
                        std::optional<int> excluded_exam_id = std::nullopt) const;

    std::map<int, Student> m_students;
    std::map<std::string, Course> m_courses;
    std::map<int, Exam> m_exams;
    int m_next_exam_id = 1;
};

}
