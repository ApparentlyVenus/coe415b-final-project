#pragma once

#include <string>
#include <vector>

namespace scheduling
{

/// A course identified by its unique code. Holds the ids of the students registered in it.
/// The student list is derived data; modify registrations through University, never directly.
class Course
{
public:
    Course(std::string code, std::string name);

    const std::string& get_code() const;
    const std::string& get_name() const;
    const std::vector<int>& get_student_ids() const;

    void set_name(const std::string& name);

    void clear_students();
    void add_student(int student_id);

private:
    std::string m_code;
    std::string m_name;
    std::vector<int> m_student_ids;
};

}
