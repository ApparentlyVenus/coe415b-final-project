#pragma once

#include <string>
#include <vector>

namespace scheduling
{

/// A student and the codes of the courses they are registered in.
/// The registration list is the source of truth; Course::get_student_ids() is derived from it
/// by University::rebuild_enrollment().
class Student
{
public:
    Student(int student_id, std::string name);

     int get_id() const;
     const std::string& get_name() const;
     const std::vector<std::string>& get_course_codes() const;

    void set_name(const std::string& name);

     bool is_enrolled(const std::string& course_code) const;

    /// Registers the student in a course. Does nothing if already registered.
    void enroll(const std::string& course_code);

    /// Removes a registration. Does nothing if the student was not registered.
    void drop(const std::string& course_code);

private:
    int m_id;
    std::string m_name;
    std::vector<std::string> m_course_codes;
};

}
